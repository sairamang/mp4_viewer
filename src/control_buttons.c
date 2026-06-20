#include "control_buttons.h"
#include "file_handler.h"
#include "main_window.h"
#include "mp4_parser.h"


GtkWidget *control_buttons = NULL;

GtkWidget* open_button = NULL;
GtkWidget* play_button = NULL;
GtkWidget* pause_button = NULL;
GtkWidget* stop_button = NULL;

void open_button_clicked(GtkButton *button, gpointer user_data) {
    // Implementation for open button click
    printf("Open button clicked\n");
    open_file_dialog(main_window_get_widget());
}

void play_button_clicked(GtkButton *button, gpointer user_data) {
    // Implementation for play button click
    printf("Play button clicked\n");
    gchar* file_path = get_file_path(); // Get the selected file path from the file handler
    mp4_parser_init(file_path); // Example file path, replace with actual selected file path
}

void pause_button_clicked(GtkButton *button, gpointer user_data) {
    // Implementation for pause button click
    printf("Pause button clicked\n");
}

void stop_button_clicked(GtkButton *button, gpointer user_data) {
    // Implementation for stop button click
    printf("Stop button clicked\n");
}

void control_buttons_init(GtkWidget *parent) {
    // Create a horizontal box to hold the control buttons
    control_buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_widget_set_halign(control_buttons, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(control_buttons, GTK_ALIGN_END);

    // Create the control buttons
    open_button = gtk_button_new_with_label("Open");
    play_button = gtk_button_new_with_label("Play");
    pause_button = gtk_button_new_with_label("Pause");
    stop_button = gtk_button_new_with_label("Stop");

    g_signal_connect(open_button, "clicked", G_CALLBACK(open_button_clicked), NULL);
    g_signal_connect(play_button, "clicked", G_CALLBACK(play_button_clicked), NULL);
    g_signal_connect(pause_button, "clicked", G_CALLBACK(pause_button_clicked), NULL);
    g_signal_connect(stop_button, "clicked", G_CALLBACK(stop_button_clicked), NULL);

    // Add the buttons to the horizontal box
    gtk_box_append(GTK_BOX(control_buttons), open_button);
    gtk_box_append(GTK_BOX(control_buttons), play_button);
    gtk_box_append(GTK_BOX(control_buttons), pause_button);
    gtk_box_append(GTK_BOX(control_buttons), stop_button);

    // Add the horizontal box to the parent container
    gtk_box_append(GTK_BOX(parent), control_buttons);
}

void control_buttons_destroy(GtkWidget *parent) {
    if (control_buttons) {
        gtk_widget_unparent(control_buttons);
        control_buttons = NULL;
    }
}