#include "stdio.h"
#include "gtk-4.0/gtk/gtk.h"
#include "main_window.h"

void gtk_main_quit(GtkApplication *app, gpointer user_data) {
    printf("Exiting application...\n");
    g_application_quit(G_APPLICATION(app));
}

void activate(GtkApplication *app, gpointer user_data) {
    printf("Activating application...\n");
    main_window_init(app);
}

int main() {
    printf("Hello, World!\n");
    gtk_init();
    GtkApplication *app = gtk_application_new("com.example.mp4viewer", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    g_signal_connect(app, "shutdown", G_CALLBACK(gtk_main_quit), NULL);
    int status = g_application_run(G_APPLICATION(app), 0, NULL);
    return 0;
}