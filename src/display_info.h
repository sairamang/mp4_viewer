#pragma once


#include <gtk-4.0/gtk/gtk.h>


void display_info_init(GtkWidget *parent);

void display_info_update(const gchar *file_path);

void display_info_destroy(GtkWidget *parent);