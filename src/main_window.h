#pragma once

#include <gtk-4.0/gtk/gtk.h>


#define MAIN_WINDOW_HEIGHT 600
#define MAIN_WINDOW_WIDTH 800


void main_window_init(GtkApplication *app);

GtkWidget* main_window_get_widget();

void main_window_destroy(GtkApplication *app);