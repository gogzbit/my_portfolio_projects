#include "../smart_calc.h"

void calculator_1_basic_handler(char *inp_str, char *out_str,
                                gtk_struct *data) {
  double result = 0.0;

  double x_value = 0.0;
  int error_get_x = -1;
  int is_x_in_stack = 0;
  get_value_from_entry(&x_value, &error_get_x, data->entry_x);

  int error_calc_1_basic = -1;
  result = calculator_1_basic(inp_str, &x_value, &is_x_in_stack,
                              &error_calc_1_basic);

  if ((error_calc_1_basic == 0) &&
      (is_x_in_stack == 0 || (is_x_in_stack == 1 && error_get_x == 0))) {
    setlocale(LC_NUMERIC, "en_US.UTF-8");
    sprintf(out_str, "%lf", result);
  } else {
    strcpy(out_str, ERROR_STR_MSG);
  }

  return;
}

void get_value_from_entry(double *x, int *error_get_x, GObject *entry_inp) {
  *error_get_x = 0;

  GtkEntry *entry = (GtkEntry *)(entry_inp);
  char inp_str[MAX_INP_STR_LEN + 10] = "";
  strcpy(inp_str, (char *)gtk_entry_get_text(entry));
  change_separator_in_inp_str(inp_str, DBL_SEPARATOR);
  setlocale(LC_NUMERIC, "en_US.UTF-8");
  char ch = '\0';
  if (sscanf(inp_str, "%lf%c", x, &ch) != 1) {
    *error_get_x = 1;
  }
  return;
}

void calculator_1_plot_graph(GObject *object, cairo_t *cairo,
                             gtk_struct *data) {
  gtk_widget_queue_draw(GTK_WIDGET(data->drawing_area));

  double drawing_area_width =
      (double)gtk_widget_get_allocated_width(GTK_WIDGET(data->drawing_area));
  double drawing_area_height =
      (double)gtk_widget_get_allocated_height(GTK_WIDGET(data->drawing_area));

  plot_grid(object, cairo, data, drawing_area_width, drawing_area_height);
  plot_graph(object, cairo, data, drawing_area_width, drawing_area_height);

  gtk_widget_queue_draw(GTK_WIDGET(data->drawing_area));

  return;
}

void plot_grid(GObject *object, cairo_t *cairo, gtk_struct *data,
               double drawing_area_width, double drawing_area_height) {
  cairo_select_font_face(cairo, "System-ui Regular", CAIRO_FONT_SLANT_NORMAL,
                         CAIRO_FONT_WEIGHT_BOLD);
  cairo_set_font_size(cairo, 10);
  cairo_set_source_rgb(cairo, 0.5, 0.5, 0.5);
  cairo_set_line_width(cairo, 0.5);

  char grid_values[MAX_INP_STR_LEN];
  for (int i = 1; i < DRAWING_AREA_SLICES; i++) {
    cairo_move_to(cairo, 0, i * drawing_area_height / DRAWING_AREA_SLICES);
    cairo_line_to(cairo, drawing_area_width,
                  i * drawing_area_height / DRAWING_AREA_SLICES);
    cairo_stroke(cairo);
    cairo_move_to(cairo, i * drawing_area_width / DRAWING_AREA_SLICES, 0);
    cairo_line_to(cairo, i * drawing_area_width / DRAWING_AREA_SLICES,
                  drawing_area_height);
    cairo_stroke(cairo);
  }

  setlocale(LC_NUMERIC, "en_US.UTF-8");
  for (int i = 1; i < DRAWING_AREA_SLICES; i++) {
    cairo_move_to(cairo, 0 + 10,
                  -5 + i * drawing_area_height / DRAWING_AREA_SLICES);
    sprintf(grid_values, "%lf",
            data->y_max_value - i * (data->y_max_value - data->y_min_value) /
                                    DRAWING_AREA_SLICES);
    cairo_show_text(cairo, grid_values);
    cairo_move_to(cairo, 5 + i * drawing_area_width / DRAWING_AREA_SLICES,
                  0 + 20);
    sprintf(grid_values, "%lf",
            data->x_min_value + i * (data->x_max_value - data->x_min_value) /
                                    DRAWING_AREA_SLICES);
    cairo_show_text(cairo, grid_values);
  }

  return;
}

