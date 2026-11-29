#include "smart_calc.h"

int main(int argc, char *argv[]) {
  int status_return = 0;

  gtk_struct data;
  data.error = NULL;

  gtk_init(&argc, &argv);

  data.builder = gtk_builder_new();
  if (gtk_builder_add_from_file(data.builder, "./gui.glade", &(data.error)) ==
      0) {
    g_printerr("Error loading file: %s\n", (data.error)->message);
    g_clear_error(&(data.error));
    status_return = 1;
  } else {
    gtk_builder_connet_windows(&data);
    gtk_builder_connet_data_fields(&data);
    gtk_builder_connet_drawing_area(&data);
    gtk_builder_connet_window_1_buttons_1(&data);
    gtk_builder_connet_window_1_buttons_2(&data);
    gtk_builder_connet_window_1_buttons_3(&data);
    gtk_builder_connet_window_2_buttons_1(&data);
    gtk_builder_connet_window_3_buttons_1(&data);
    gtk_main();
  }

  return status_return;
}