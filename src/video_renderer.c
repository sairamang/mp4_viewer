#include "video_renderer.h"
#include <libswscale/swscale.h>
#include <gdk-pixbuf/gdk-pixbuf.h>

static GtkWidget *video_image = NULL;

static void free_rgb_data(guchar *pixels, gpointer data) {
    av_free(pixels);
}

void video_renderer_set_target(GtkWidget *image) {
    video_image = image;
}

void send_decoded_frame_to_renderer(AVFrame *frame, AVCodecContext *video_dec_ctx) {
    // Placeholder function to send the decoded video frame to the renderer
    // You can implement the actual rendering logic here using GTK or any other rendering library
    printf("Sending decoded video frame to renderer: PTS=%lld, format=%s, resolution=%dx%d\n",
           (long long)frame->pts,
           av_get_pix_fmt_name(frame->format),
           frame->width,
           frame->height);

    struct SwsContext *sws_ctx = sws_getContext(
    video_dec_ctx->width, video_dec_ctx->height, video_dec_ctx->pix_fmt,
    video_dec_ctx->width, video_dec_ctx->height, AV_PIX_FMT_RGBA,
    SWS_BILINEAR, NULL, NULL, NULL);

    uint8_t *rgb_data[4];
    int rgb_linesize[4];
    int rgb_bufsize = av_image_alloc(rgb_data, rgb_linesize,
                                    video_dec_ctx->width, video_dec_ctx->height,
                                    AV_PIX_FMT_RGBA, 1);

    sws_scale(sws_ctx, (const uint8_t * const *)frame->data, frame->linesize,
            0, video_dec_ctx->height, rgb_data, rgb_linesize);

    // Create a pixbuf from the RGBA pixels
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_data(
        rgb_data[0],
        GDK_COLORSPACE_RGB,
        TRUE,
        8,
        video_dec_ctx->width,
        video_dec_ctx->height,
        rgb_linesize[0],
        free_rgb_data,
        NULL);

    GdkTexture *texture = gdk_texture_new_for_pixbuf(pixbuf);
    if (video_image) {
        gtk_image_set_from_paintable(GTK_IMAGE(video_image), GDK_PAINTABLE(texture));
    }

    g_object_unref(texture);
    g_object_unref(pixbuf);
    sws_freeContext(sws_ctx);
}