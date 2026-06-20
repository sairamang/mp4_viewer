#include "display_info.h"


GtkWidget *display_info = NULL;
GtkWidget *file_name_label = NULL;

void display_info_init(GtkWidget *parent) {
    // Create a vertical box to hold the display info
    display_info = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_widget_set_halign(display_info, GTK_ALIGN_START);
    gtk_widget_set_valign(display_info, GTK_ALIGN_START);

    // Create a label to display the file name
    file_name_label = gtk_label_new("No file selected");
    gtk_widget_set_halign(file_name_label, GTK_ALIGN_START);
    gtk_widget_set_valign(file_name_label, GTK_ALIGN_START);

    // Add the label to the vertical box
    gtk_box_append(GTK_BOX(display_info), file_name_label);

    // Add the vertical box to the parent container
    gtk_box_append(GTK_BOX(parent), display_info);
}

void display_info_update(const gchar *file_path) {
    if (file_name_label) {
        gchar mp4_filename[256];
        snprintf(mp4_filename, sizeof(mp4_filename), "Selected file: %s", file_path);
        gtk_label_set_text(GTK_LABEL(file_name_label), mp4_filename);
    }
}

void display_info_destroy(GtkWidget *parent) {
    if (display_info) {
        gtk_widget_unparent(display_info);
        display_info = NULL;
        file_name_label = NULL;
    }
}