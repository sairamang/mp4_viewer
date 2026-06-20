#include "file_handler.h"
#include "display_info.h"
gchar current_file_path[1024] = {0};
GtkFileDialog *file_dialog = NULL;

void on_file_selected(GObject *obj, GAsyncResult *res, void *user_data) {
    GFile* selected_file = gtk_file_dialog_open_finish (file_dialog, res, NULL);
    if (selected_file) {
        strcpy(current_file_path, g_file_get_path(selected_file));
        printf("Selected file: %s\n", current_file_path);
        display_info_update(current_file_path);
    } else {
        printf("No file selected\n");
    }
}

void open_file_dialog(GtkWidget* parent) {
    file_dialog = gtk_file_dialog_new();
    gtk_file_dialog_set_title(file_dialog, "Open MP4 File");
    gtk_file_dialog_set_modal(file_dialog, TRUE);
    gtk_file_dialog_open(file_dialog, GTK_WINDOW(parent), NULL, on_file_selected, NULL);

}

gchar* get_file_path() {
    return current_file_path;
}


