#include "../smart_calc.h"

void on_window_2_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data) {
  gtk_widget_hide_on_delete(GTK_WIDGET(data->window_2));
  return;
}

void on_window_3_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data) {
  gtk_widget_hide_on_delete(GTK_WIDGET(data->window_3));
  return;
}

void on_window_4_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data) {
  gtk_widget_hide_on_delete(GTK_WIDGET(data->window_4));
  return;
}

void on_entry_main_grab_focus(GObject *object, gtk_struct *data) {
  data->entry_inp = data->entry_main;

  gtk_widget_set_sensitive((GtkWidget *)data->button_0, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_1, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_2, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_3, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_4, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_5, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_6, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_7, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_8, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_9, TRUE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_lp, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_rp, TRUE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_add, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sub, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_mult, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_div, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_pow, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_mod, TRUE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_cos, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sin, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_tan, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_acos, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_asin, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_atan, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sqrt, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_ln, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_log, TRUE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_x, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_point, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_ac, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_eq, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_graph, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_credit, TRUE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_deposit, TRUE);
}

void on_entry_x_grab_focus(GObject *object, gtk_struct *data) {
  data->entry_inp = data->entry_x;

  gtk_widget_set_sensitive((GtkWidget *)data->button_lp, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_rp, FALSE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_add, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sub, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_mult, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_div, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_pow, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_mod, FALSE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_cos, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sin, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_tan, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_acos, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_asin, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_atan, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_sqrt, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_ln, FALSE);
  gtk_widget_set_sensitive((GtkWidget *)data->button_log, FALSE);

  gtk_widget_set_sensitive((GtkWidget *)data->button_x, FALSE);
}

void on_entry_main_activate(GObject *object, gtk_struct *data) {
  on_button_eq_clicked(object, data);
}

void on_entry_x_activate(GObject *object, gtk_struct *data) {
  on_button_eq_clicked(object, data);
}

void on_button_0_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "0");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_1_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "1");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_2_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "2");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_3_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "3");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_4_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "4");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_5_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "5");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_6_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "6");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_7_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "7");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_8_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "8");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_9_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "9");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_lp_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_rp_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, ")");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_add_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "+");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_sub_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "-");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_mult_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "*");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_div_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "/");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_pow_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "^");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_mod_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "mod");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_cos_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "cos(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_sin_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "sin(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_tan_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "tan(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_acos_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "acos(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_asin_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "asin(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_atan_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "atan(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_sqrt_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "sqrt(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_ln_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "ln(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_log_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "log(");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_x_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, "x");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_point_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char *out_str = strcat(inp_str, ".");
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_ac_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_inp);
  char out_str[MAX_INP_STR_LEN + 10] = "";
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_eq_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  char out_str[MAX_INP_STR_LEN + 10] = "";
  calculator_1_basic_handler(inp_str, out_str, data);
  gtk_entry_set_text(entry, (const gchar *)out_str);
  return;
}

void on_button_graph_clicked(GObject *object, gtk_struct *data) {
  gtk_widget_show_all(GTK_WIDGET(data->window_2));
  gtk_window_present((GtkWindow *)(data->window_2));
  return;
}

void on_button_credit_clicked(GObject *object, gtk_struct *data) {
  gtk_widget_show_all(GTK_WIDGET(data->window_3));
  gtk_window_present((GtkWindow *)(data->window_3));
  return;
}

void on_button_deposit_clicked(GObject *object, gtk_struct *data) {
  gtk_widget_show_all(GTK_WIDGET(data->window_4));
  gtk_window_present((GtkWindow *)(data->window_4));
  return;
}

void on_button_plot_graph_clicked(GObject *object, gtk_struct *data) {
  GtkEntry *entry = (GtkEntry *)(data->entry_main);
  strcpy(data->inp_str_entry_main, (char *)gtk_entry_get_text(entry));
  get_value_from_entry(&(data->x_min_value), &(data->error_get_x_min),
                       data->entry_x_min);
  get_value_from_entry(&(data->x_max_value), &(data->error_get_x_max),
                       data->entry_x_max);
  get_value_from_entry(&(data->y_min_value), &(data->error_get_y_min),
                       data->entry_y_min);
  get_value_from_entry(&(data->y_max_value), &(data->error_get_y_max),
                       data->entry_y_max);
  return;
}

void on_button_credit_calc_clicked(GObject *object, gtk_struct *data) {
  get_value_from_entry(&(data->entry_credit_1_value),
                       &(data->error_get_entry_credit_1), data->entry_credit_1);
  get_value_from_entry(&(data->entry_credit_2_value),
                       &(data->error_get_entry_credit_2), data->entry_credit_2);
  get_value_from_entry(&(data->entry_credit_3_value),
                       &(data->error_get_entry_credit_3), data->entry_credit_3);
  get_value_from_entry(&(data->entry_credit_7_value),
                       &(data->error_get_entry_credit_7), data->entry_credit_7);
  if (gtk_toggle_button_get_active(
          (GtkToggleButton *)data->radio_button_credit_1)) {
    data->credit_type = 1;
  }
  if (gtk_toggle_button_get_active(
          (GtkToggleButton *)data->radio_button_credit_2)) {
    data->credit_type = 2;
  }
  calculator_2_credit_handler(data);
  return;
}