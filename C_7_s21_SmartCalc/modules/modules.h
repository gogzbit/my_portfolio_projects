#ifndef MODULES_H_
#define MODULES_H_

#define _POSIX_C_SOURCE 200809L

#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INP_STR_LEN 255
#define DBL_SEPARATOR '.'
#define ERROR_STR_MSG "ERROR"

typedef struct stack_calc {
  double value;
  char operator;
  int operator_precedence;
  int token_type;
  struct stack_calc *next;
} stack;

enum stack_operator_precedence {
  NO_PRECED = 0,
  ADD_PRECED = 1,
  SUB_PRECED = 1,
  MULT_PRECED = 2,
  DIV_PRECED = 2,
  POW_PRECED = 3,
  MOD_PRECED = 2,
  UNARY_PRECED = 4
};

enum stack_token_type {
  ERROR_TYPE = 0,
  DBL_TYPE = 1,
  L_PARENTHESIS_TYPE = 2,
  R_PARENTHESIS_TYPE = 3,
  OP_TYPE = 4,
  FUNC_TYPE = 5,
  SEMICOLON_TYPE = 6,
  DBL_SEPARATOR_TYPE = 7
};

// STACK FUNCTIONS:

stack *init_stack_by_null();
stack *create_stack_element(double value, char operator,
                            int operator_precedence, int token_type);
stack *push_stack(stack *stac_root, double value, char operator,
                  int operator_precedence, int token_type);
stack *pop_stack(stack *stac_root);
stack *peak_stack(stack *stac_root);
stack *move_to_next_element(stack *stac_root);
stack *reverse_stack(stack *stac_root);
stack *destroy_stack(stack *stac_root);
stack *replace_x_value(stack *stac_root, double *const x_value,
                       int *is_x_in_stack);
/*
void output_stack(stack *stac_root);
*/

// INPUT STRING TO STACK FUCNTIONS:

void convert_inp_str_to_stack(char *inp_str, stack **out_stack_root,
                              int *error_str_convert);
void change_separator_in_inp_str(char *inp_str, char dbl_separator);
void convert_double_to_stack(char **inp_str, stack **out_stack_root);
void convert_arithmetic_operator_to_stack(char **inp_str,
                                          stack **out_stack_root);
void convert_function_to_stack(char **inp_str, stack **out_stack_root);
void convert_x_to_stack(char **inp_str, stack **out_stack_root);
void convert_additional_operator_to_stack(char **inp_str,
                                          stack **out_stack_root);

// SHINTING YARD ALGORITHM FUNCTIONS:

stack *convert_stack_by_shunting_yard_algorithm(
    stack *inp_stack_root, int *error_shunting_yard_convert);
void token_is_double(stack **inp_stack_root, stack **out_stack_root);
void token_is_function(stack **inp_stack_root, stack **tmp_stack_root);
/*
void token_is_semicolon(stack **inp_stack_root, stack **tmp_stack_root,
                        stack **out_stack_root, int *error);
*/
void token_is_operator(stack **inp_stack_root, stack **tmp_stack_root,
                       stack **out_stack_root, int *error);
void token_is_right_parenthesis(stack **inp_stack_root, stack **tmp_stack_root,
                                stack **out_stack_root, int *error);
void token_is_comma_point(stack **inp_stack_root, int *error);
void move_tokens_to_out_stack(stack **tmp_stack_root, stack **out_stack_root,
                              int *error);

// CALCULATION FROM STACK FUNCTIONS:

long double calculation_from_stack(stack *inp_stack_root,
                                   int *error_calc_from_stack);
void arithmetic_operator_handling(stack **inp_stack_root,
                                  stack **tmp_stack_root, long double *result,
                                  int *error);
void function_handling(stack **inp_stack_root, stack **tmp_stack_root,
                       long double *result, int *error);

// CALCULATOR FUNCTIONS:

double calculator_1_basic(char *inp_str, double *x_value, int *is_x_in_stack,
                          int *error_calc_1_basic);

#endif