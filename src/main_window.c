#include "main_window.h"
#include "control_buttons.h"
#include "display_info.h"
#include "video_renderer.h"

#include "stddef.h"

static GtkWidget *main_window = NULL;
static GtkWidget *video_image = NULL;



void main_window_init(GtkApplication *app) {
    main_window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(main_window), "MP4 Viewer");
    gtk_window_set_default_size(GTK_WINDOW(main_window), MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);
    gtk_window_set_resizable(GTK_WINDOW(main_window), TRUE);
    gtk_window_set_decorated(GTK_WINDOW(main_window), TRUE);
    gtk_window_set_icon_name(GTK_WINDOW(main_window), "video-x-generic");

    GtkWidget *root_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_window_set_child(GTK_WINDOW(main_window), root_box);

    display_info_init(root_box);

    GtkWidget *video_frame = gtk_aspect_frame_new(0.5, 0.5, 16.0f / 9.0f, TRUE);
    gtk_widget_set_hexpand(video_frame, TRUE);
    gtk_widget_set_vexpand(video_frame, TRUE);
    gtk_widget_set_size_request(video_frame, 800, 450);

    video_image = gtk_image_new();
    gtk_widget_set_hexpand(video_image, TRUE);
    gtk_widget_set_vexpand(video_image, TRUE);
    gtk_image_set_from_icon_name(GTK_IMAGE(video_image), "video-x-generic");
    gtk_aspect_frame_set_child(GTK_ASPECT_FRAME(video_frame), video_image);
    gtk_box_append(GTK_BOX(root_box), video_frame);
    video_renderer_set_target(video_image);

    control_buttons_init(root_box);
    gtk_window_present(GTK_WINDOW(main_window));
}


GtkWidget* main_window_get_widget() {
    return main_window;
}

void main_window_destroy(GtkApplication *app) {
    if (main_window) {
        control_buttons_destroy(main_window);
        display_info_destroy(main_window);
        gtk_window_destroy(GTK_WINDOW(main_window));
        main_window = NULL;
    }
}