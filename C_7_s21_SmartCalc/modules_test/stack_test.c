#include "modules_test.h"

// init_stack_by_null

START_TEST(stack_test_1) {
  stack *stack_1 = init_stack_by_null();
  ck_assert_ptr_null(stack_1);
}
END_TEST

// create_stack_element

START_TEST(stack_test_2) {
  stack *stack_element_1 = create_stack_element(123.4567, '#', 1, 1);
  ck_assert_double_eq(stack_element_1->value, 123.4567);
  ck_assert_int_eq(stack_element_1->operator, '#');
  ck_assert_int_eq(stack_element_1->operator_precedence, 1);
  ck_assert_int_eq(stack_element_1->token_type, 1);
  ck_assert_ptr_null(stack_element_1->next);
  free(stack_element_1);
}
END_TEST

// push_stack

START_TEST(stack_test_3) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  ck_assert_double_eq(stack_1->value, 3);
  ck_assert_int_eq(stack_1->operator, '$');
  ck_assert_int_eq(stack_1->operator_precedence, 3);
  ck_assert_int_eq(stack_1->token_type, 3);

  ck_assert_double_eq(stack_1->next->value, 2);
  ck_assert_int_eq(stack_1->next->operator, '@');
  ck_assert_int_eq(stack_1->next->operator_precedence, 2);
  ck_assert_int_eq(stack_1->next->token_type, 2);

  ck_assert_double_eq(stack_1->next->next->value, 1);
  ck_assert_int_eq(stack_1->next->next->operator, '#');
  ck_assert_int_eq(stack_1->next->next->operator_precedence, 1);
  ck_assert_int_eq(stack_1->next->next->token_type, 1);
  ck_assert_ptr_null(stack_1->next->next->next);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

// pop_stack

START_TEST(stack_test_4) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack_1 = pop_stack(stack_1);

  ck_assert_double_eq(stack_1->value, 2);
  ck_assert_int_eq(stack_1->operator, '@');
  ck_assert_int_eq(stack_1->operator_precedence, 2);
  ck_assert_int_eq(stack_1->token_type, 2);

  stack_1 = pop_stack(stack_1);

  ck_assert_double_eq(stack_1->value, 1);
  ck_assert_int_eq(stack_1->operator, '#');
  ck_assert_int_eq(stack_1->operator_precedence, 1);
  ck_assert_int_eq(stack_1->token_type, 1);
  ck_assert_ptr_null(stack_1->next);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

// peak_stack

START_TEST(stack_test_5) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack_1 = peak_stack(stack_1);

  ck_assert_double_eq(stack_1->value, 3);
  ck_assert_int_eq(stack_1->operator, '$');
  ck_assert_int_eq(stack_1->operator_precedence, 3);
  ck_assert_int_eq(stack_1->token_type, 3);
  ck_assert_ptr_null(stack_1->next->next->next);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

// move_to_next_element

START_TEST(stack_test_6) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack *stack_runner_1 = stack_1;
  stack_runner_1 = move_to_next_element(stack_runner_1);

  ck_assert_double_eq(stack_runner_1->value, 2);
  ck_assert_int_eq(stack_runner_1->operator, '@');
  ck_assert_int_eq(stack_runner_1->operator_precedence, 2);
  ck_assert_int_eq(stack_runner_1->token_type, 2);
  ck_assert_ptr_null(stack_runner_1->next->next);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

// reverse_stack

START_TEST(stack_test_7) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack *stack_2 = reverse_stack(stack_1);

  ck_assert_double_eq(stack_2->value, 1);
  ck_assert_int_eq(stack_2->operator, '#');
  ck_assert_int_eq(stack_2->operator_precedence, 1);
  ck_assert_int_eq(stack_2->token_type, 1);

  ck_assert_double_eq(stack_2->next->value, 2);
  ck_assert_int_eq(stack_2->next->operator, '@');
  ck_assert_int_eq(stack_2->next->operator_precedence, 2);
  ck_assert_int_eq(stack_2->next->token_type, 2);

  ck_assert_double_eq(stack_2->next->next->value, 3);
  ck_assert_int_eq(stack_2->next->next->operator, '$');
  ck_assert_int_eq(stack_2->next->next->operator_precedence, 3);
  ck_assert_int_eq(stack_2->next->next->token_type, 3);
  ck_assert_ptr_null(stack_2->next->next->next);

  stack_1 = destroy_stack(stack_1);
  stack_2 = destroy_stack(stack_2);

  ck_assert_ptr_null(stack_1);
  ck_assert_ptr_null(stack_2);
}
END_TEST

// destroy_stack

START_TEST(stack_test_8) {
  stack *stack_1 = init_stack_by_null();
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, 2, '@', 2, 2);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

// replace_x_value

START_TEST(stack_test_9) {
  stack *stack_1 = init_stack_by_null();
  double x_value_1 = 777.777;
  int is_x_in_stack = -1;
  stack_1 = push_stack(stack_1, 1, '#', 1, 1);
  stack_1 = push_stack(stack_1, NAN, 'x', NO_PRECED, DBL_TYPE);
  stack_1 = push_stack(stack_1, 3, '$', 3, 3);

  stack_1 = replace_x_value(stack_1, &x_value_1, &is_x_in_stack);

  ck_assert_double_eq(stack_1->next->value, x_value_1);
  ck_assert_int_eq(stack_1->next->operator, '\0');
  ck_assert_int_eq(stack_1->next->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->next->token_type, DBL_TYPE);
  ck_assert_ptr_null(stack_1->next->next->next);

  ck_assert_int_eq(is_x_in_stack, 1);

  stack_1 = destroy_stack(stack_1);

  ck_assert_ptr_null(stack_1);
}
END_TEST

Suite *suite(void) {
  Suite *suite = suite_create("\033[32m stack_test \033[0m");
  TCase *tcase = tcase_create("core");

  tcase_add_test(tcase, stack_test_1);
  tcase_add_test(tcase, stack_test_2);
  tcase_add_test(tcase, stack_test_3);
  tcase_add_test(tcase, stack_test_4);
  tcase_add_test(tcase, stack_test_5);
  tcase_add_test(tcase, stack_test_6);
  tcase_add_test(tcase, stack_test_7);
  tcase_add_test(tcase, stack_test_8);
  tcase_add_test(tcase, stack_test_9);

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
