#include "modules_test.h"

// calculator_1_basic

START_TEST(calculator_test_1) {
  char inp_str_1[MAX_INP_STR_LEN] = "1+sin(0.777)";
  int is_x_in_stack = -1;
  int error_calc_1_basic = 0;
  double result = NAN;
  double answer = 1 + sin(0.777);

  result =
      calculator_1_basic(inp_str_1, NULL, &is_x_in_stack, &error_calc_1_basic);

  ck_assert_double_eq(result, answer);
}
END_TEST

START_TEST(calculator_test_2) {
  char inp_str_1[MAX_INP_STR_LEN] = "1+sin(x)";
  int is_x_in_stack = -1;
  int error_calc_1_basic = 0;
  double x_value_1 = 0.777;
  double result = NAN;
  double answer = 1 + sin(x_value_1);

  result = calculator_1_basic(inp_str_1, &x_value_1, &is_x_in_stack,
                              &error_calc_1_basic);

  ck_assert_double_eq(result, answer);
}
END_TEST

Suite *suite(void) {
  Suite *suite = suite_create("\033[32m calculator_test \033[0m");
  TCase *tcase = tcase_create("core");

  tcase_add_test(tcase, calculator_test_1);
  tcase_add_test(tcase, calculator_test_2);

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
