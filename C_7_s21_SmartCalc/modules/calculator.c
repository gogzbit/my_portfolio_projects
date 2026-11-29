#include "modules.h"

double calculator_1_basic(char *inp_str, double *x_value, int *is_x_in_stack,
                          int *error_calc_1_basic) {
  *error_calc_1_basic = 1;
  double result = 0.0;

  stack *stack_1 = init_stack_by_null();
  stack *stack_2 = init_stack_by_null();
  stack *stack_3 = init_stack_by_null();
  stack *stack_4 = init_stack_by_null();

  int error_str_convert = -1;
  convert_inp_str_to_stack(inp_str, &stack_1, &error_str_convert);
  if (error_str_convert == 0) {
    stack_2 = reverse_stack(stack_1);
    int error_shunting_yard_convert = -1;
    stack_3 = convert_stack_by_shunting_yard_algorithm(
        stack_2, &error_shunting_yard_convert);
    if (error_shunting_yard_convert == 0) {
      stack_4 = reverse_stack(stack_3);
      stack_4 = replace_x_value(stack_4, x_value, is_x_in_stack);
      /*
      output_stack(stack_2);
      output_stack(stack_3);
      output_stack(stack_4);
      */
      int error_calc_from_stack = -1;
      result = (double)calculation_from_stack(stack_4, &error_calc_from_stack);
      if (error_calc_from_stack == 0) {
        *error_calc_1_basic = 0;
      }
    }
  }

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);

  return result;
}
