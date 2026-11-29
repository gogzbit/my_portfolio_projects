#include "modules_test.h"

START_TEST(shunting_yard_algorithm_test_1) {
  char *inp_str_1 = NULL;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);

  ck_assert_ptr_null(stack_1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_2) {
  char inp_str_1[MAX_INP_STR_LEN] = "(1+2)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '+');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_3) {
  char inp_str_1[MAX_INP_STR_LEN] = "1+2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '+');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_4) {
  char inp_str_1[MAX_INP_STR_LEN] = "1-2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '-');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_5) {
  char inp_str_1[MAX_INP_STR_LEN] = "1*2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '*');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_6) {
  char inp_str_1[MAX_INP_STR_LEN] = "1/2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '/');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_7) {
  char inp_str_1[MAX_INP_STR_LEN] = "1^2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '^');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_8) {
  char inp_str_1[MAX_INP_STR_LEN] = "1mod2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'm');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_9) {
  char inp_str_1[MAX_INP_STR_LEN] = "+1";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'p');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_10) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_11) {
  char inp_str_1[MAX_INP_STR_LEN] = "cos(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'c');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_12) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 's');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_13) {
  char inp_str_1[MAX_INP_STR_LEN] = "tan(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 't');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_14) {
  char inp_str_1[MAX_INP_STR_LEN] = "acos(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'C');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_15) {
  char inp_str_1[MAX_INP_STR_LEN] = "asin(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'S');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_16) {
  char inp_str_1[MAX_INP_STR_LEN] = "atan(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'T');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_17) {
  char inp_str_1[MAX_INP_STR_LEN] = "sqrt(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'q');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_18) {
  char inp_str_1[MAX_INP_STR_LEN] = "ln(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'l');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_19) {
  char inp_str_1[MAX_INP_STR_LEN] = "log(1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'L');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_20) {
  /*
    char *inp_str_1 = "sin(1+2;3)";
    int error_str_convert = -1;
    int error_shunting_yard_convert=-1;

    stack *stack_1 = init_stack_by_null();
    convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
    stack *stack_2 = init_stack_by_null();
    stack_2 = reverse_stack(stack_1);
    stack *stack_3 = init_stack_by_null();
    stack_3 = convert_stack_by_shunting_yard_algorithm(stack_2,
    &error_shunting_yard_convert); stack *stack_4 = init_stack_by_null();
    stack_4 = reverse_stack(stack_3);

    stack_4 = peak_stack(stack_4);
    ck_assert_double_eq(stack_4->value, 1.0);
    stack_4 = pop_stack(stack_4);
    ck_assert_double_eq(stack_4->value, 2.0);
    stack_4 = pop_stack(stack_4);
    ck_assert_int_eq(stack_4->operator, '+');
    stack_4 = pop_stack(stack_4);
    ck_assert_double_eq(stack_4->value, 3.0);
    stack_4 = pop_stack(stack_4);
    ck_assert_int_eq(stack_4->operator, 's');

    destroy_stack(stack_1);
    destroy_stack(stack_2);
    destroy_stack(stack_3);
    destroy_stack(stack_4);
    */
}
END_TEST

