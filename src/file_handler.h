#pragma once

#include <gtk-4.0/gtk/gtk.h>
#include <gtk-4.0/gtk/gtkfiledialog.h>
#include <glib-2.0/glib/gstring.h>


void open_file_dialog(GtkWidget *parent);

gchar* get_file_path();

