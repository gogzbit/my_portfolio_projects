#include "modules_test.h"

// convert_inp_str_to_stack

START_TEST(inp_str_to_stack_test_1) {
  stack *stack_1 = init_stack_by_null();
  char *inp_str_1 = NULL;
  int error_1 = -1;

  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);

  ck_assert_ptr_null(stack_1);
  ck_assert_int_eq(error_1, -1);
}
END_TEST

// change_separator_in_inp_str

START_TEST(inp_str_to_stack_test_2) {
  char inp_str_1[MAX_INP_STR_LEN] = "0,.0";

  char inp_str_2[MAX_INP_STR_LEN] = "0,.0";
  inp_str_2[1] = DBL_SEPARATOR;
  inp_str_2[2] = DBL_SEPARATOR;

  change_separator_in_inp_str(inp_str_1, DBL_SEPARATOR);
  ck_assert_str_eq(inp_str_1, inp_str_2);
}
END_TEST

// convert_double_to_stack

START_TEST(inp_str_to_stack_test_3) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "0.1234567";
  int error_1 = -1;

  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);

  ck_assert_double_eq(stack_1->value, 0.1234567);
  ck_assert_int_eq(stack_1->operator, '\0');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, DBL_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);

  stack *stack_2 = init_stack_by_null();
  char inp_str_2[MAX_INP_STR_LEN] = "1234567890.1234567";

  convert_inp_str_to_stack(inp_str_2, &stack_2, &error_1);

  ck_assert_double_eq(stack_2->value, 1234567890.1234567);
  ck_assert_int_eq(stack_2->operator, '\0');
  ck_assert_int_eq(stack_2->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_2->token_type, DBL_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_2 = destroy_stack(stack_2);
  ck_assert_ptr_null(stack_2);

  stack *stack_3 = init_stack_by_null();
  char inp_str_3[MAX_INP_STR_LEN] = ".123456789";

  convert_inp_str_to_stack(inp_str_3, &stack_3, &error_1);

  ck_assert_double_eq(stack_3->value, 0.123456789);
  ck_assert_int_eq(stack_3->operator, '\0');
  ck_assert_int_eq(stack_3->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_3->token_type, DBL_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_3 = destroy_stack(stack_3);
  ck_assert_ptr_null(stack_3);
}
END_TEST

// convert_arithmetic_operator_to_stack

START_TEST(inp_str_to_stack_test_4_1) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "(";
  int error_1 = -1;

  inp_str_1[0] = '(';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, '(');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, L_PARENTHESIS_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = ')';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, ')');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, R_PARENTHESIS_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '1';
  inp_str_1[1] = '+';
  inp_str_1[2] = '1';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->next->value);
  ck_assert_int_eq(stack_1->next->operator, '+');
  ck_assert_int_eq(stack_1->next->operator_precedence, ADD_PRECED);
  ck_assert_int_eq(stack_1->next->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_4_2) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "(";
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '1';
  inp_str_1[1] = '-';
  inp_str_1[2] = '1';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->next->value);
  ck_assert_int_eq(stack_1->next->operator, '-');
  ck_assert_int_eq(stack_1->next->operator_precedence, SUB_PRECED);
  ck_assert_int_eq(stack_1->next->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '*';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, '*');
  ck_assert_int_eq(stack_1->operator_precedence, MULT_PRECED);
  ck_assert_int_eq(stack_1->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '/';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, '/');
  ck_assert_int_eq(stack_1->operator_precedence, DIV_PRECED);
  ck_assert_int_eq(stack_1->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_4_3) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "(";
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '^';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, '^');
  ck_assert_int_eq(stack_1->operator_precedence, POW_PRECED);
  ck_assert_int_eq(stack_1->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'm';
  inp_str_1[1] = 'o';
  inp_str_1[2] = 'd';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'm');
  ck_assert_int_eq(stack_1->operator_precedence, MOD_PRECED);
  ck_assert_int_eq(stack_1->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_4_4) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "(";
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '+';
  inp_str_1[1] = '1';
  inp_str_1[2] = '+';
  inp_str_1[3] = '+';
  inp_str_1[4] = '1';
  inp_str_1[5] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->next->value);
  ck_assert_int_eq(stack_1->next->operator, 'p');
  ck_assert_int_eq(stack_1->next->operator_precedence, UNARY_PRECED);
  ck_assert_int_eq(stack_1->next->token_type, OP_TYPE);
  ck_assert_double_nan(stack_1->next->next->value);
  ck_assert_int_eq(stack_1->next->next->operator, '+');
  ck_assert_int_eq(stack_1->next->next->operator_precedence, ADD_PRECED);
  ck_assert_int_eq(stack_1->next->next->token_type, OP_TYPE);
  ck_assert_double_nan(stack_1->next->next->next->next->value);
  ck_assert_int_eq(stack_1->next->next->next->next->operator, 'p');
  ck_assert_int_eq(stack_1->next->next->next->next->operator_precedence,
                   UNARY_PRECED);
  ck_assert_int_eq(stack_1->next->next->next->next->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_4_5) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN] = "(";
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = '-';
  inp_str_1[1] = '1';
  inp_str_1[2] = '-';
  inp_str_1[3] = '-';
  inp_str_1[4] = '1';
  inp_str_1[5] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->next->value);
  ck_assert_int_eq(stack_1->next->operator, 'n');
  ck_assert_int_eq(stack_1->next->operator_precedence, UNARY_PRECED);
  ck_assert_int_eq(stack_1->next->token_type, OP_TYPE);
  ck_assert_double_nan(stack_1->next->next->value);
  ck_assert_int_eq(stack_1->next->next->operator, '-');
  ck_assert_int_eq(stack_1->next->next->operator_precedence, SUB_PRECED);
  ck_assert_int_eq(stack_1->next->next->token_type, OP_TYPE);
  ck_assert_double_nan(stack_1->next->next->next->next->value);
  ck_assert_int_eq(stack_1->next->next->next->next->operator, 'n');
  ck_assert_int_eq(stack_1->next->next->next->next->operator_precedence,
                   UNARY_PRECED);
  ck_assert_int_eq(stack_1->next->next->next->next->token_type, OP_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

// convert_function_to_stack

START_TEST(inp_str_to_stack_test_5_1) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  inp_str_1[0] = 'c';
  inp_str_1[1] = 'o';
  inp_str_1[2] = 's';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'c');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 's';
  inp_str_1[1] = 'i';
  inp_str_1[2] = 'n';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 's');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 't';
  inp_str_1[1] = 'a';
  inp_str_1[2] = 'n';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 't');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_5_2) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'a';
  inp_str_1[1] = 'c';
  inp_str_1[2] = 'o';
  inp_str_1[3] = 's';
  inp_str_1[4] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'C');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'a';
  inp_str_1[1] = 's';
  inp_str_1[2] = 'i';
  inp_str_1[3] = 'n';
  inp_str_1[4] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'S');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'a';
  inp_str_1[1] = 't';
  inp_str_1[2] = 'a';
  inp_str_1[3] = 'n';
  inp_str_1[4] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'T');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

