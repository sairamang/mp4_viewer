#pragma once

#include <gtk-4.0/gtk/gtk.h>
#include <glib-2.0/glib.h>
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
#include <libavutil/samplefmt.h>
#include <stdio.h>

void send_decoded_frame_to_renderer(AVFrame *frame, AVCodecContext *video_dec_ctx);
void video_renderer_set_target(GtkWidget *image);