START_TEST(shunting_yard_algorithm_test_21) {
  char inp_str_1[MAX_INP_STR_LEN] = "2/(3+2)*5";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 3.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 2.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '+');
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '/');
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 5.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '*');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_22) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin(2,3";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_23) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin2,3)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_24) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin(2";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_25) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin2)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_26) {
  char inp_str_1[MAX_INP_STR_LEN] = ",.sin2)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_27) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_28) {
  char inp_str_1[MAX_INP_STR_LEN] = "--1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_29) {
  char inp_str_1[MAX_INP_STR_LEN] = "---1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_30) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1-1";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '-');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_31) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1--1";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '-');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_32) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1---1)";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_33) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1--cos";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  stack_4 = peak_stack(stack_4);
  ck_assert_double_eq(stack_4->value, 1.0);
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');
  stack_4 = pop_stack(stack_4);
  ck_assert_double_eq(stack_4->operator, 'c');
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, 'n');
  stack_4 = pop_stack(stack_4);
  ck_assert_int_eq(stack_4->operator, '-');

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_34) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1---cos";
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  ck_assert_ptr_null(stack_3);
  ck_assert_int_eq(error_shunting_yard_convert, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(shunting_yard_algorithm_test_35) {
  /*
    char inp_str_1[MAX_INP_STR_LEN] = "1+2;3+4)";
    int error_str_convert = -1;
    int error_shunting_yard_convert=-1;

    stack *stack_1 = init_stack_by_null();
    convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
    stack *stack_2 = init_stack_by_null();
    stack_2 = reverse_stack(stack_1);
    stack *stack_3 = init_stack_by_null();
    stack_3 =
    convert_stack_by_shunting_yard_algorithm(stack_2,&error_shunting_yard_convert);
    stack *stack_4 = init_stack_by_null();
    stack_4 = reverse_stack(stack_3);

    ck_assert_ptr_null(stack_4);

    destroy_stack(stack_1);
    destroy_stack(stack_2);
    destroy_stack(stack_3);
    destroy_stack(stack_4);
  */
}
END_TEST

Suite *suite(void) {
  Suite *suite = suite_create("\033[32m shunting_yard_algorithm_test \033[0m");
  TCase *tcase = tcase_create("core");

  tcase_add_test(tcase, shunting_yard_algorithm_test_1);
  tcase_add_test(tcase, shunting_yard_algorithm_test_2);
  tcase_add_test(tcase, shunting_yard_algorithm_test_3);
  tcase_add_test(tcase, shunting_yard_algorithm_test_4);
  tcase_add_test(tcase, shunting_yard_algorithm_test_5);
  tcase_add_test(tcase, shunting_yard_algorithm_test_6);
  tcase_add_test(tcase, shunting_yard_algorithm_test_7);
  tcase_add_test(tcase, shunting_yard_algorithm_test_8);
  tcase_add_test(tcase, shunting_yard_algorithm_test_9);
  tcase_add_test(tcase, shunting_yard_algorithm_test_10);
  tcase_add_test(tcase, shunting_yard_algorithm_test_11);
  tcase_add_test(tcase, shunting_yard_algorithm_test_12);
  tcase_add_test(tcase, shunting_yard_algorithm_test_13);
  tcase_add_test(tcase, shunting_yard_algorithm_test_13);
  tcase_add_test(tcase, shunting_yard_algorithm_test_14);
  tcase_add_test(tcase, shunting_yard_algorithm_test_15);
  tcase_add_test(tcase, shunting_yard_algorithm_test_16);
  tcase_add_test(tcase, shunting_yard_algorithm_test_17);
  tcase_add_test(tcase, shunting_yard_algorithm_test_18);
  tcase_add_test(tcase, shunting_yard_algorithm_test_19);
  tcase_add_test(tcase, shunting_yard_algorithm_test_20);
  tcase_add_test(tcase, shunting_yard_algorithm_test_21);
  tcase_add_test(tcase, shunting_yard_algorithm_test_22);
  tcase_add_test(tcase, shunting_yard_algorithm_test_23);
  tcase_add_test(tcase, shunting_yard_algorithm_test_24);
  tcase_add_test(tcase, shunting_yard_algorithm_test_25);
  tcase_add_test(tcase, shunting_yard_algorithm_test_26);
  tcase_add_test(tcase, shunting_yard_algorithm_test_27);
  tcase_add_test(tcase, shunting_yard_algorithm_test_28);
  tcase_add_test(tcase, shunting_yard_algorithm_test_29);
  tcase_add_test(tcase, shunting_yard_algorithm_test_30);
  tcase_add_test(tcase, shunting_yard_algorithm_test_31);
  tcase_add_test(tcase, shunting_yard_algorithm_test_32);
  tcase_add_test(tcase, shunting_yard_algorithm_test_33);
  tcase_add_test(tcase, shunting_yard_algorithm_test_34);
  tcase_add_test(tcase, shunting_yard_algorithm_test_35);

  suite_add_tcase(suite, tcase);
  return suite;
}

void case_test_runner(Suite *suite, int *fail_count) {
  SRunner *suite_runner = srunner_create(suite);
  srunner_run_all(suite_runner, CK_NORMAL);
  *fail_count = srunner_ntests_failed(suite_runner);
  srunner_free(suite_runner);
}

int main(void) {
  int fail_count = 0;
  case_test_runner(suite(), &fail_count);

  return fail_count;
}
