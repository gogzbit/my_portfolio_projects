#include "../smart_calc.h"

void gtk_builder_connet_windows(gtk_struct *data) {
  data->window_1 = gtk_builder_get_object(data->builder, "window_1");
  g_signal_connect(data->window_1, "destroy", G_CALLBACK(gtk_main_quit), NULL);
  data->window_2 = gtk_builder_get_object(data->builder, "window_2");
  g_signal_connect(data->window_2, "delete-event",
                   G_CALLBACK(on_window_2_delete_event), data);
  data->window_3 = gtk_builder_get_object(data->builder, "window_3");
  g_signal_connect(data->window_3, "delete-event",
                   G_CALLBACK(on_window_3_delete_event), data);
  data->window_4 = gtk_builder_get_object(data->builder, "window_4");
  g_signal_connect(data->window_4, "delete-event",
                   G_CALLBACK(on_window_4_delete_event), data);

  return;
}

void gtk_builder_connet_data_fields(gtk_struct *data) {
  data->entry_main = gtk_builder_get_object(data->builder, "entry_main");
  g_signal_connect(data->entry_main, "grab-focus",
                   G_CALLBACK(on_entry_main_grab_focus), data);
  g_signal_connect(data->entry_main, "activate",
                   G_CALLBACK(on_entry_main_activate), data);

  data->entry_x = gtk_builder_get_object(data->builder, "entry_x");
  g_signal_connect(data->entry_x, "grab-focus",
                   G_CALLBACK(on_entry_x_grab_focus), data);
  g_signal_connect(data->entry_x, "activate", G_CALLBACK(on_entry_x_activate),
                   data);

  data->entry_inp = data->entry_main;

  data->entry_x_min = gtk_builder_get_object(data->builder, "entry_x_min");
  data->entry_x_max = gtk_builder_get_object(data->builder, "entry_x_max");
  data->entry_y_min = gtk_builder_get_object(data->builder, "entry_y_min");
  data->entry_y_max = gtk_builder_get_object(data->builder, "entry_y_max");

  data->entry_credit_1 =
      gtk_builder_get_object(data->builder, "entry_credit_1");
  data->entry_credit_2 =
      gtk_builder_get_object(data->builder, "entry_credit_2");
  data->entry_credit_3 =
      gtk_builder_get_object(data->builder, "entry_credit_3");
  data->entry_credit_4 =
      gtk_builder_get_object(data->builder, "entry_credit_4");
  data->entry_credit_5 =
      gtk_builder_get_object(data->builder, "entry_credit_5");
  data->entry_credit_6 =
      gtk_builder_get_object(data->builder, "entry_credit_6");
  data->entry_credit_7 =
      gtk_builder_get_object(data->builder, "entry_credit_7");
  return;
}

void gtk_builder_connet_drawing_area(gtk_struct *data) {
  data->drawing_area = gtk_builder_get_object(data->builder, "drawing_area");
  gtk_widget_set_size_request(GTK_WIDGET(data->drawing_area), 300, 300);
  g_signal_connect(data->drawing_area, "draw",
                   G_CALLBACK(calculator_1_plot_graph), data);
  return;
}

void gtk_builder_connet_window_1_buttons_1(gtk_struct *data) {
  data->button_0 = gtk_builder_get_object(data->builder, "button_0");
  g_signal_connect(data->button_0, "clicked", G_CALLBACK(on_button_0_clicked),
                   data);
  data->button_1 = gtk_builder_get_object(data->builder, "button_1");
  g_signal_connect(data->button_1, "clicked", G_CALLBACK(on_button_1_clicked),
                   data);
  data->button_2 = gtk_builder_get_object(data->builder, "button_2");
  g_signal_connect(data->button_2, "clicked", G_CALLBACK(on_button_2_clicked),
                   data);
  data->button_3 = gtk_builder_get_object(data->builder, "button_3");
  g_signal_connect(data->button_3, "clicked", G_CALLBACK(on_button_3_clicked),
                   data);
  data->button_4 = gtk_builder_get_object(data->builder, "button_4");
  g_signal_connect(data->button_4, "clicked", G_CALLBACK(on_button_4_clicked),
                   data);
  data->button_5 = gtk_builder_get_object(data->builder, "button_5");
  g_signal_connect(data->button_5, "clicked", G_CALLBACK(on_button_5_clicked),
                   data);
  data->button_6 = gtk_builder_get_object(data->builder, "button_6");
  g_signal_connect(data->button_6, "clicked", G_CALLBACK(on_button_6_clicked),
                   data);
  data->button_7 = gtk_builder_get_object(data->builder, "button_7");
  g_signal_connect(data->button_7, "clicked", G_CALLBACK(on_button_7_clicked),
                   data);
  data->button_8 = gtk_builder_get_object(data->builder, "button_8");
  g_signal_connect(data->button_8, "clicked", G_CALLBACK(on_button_8_clicked),
                   data);
  data->button_9 = gtk_builder_get_object(data->builder, "button_9");
  g_signal_connect(data->button_9, "clicked", G_CALLBACK(on_button_9_clicked),
                   data);
  data->button_lp = gtk_builder_get_object(data->builder, "button_lp");
  g_signal_connect(data->button_lp, "clicked", G_CALLBACK(on_button_lp_clicked),
                   data);
  data->button_rp = gtk_builder_get_object(data->builder, "button_rp");
  g_signal_connect(data->button_rp, "clicked", G_CALLBACK(on_button_rp_clicked),
                   data);
  data->button_add = gtk_builder_get_object(data->builder, "button_add");
  g_signal_connect(data->button_add, "clicked",
                   G_CALLBACK(on_button_add_clicked), data);
  data->button_sub = gtk_builder_get_object(data->builder, "button_sub");
  g_signal_connect(data->button_sub, "clicked",
                   G_CALLBACK(on_button_sub_clicked), data);
  data->button_mult = gtk_builder_get_object(data->builder, "button_mult");
  g_signal_connect(data->button_mult, "clicked",
                   G_CALLBACK(on_button_mult_clicked), data);
  data->button_div = gtk_builder_get_object(data->builder, "button_div");
  g_signal_connect(data->button_div, "clicked",
                   G_CALLBACK(on_button_div_clicked), data);
  return;
}

