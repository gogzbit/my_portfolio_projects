#ifndef SMART_CALC_H_
#define SMART_CALC_H_

#include <gtk/gtk.h>

#include "./modules/modules.h"

#define DRAWING_AREA_STEPS 10000
#define DRAWING_AREA_SLICES 6

typedef struct gtk {
  GtkBuilder *builder;
  GError *error;

  GObject *window_1;
  GObject *window_2;
  GObject *window_3;
  GObject *window_4;

  GObject *drawing_area;

  GObject *entry_inp;
  GObject *entry_main;
  GObject *entry_x;

  GObject *entry_x_min;
  GObject *entry_x_max;
  GObject *entry_y_min;
  GObject *entry_y_max;

  GObject *entry_credit_1;
  GObject *entry_credit_2;
  GObject *entry_credit_3;
  GObject *entry_credit_4;
  GObject *entry_credit_5;
  GObject *entry_credit_6;
  GObject *entry_credit_7;

  GObject *button_0;
  GObject *button_1;
  GObject *button_2;
  GObject *button_3;
  GObject *button_4;
  GObject *button_5;
  GObject *button_6;
  GObject *button_7;
  GObject *button_8;
  GObject *button_9;
  GObject *button_lp;
  GObject *button_rp;

  GObject *button_add;
  GObject *button_sub;
  GObject *button_mult;
  GObject *button_div;
  GObject *button_pow;
  GObject *button_mod;

  GObject *button_cos;
  GObject *button_sin;
  GObject *button_tan;
  GObject *button_acos;
  GObject *button_asin;
  GObject *button_atan;
  GObject *button_sqrt;
  GObject *button_ln;
  GObject *button_log;

  GObject *button_x;
  GObject *button_point;
  GObject *button_ac;
  GObject *button_eq;
  GObject *button_graph;
  GObject *button_credit;
  GObject *button_deposit;

  GObject *button_plot_graph;

  char inp_str_entry_main[MAX_INP_STR_LEN + 10];

  double x_min_value;
  double x_max_value;
  double y_min_value;
  double y_max_value;

  int error_get_x_min;
  int error_get_x_max;
  int error_get_y_min;
  int error_get_y_max;

  GObject *button_credit_calc;

  GObject *radio_button_credit_1;
  GObject *radio_button_credit_2;

  double entry_credit_1_value;
  double entry_credit_2_value;
  double entry_credit_3_value;
  double entry_credit_7_value;

  int credit_type;

  int error_get_entry_credit_1;
  int error_get_entry_credit_2;
  int error_get_entry_credit_3;
  int error_get_entry_credit_7;

} gtk_struct;

// GTK BUILDER INIT CONNECT FUNCTIONS:

void gtk_builder_connet_windows(gtk_struct *data);
void gtk_builder_connet_data_fields(gtk_struct *data);
void gtk_builder_connet_drawing_area(gtk_struct *data);

void gtk_builder_connet_window_1_buttons_1(gtk_struct *data);
void gtk_builder_connet_window_1_buttons_2(gtk_struct *data);
void gtk_builder_connet_window_1_buttons_3(gtk_struct *data);
void gtk_builder_connet_window_2_buttons_1(gtk_struct *data);
void gtk_builder_connet_window_3_buttons_1(gtk_struct *data);

void on_window_2_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data);
void on_window_3_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data);
void on_window_4_delete_event(GObject *object, GdkEvent *event,
                              gtk_struct *data);

void on_entry_main_grab_focus(GObject *object, gtk_struct *data);
void on_entry_x_grab_focus(GObject *object, gtk_struct *data);
void on_entry_main_activate(GObject *object, gtk_struct *data);
void on_entry_x_activate(GObject *object, gtk_struct *data);

void on_button_0_clicked(GObject *object, gtk_struct *data);
void on_button_1_clicked(GObject *object, gtk_struct *data);
void on_button_2_clicked(GObject *object, gtk_struct *data);
void on_button_3_clicked(GObject *object, gtk_struct *data);
void on_button_4_clicked(GObject *object, gtk_struct *data);
void on_button_5_clicked(GObject *object, gtk_struct *data);
void on_button_6_clicked(GObject *object, gtk_struct *data);
void on_button_7_clicked(GObject *object, gtk_struct *data);
void on_button_8_clicked(GObject *object, gtk_struct *data);
void on_button_9_clicked(GObject *object, gtk_struct *data);
void on_button_lp_clicked(GObject *object, gtk_struct *data);
void on_button_rp_clicked(GObject *object, gtk_struct *data);
void on_button_add_clicked(GObject *object, gtk_struct *data);
void on_button_sub_clicked(GObject *object, gtk_struct *data);
void on_button_mult_clicked(GObject *object, gtk_struct *data);
void on_button_div_clicked(GObject *object, gtk_struct *data);
void on_button_pow_clicked(GObject *object, gtk_struct *data);
void on_button_mod_clicked(GObject *object, gtk_struct *data);

void on_button_cos_clicked(GObject *object, gtk_struct *data);
void on_button_sin_clicked(GObject *object, gtk_struct *data);
void on_button_tan_clicked(GObject *object, gtk_struct *data);
void on_button_acos_clicked(GObject *object, gtk_struct *data);
void on_button_asin_clicked(GObject *object, gtk_struct *data);
void on_button_atan_clicked(GObject *object, gtk_struct *data);
void on_button_sqrt_clicked(GObject *object, gtk_struct *data);
void on_button_ln_clicked(GObject *object, gtk_struct *data);
void on_button_log_clicked(GObject *object, gtk_struct *data);

void on_button_x_clicked(GObject *object, gtk_struct *data);
void on_button_point_clicked(GObject *object, gtk_struct *data);
void on_button_semicolon_clicked(GObject *object, gtk_struct *data);
void on_button_ac_clicked(GObject *object, gtk_struct *data);
void on_button_eq_clicked(GObject *object, gtk_struct *data);
void on_button_graph_clicked(GObject *object, gtk_struct *data);
void on_button_credit_clicked(GObject *object, gtk_struct *data);
void on_button_deposit_clicked(GObject *object, gtk_struct *data);

void on_button_plot_graph_clicked(GObject *object, gtk_struct *data);

void on_button_credit_calc_clicked(GObject *object, gtk_struct *data);

// GTK CALCULATION HANDLER FUNCTIONS:

void calculator_1_basic_handler(char *inp_str, char *out_str, gtk_struct *data);
void get_value_from_entry(double *x, int *error_calculate_x,
                          GObject *entry_inp);

void calculator_1_plot_graph(GObject *object, cairo_t *cr, gtk_struct *data);
void plot_grid(GObject *object, cairo_t *cairo, gtk_struct *data,
               double drawing_area_width, double drawing_area_height);
void plot_graph(GObject *object, cairo_t *cairo, gtk_struct *data,
                double drawing_area_width, double drawing_area_height);

void calculator_2_credit_handler(gtk_struct *data);
void credit_anuitet_calc(double *monthly_pyament, double *total_over_payment,
                         double *total_payment, gtk_struct *data);
void credit_diferent_calc(double *monthly_pyament, double *total_over_payment,
                          double *total_payment, gtk_struct *data);

#endif