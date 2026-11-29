#include "modules_test.h"

START_TEST(calculation_from_stack_test_1) {
  char inp_str_1[MAX_INP_STR_LEN] = "1";
  long double answer = 1.0;
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_2) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1";
  long double answer = -1.0;
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_3) {
  char inp_str_1[MAX_INP_STR_LEN] = "+1+2";
  long double answer = +1.0 + 2.0;
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_4) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1-2";
  long double answer = -1.0 - 2.0;
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_5) {
  char inp_str_1[MAX_INP_STR_LEN] = "-1-(-(-2))";
  long double answer = -1.0 - (-(-2.0));
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_6) {
  char inp_str_1[MAX_INP_STR_LEN] = "-(-(-1))-(-(-(-(-2))))";
  long double answer = -(-(-1.0)) - (-(-(-(-2.0))));
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_7) {
  char inp_str_1[MAX_INP_STR_LEN] = "-(+(-1))-(-(-(+(-2))))";
  long double answer = -(+(-1.0)) - (-(-(+(-2.0))));
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_8) {
  char inp_str_1[MAX_INP_STR_LEN] = ".786+(-1.2356)-543*.9/32";
  long double answer = .786 + (-1.2356) - 543 * .9 / 32;
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_9) {
  char inp_str_1[MAX_INP_STR_LEN] = "sin(cos(tan(3)))";
  long double answer = sin(cos(tan(3)));
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_10) {
  char inp_str_1[MAX_INP_STR_LEN] = "asin(.7)+acos(-.6)-atan(3)";
  long double answer = asin(.7) + acos(-.6) - atan(3);
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_11) {
  char inp_str_1[MAX_INP_STR_LEN] =
      "sqrt(ln(asin(.7)+acos(-.6)-atan(3))+log(asin(.7)+acos(-.6)-atan(3)))";
  long double answer = sqrt(log(asin(.7) + acos(-.6) - atan(3)) +
                            log10(asin(.7) + acos(-.6) - atan(3)));
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_12) {
  char inp_str_1[MAX_INP_STR_LEN] =
      "(4.56^(sqrt(ln(asin(.7)+acos(-.6)-atan(3))+log(asin(.7)+acos(-.6)-atan("
      "3))))mod0.123)";
  long double answer =
      fmod(pow(4.56, sqrt(log(asin(.7) + acos(-.6) - atan(3)) +
                          log10(asin(.7) + acos(-.6) - atan(3)))),
           0.123);
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, answer);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_13) {
  char inp_str_1[MAX_INP_STR_LEN] = "sincos";
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, result);
  ck_assert_int_eq(error_calc_from_stack, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_14) {
  char inp_str_1[MAX_INP_STR_LEN] = "*";
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = 0;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, result);
  ck_assert_int_eq(error_calc_from_stack, 1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

START_TEST(calculation_from_stack_test_15) {
  char inp_str_1[MAX_INP_STR_LEN] = "+*--1";
  long double result = 0.0;
  int error_str_convert = -1;
  int error_shunting_yard_convert = -1;
  int error_calc_from_stack = -1;

  stack *stack_1 = init_stack_by_null();
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_str_convert);
  stack *stack_2 = reverse_stack(stack_1);
  stack *stack_3 = convert_stack_by_shunting_yard_algorithm(
      stack_2, &error_shunting_yard_convert);
  stack *stack_4 = reverse_stack(stack_3);

  result = calculation_from_stack(stack_4, &error_calc_from_stack);

  ck_assert_ldouble_eq(result, result);
  ck_assert_int_eq(error_calc_from_stack, -1);

  destroy_stack(stack_1);
  destroy_stack(stack_2);
  destroy_stack(stack_3);
  destroy_stack(stack_4);
}
END_TEST

Suite *suite(void) {
  Suite *suite = suite_create("\033[32m calculation_from_stack_test \033[0m");
  TCase *tcase = tcase_create("core");

  tcase_add_test(tcase, calculation_from_stack_test_1);
  tcase_add_test(tcase, calculation_from_stack_test_2);
  tcase_add_test(tcase, calculation_from_stack_test_3);
  tcase_add_test(tcase, calculation_from_stack_test_4);
  tcase_add_test(tcase, calculation_from_stack_test_5);
  tcase_add_test(tcase, calculation_from_stack_test_6);
  tcase_add_test(tcase, calculation_from_stack_test_7);
  tcase_add_test(tcase, calculation_from_stack_test_8);
  tcase_add_test(tcase, calculation_from_stack_test_9);
  tcase_add_test(tcase, calculation_from_stack_test_10);
  tcase_add_test(tcase, calculation_from_stack_test_11);
  tcase_add_test(tcase, calculation_from_stack_test_12);
  tcase_add_test(tcase, calculation_from_stack_test_13);
  tcase_add_test(tcase, calculation_from_stack_test_14);
  tcase_add_test(tcase, calculation_from_stack_test_15);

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
