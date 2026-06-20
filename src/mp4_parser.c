#include "mp4_parser.h"
#include "video_renderer.h"

#include <stdio.h>
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
#include <libavutil/samplefmt.h>
#include <libavutil/error.h>

static int open_codec_context(int *stream_idx, AVCodecContext **dec_ctx, AVFormatContext *fmt_ctx, enum AVMediaType type);
static int decode_packet(AVPacket *packet, AVCodecContext *dec_ctx, AVFrame *frame, const char *stream_name, int *count);

void mp4_parser_init(gchar* file_path) {
    // Initialize MP4 parser resources
    printf("MP4 parser initialized for file: %s\n", file_path);
    const char *filename = file_path;
    AVFormatContext *format_ctx = NULL;
    AVCodecContext *video_dec_ctx = NULL;
    AVCodecContext *audio_dec_ctx = NULL;
    AVFrame *frame = NULL;
    AVPacket *packet = NULL;
    int video_stream_idx = -1;
    int audio_stream_idx = -1;
    int ret;
    int video_frame_count = 0;
    int audio_frame_count = 0;

    if ((ret = avformat_open_input(&format_ctx, filename, NULL, NULL)) < 0) {
        printf("Could not open input file '%s'\n", filename);
        return;
    }

    if ((ret = avformat_find_stream_info(format_ctx, NULL)) < 0) {
        printf("Could not find stream information\n");
        avformat_close_input(&format_ctx);
        return;
    }   

    if ((ret = open_codec_context(&video_stream_idx, &video_dec_ctx, format_ctx, AVMEDIA_TYPE_VIDEO)) < 0) {
        printf("No video stream found or failed to open video codec\n");
    }

    if ((ret = open_codec_context(&audio_stream_idx, &audio_dec_ctx, format_ctx, AVMEDIA_TYPE_AUDIO)) < 0) {
        printf("No audio stream found or failed to open audio codec\n");
    }

    frame = av_frame_alloc();
    packet = av_packet_alloc();
    if (!frame || !packet) {
        printf("Could not allocate frame or packet\n");
        ret = AVERROR(ENOMEM);
        goto cleanup;
    }

    printf("\n--- Decoding Packets ---\n");
    while ((ret = av_read_frame(format_ctx, packet)) >= 0) {
        if (packet->stream_index == video_stream_idx && video_dec_ctx) {
            if ((ret = decode_packet(packet, video_dec_ctx, frame, "video", &video_frame_count)) < 0) {
                break;
            }
        } else if (packet->stream_index == audio_stream_idx && audio_dec_ctx) {
            if ((ret = decode_packet(packet, audio_dec_ctx, frame, "audio", &audio_frame_count)) < 0) {
                break;
            }
        }
        av_packet_unref(packet);
    }

    // if (ret >= 0) {
    //     if (video_dec_ctx) {
    //         flush_decoder(video_dec_ctx, frame, "video", &video_frame_count);
    //     }
    //     if (audio_dec_ctx) {
    //         flush_decoder(audio_dec_ctx, frame, "audio", &audio_frame_count);
    //     }
    // }


cleanup:
    av_packet_free(&packet);
    av_frame_free(&frame);
    avcodec_free_context(&video_dec_ctx);
    avcodec_free_context(&audio_dec_ctx);
    avformat_close_input(&format_ctx);
}



static int open_codec_context(int *stream_idx, AVCodecContext **dec_ctx, AVFormatContext *fmt_ctx, enum AVMediaType type) {
    int ret;
    const AVCodec *dec = NULL;
    ret = av_find_best_stream(fmt_ctx, type, -1, -1, &dec, 0);
    if (ret < 0) {
        return ret;
    }

    *stream_idx = ret;
    AVStream *stream = fmt_ctx->streams[*stream_idx];

    *dec_ctx = avcodec_alloc_context3(dec);
    if (!*dec_ctx) {
        return AVERROR(ENOMEM);
    }

    ret = avcodec_parameters_to_context(*dec_ctx, stream->codecpar);
    if (ret < 0) {
        avcodec_free_context(dec_ctx);
        return ret;
    }

    ret = avcodec_open2(*dec_ctx, dec, NULL);
    if (ret < 0) {
        avcodec_free_context(dec_ctx);
        return ret;
    }

    return 0;
}

static int decode_packet(AVPacket *packet, AVCodecContext *dec_ctx, AVFrame *frame, const char *stream_name, int *count) {
    int ret = avcodec_send_packet(dec_ctx, packet);
    if (ret < 0) {
        printf("Error sending packet to decoder for %s stream\n", stream_name);
        return ret;
    }

    while (ret >= 0) {
        ret = avcodec_receive_frame(dec_ctx, frame);
        if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
            return 0;
        }
        if (ret < 0) {
            printf("Error receiving frame from decoder for %s stream\n", stream_name);
            return ret;
        }

        (*count)++;
        if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO) {
            printf("Decoded %s frame %d: PTS=%lld, format=%s, resolution=%dx%d\n",
                   stream_name,
                   *count,
                   (long long)frame->pts,
                   av_get_pix_fmt_name(frame->format),
                   frame->width,
                   frame->height);
            send_decoded_frame_to_renderer(frame, dec_ctx); // Send the decoded video frame to the renderer
        } else if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
            printf("Decoded %s frame %d: PTS=%lld, format=%s, samples=%d, channels=%d\n",
                   stream_name,
                   *count,
                   (long long)frame->pts,
                   av_get_sample_fmt_name(frame->format),
                   frame->nb_samples,
                   dec_ctx->ch_layout.nb_channels);
        }

        av_frame_unref(frame);
    }

    return 0;
}

// static int flush_decoder(AVCodecContext *dec_ctx, AVFrame *frame, const char *stream_name, int *count) {
//     int ret = avcodec_send_packet(dec_ctx, NULL);
//     if (ret < 0) {
//         printf("Error sending flush packet to decoder for %s stream\n", stream_name);
//         return ret;
//     }

//     while (1) {
//         ret = avcodec_receive_frame(dec_ctx, frame);
//         if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN)) {
//             return 0;
//         }
//         if (ret < 0) {
//             printf("Error receiving flushed frame for %s stream\n", stream_name);
//             return ret;
//         }

//         (*count)++;
//         if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO) {
//             printf("Flushed %s frame %d: PTS=%lld, format=%s, resolution=%dx%d\n",
//                    stream_name,
//                    *count,
//                    (long long)frame->pts,
//                    av_get_pix_fmt_name(frame->format),
//                    frame->width,
//                    frame->height);
//         } else if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
//             printf("Flushed %s frame %d: PTS=%lld, format=%s, samples=%d, channels=%d\n",
//                    stream_name,
//                    *count,
//                    (long long)frame->pts,
//                    av_get_sample_fmt_name(frame->format),
//                    frame->nb_samples,
//                    dec_ctx->ch_layout.nb_channels);
//         }

//         av_frame_unref(frame);
//     }
// }

void mp4_parser_destroy() {
    // Clean up MP4 parser resources
    printf("MP4 parser destroyed\n");
}