void gtk_builder_connet_window_1_buttons_2(gtk_struct *data) {
  data->button_pow = gtk_builder_get_object(data->builder, "button_pow");
  g_signal_connect(data->button_pow, "clicked",
                   G_CALLBACK(on_button_pow_clicked), data);
  data->button_mod = gtk_builder_get_object(data->builder, "button_mod");
  g_signal_connect(data->button_mod, "clicked",
                   G_CALLBACK(on_button_mod_clicked), data);
  data->button_cos = gtk_builder_get_object(data->builder, "button_cos");
  g_signal_connect(data->button_cos, "clicked",
                   G_CALLBACK(on_button_cos_clicked), data);
  data->button_sin = gtk_builder_get_object(data->builder, "button_sin");
  g_signal_connect(data->button_sin, "clicked",
                   G_CALLBACK(on_button_sin_clicked), data);
  data->button_tan = gtk_builder_get_object(data->builder, "button_tan");
  g_signal_connect(data->button_tan, "clicked",
                   G_CALLBACK(on_button_tan_clicked), data);
  data->button_acos = gtk_builder_get_object(data->builder, "button_acos");
  g_signal_connect(data->button_acos, "clicked",
                   G_CALLBACK(on_button_acos_clicked), data);
  data->button_asin = gtk_builder_get_object(data->builder, "button_asin");
  g_signal_connect(data->button_asin, "clicked",
                   G_CALLBACK(on_button_asin_clicked), data);
  data->button_atan = gtk_builder_get_object(data->builder, "button_atan");
  g_signal_connect(data->button_atan, "clicked",
                   G_CALLBACK(on_button_atan_clicked), data);
  data->button_sqrt = gtk_builder_get_object(data->builder, "button_sqrt");
  g_signal_connect(data->button_sqrt, "clicked",
                   G_CALLBACK(on_button_sqrt_clicked), data);
  data->button_ln = gtk_builder_get_object(data->builder, "button_ln");
  g_signal_connect(data->button_ln, "clicked", G_CALLBACK(on_button_ln_clicked),
                   data);
  data->button_log = gtk_builder_get_object(data->builder, "button_log");
  g_signal_connect(data->button_log, "clicked",
                   G_CALLBACK(on_button_log_clicked), data);
  return;
}

void gtk_builder_connet_window_1_buttons_3(gtk_struct *data) {
  data->button_x = gtk_builder_get_object(data->builder, "button_x");
  g_signal_connect(data->button_x, "clicked", G_CALLBACK(on_button_x_clicked),
                   data);
  data->button_point = gtk_builder_get_object(data->builder, "button_point");
  g_signal_connect(data->button_point, "clicked",
                   G_CALLBACK(on_button_point_clicked), data);
  data->button_ac = gtk_builder_get_object(data->builder, "button_ac");
  g_signal_connect(data->button_ac, "clicked", G_CALLBACK(on_button_ac_clicked),
                   data);
  data->button_eq = gtk_builder_get_object(data->builder, "button_eq");
  g_signal_connect(data->button_eq, "clicked", G_CALLBACK(on_button_eq_clicked),
                   data);
  data->button_graph = gtk_builder_get_object(data->builder, "button_graph");
  g_signal_connect(data->button_graph, "clicked",
                   G_CALLBACK(on_button_graph_clicked), data);
  data->button_credit = gtk_builder_get_object(data->builder, "button_credit");
  g_signal_connect(data->button_credit, "clicked",
                   G_CALLBACK(on_button_credit_clicked), data);
  data->button_deposit =
      gtk_builder_get_object(data->builder, "button_deposit");
  g_signal_connect(data->button_deposit, "clicked",
                   G_CALLBACK(on_button_deposit_clicked), data);
  return;
}

void gtk_builder_connet_window_2_buttons_1(gtk_struct *data) {
  data->button_plot_graph =
      gtk_builder_get_object(data->builder, "button_plot_graph");
  g_signal_connect(data->button_plot_graph, "clicked",
                   G_CALLBACK(on_button_plot_graph_clicked), data);
  return;
}

void gtk_builder_connet_window_3_buttons_1(gtk_struct *data) {
  data->button_credit_calc =
      gtk_builder_get_object(data->builder, "button_credit_calc");
  g_signal_connect(data->button_credit_calc, "clicked",
                   G_CALLBACK(on_button_credit_calc_clicked), data);
  data->radio_button_credit_1 =
      gtk_builder_get_object(data->builder, "radio_button_credit_1");
  data->radio_button_credit_2 =
      gtk_builder_get_object(data->builder, "radio_button_credit_2");
  return;
}