void plot_graph(GObject *object, cairo_t *cairo, gtk_struct *data,
                double drawing_area_width, double drawing_area_height) {
  cairo_set_source_rgb(cairo, 0.27, 0.6, 1.0);
  cairo_set_line_width(cairo, 2.0);
  double step_drawing_area_width = drawing_area_width / DRAWING_AREA_STEPS;
  double step_drawing_area_height = drawing_area_height / DRAWING_AREA_STEPS;
  if ((data->x_max_value > data->x_min_value &&
       data->y_max_value > data->y_min_value) &&
      (data->error_get_x_min == 0 && data->error_get_x_max == 0 &&
       data->error_get_y_min == 0 && data->error_get_y_max == 0)) {
    double step_x_value =
        (data->x_max_value - data->x_min_value) / DRAWING_AREA_STEPS;
    double step_y_value =
        (data->y_max_value - data->y_min_value) / DRAWING_AREA_STEPS;

    double x_coord = 0.0;
    int previos_point_out_of_range = 1;
    for (x_coord = data->x_min_value; x_coord <= data->x_max_value;
         x_coord = x_coord + step_x_value) {
      double y_coord = 0.0;
      int is_x_in_stack = 0;
      int error_calc_1_basic = -1;
      y_coord = calculator_1_basic(data->inp_str_entry_main, &x_coord,
                                   &is_x_in_stack, &error_calc_1_basic);

      if (error_calc_1_basic == 0 && data->y_min_value <= y_coord &&
          y_coord <= data->y_max_value && previos_point_out_of_range == 0) {
        cairo_line_to(cairo,
                      step_drawing_area_width * (x_coord - data->x_min_value) /
                          step_x_value,
                      drawing_area_height - step_drawing_area_height *
                                                (y_coord - data->y_min_value) /
                                                step_y_value);
      }
      if (error_calc_1_basic == 0 && data->y_min_value <= y_coord &&
          y_coord <= data->y_max_value) {
        cairo_move_to(cairo,
                      step_drawing_area_width * (x_coord - data->x_min_value) /
                          step_x_value,
                      drawing_area_height - step_drawing_area_height *
                                                (y_coord - data->y_min_value) /
                                                step_y_value);
        previos_point_out_of_range = 0;
      } else {
        previos_point_out_of_range = 1;
      }
    }
    cairo_stroke(cairo);
  }
  return;
}

void calculator_2_credit_handler(gtk_struct *data) {
  char out_str[MAX_INP_STR_LEN + 10];
  if (data->error_get_entry_credit_1 == 0 &&
      data->error_get_entry_credit_2 == 0 &&
      data->error_get_entry_credit_3 == 0 &&
      data->error_get_entry_credit_7 == 0 && data->entry_credit_1_value >= 0 &&
      data->entry_credit_2_value > 0 && data->entry_credit_3_value > 0 &&
      (data->entry_credit_7_value > 0 &&
       data->entry_credit_7_value <= data->entry_credit_2_value &&
       data->entry_credit_7_value == trunc(data->entry_credit_7_value))) {
    double monthly_pyament = 0.0;
    double total_over_payment = 0.0;
    double total_payment = 0.0;

    if (data->credit_type == 1) {
      credit_anuitet_calc(&monthly_pyament, &total_over_payment, &total_payment,
                          data);

    } else if (data->credit_type == 2) {
      credit_diferent_calc(&monthly_pyament, &total_over_payment,
                           &total_payment, data);
    }
    setlocale(LC_NUMERIC, "en_US.UTF-8");
    sprintf(out_str, "%.2lf", monthly_pyament);
    gtk_entry_set_text((GtkEntry *)data->entry_credit_4,
                       (const gchar *)out_str);
    sprintf(out_str, "%.2lf", total_over_payment);
    gtk_entry_set_text((GtkEntry *)data->entry_credit_5,
                       (const gchar *)out_str);
    sprintf(out_str, "%.2lf", total_payment);
    gtk_entry_set_text((GtkEntry *)data->entry_credit_6,
                       (const gchar *)out_str);

  } else {
    out_str[0] = '\0';
    gtk_entry_set_text((GtkEntry *)data->entry_credit_4,
                       (const gchar *)out_str);
    gtk_entry_set_text((GtkEntry *)data->entry_credit_5,
                       (const gchar *)out_str);
    gtk_entry_set_text((GtkEntry *)data->entry_credit_6,
                       (const gchar *)out_str);
  }
  return;
}

void credit_anuitet_calc(double *monthly_pyament, double *total_over_payment,
                         double *total_payment, gtk_struct *data) {
  double monthly_rate = 0.0;
  monthly_rate = data->entry_credit_3_value / (100 * 12);
  *monthly_pyament =
      data->entry_credit_1_value *
      (monthly_rate / (1 - pow(1 + monthly_rate, -data->entry_credit_2_value)));
  *total_payment = *monthly_pyament * data->entry_credit_2_value;
  *total_over_payment = *total_payment - data->entry_credit_1_value;
  return;
}

void credit_diferent_calc(double *monthly_pyament, double *total_over_payment,
                          double *total_payment, gtk_struct *data) {
  double remainder = data->entry_credit_1_value;
  for (int i = 1; i <= data->entry_credit_2_value; i++) {
    double temp_monthly_payment =
        (data->entry_credit_1_value / data->entry_credit_2_value) +
        (remainder * data->entry_credit_3_value / (100 * 12));
    remainder = data->entry_credit_1_value -
                i * (data->entry_credit_1_value / data->entry_credit_2_value);
    *total_payment += temp_monthly_payment;
    if (i == data->entry_credit_7_value) {
      *monthly_pyament = temp_monthly_payment;
    }
  }
  *total_over_payment = *total_payment - data->entry_credit_1_value;
  return;
}