START_TEST(inp_str_to_stack_test_5_3) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 's';
  inp_str_1[1] = 'q';
  inp_str_1[2] = 'r';
  inp_str_1[3] = 't';
  inp_str_1[4] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'q');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'l';
  inp_str_1[1] = 'n';
  inp_str_1[2] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'l');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  inp_str_1[0] = 'l';
  inp_str_1[1] = 'o';
  inp_str_1[2] = 'g';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'L');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, FUNC_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

// convert_x_to_stack

START_TEST(inp_str_to_stack_test_6) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  inp_str_1[0] = 'x';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, 'x');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, DBL_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

// convert_additional_operator_to_stack

START_TEST(inp_str_to_stack_test_7) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  /*
  inp_str_1[0] = ';';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, ';');
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, SEMICOLON_TYPE);
  */

  inp_str_1[0] = '.';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, DBL_SEPARATOR);
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, DBL_SEPARATOR_TYPE);
  ck_assert_int_eq(error_1, 0);

  inp_str_1[0] = ',';
  inp_str_1[1] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_double_nan(stack_1->value);
  ck_assert_int_eq(stack_1->operator, DBL_SEPARATOR);
  ck_assert_int_eq(stack_1->operator_precedence, NO_PRECED);
  ck_assert_int_eq(stack_1->token_type, DBL_SEPARATOR_TYPE);
  ck_assert_int_eq(error_1, 0);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

// error check

START_TEST(inp_str_to_stack_test_8) {
  stack *stack_1 = init_stack_by_null();
  char inp_str_1[MAX_INP_STR_LEN];
  int error_1 = -1;

  inp_str_1[0] = 'a';
  inp_str_1[1] = '+';
  inp_str_1[2] = '1';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_int_eq(error_1, 1);

  inp_str_1[0] = '1';
  inp_str_1[1] = '+';
  inp_str_1[2] = 'a';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_int_eq(error_1, 1);

  inp_str_1[0] = 'l';
  inp_str_1[1] = 'a';
  inp_str_1[2] = 'g';
  inp_str_1[3] = '\0';
  convert_inp_str_to_stack(inp_str_1, &stack_1, &error_1);
  ck_assert_int_eq(error_1, 1);

  stack_1 = destroy_stack(stack_1);
  ck_assert_ptr_null(stack_1);
}
END_TEST

Suite *suite(void) {
  Suite *suite = suite_create("\033[32m inp_str_to_stack_test \033[0m");
  TCase *tcase = tcase_create("core");

  tcase_add_test(tcase, inp_str_to_stack_test_1);
  tcase_add_test(tcase, inp_str_to_stack_test_2);
  tcase_add_test(tcase, inp_str_to_stack_test_3);
  tcase_add_test(tcase, inp_str_to_stack_test_4_1);
  tcase_add_test(tcase, inp_str_to_stack_test_4_2);
  tcase_add_test(tcase, inp_str_to_stack_test_4_3);
  tcase_add_test(tcase, inp_str_to_stack_test_4_4);
  tcase_add_test(tcase, inp_str_to_stack_test_4_5);
  tcase_add_test(tcase, inp_str_to_stack_test_5_1);
  tcase_add_test(tcase, inp_str_to_stack_test_5_2);
  tcase_add_test(tcase, inp_str_to_stack_test_5_3);
  tcase_add_test(tcase, inp_str_to_stack_test_6);
  tcase_add_test(tcase, inp_str_to_stack_test_7);
  tcase_add_test(tcase, inp_str_to_stack_test_8);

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
