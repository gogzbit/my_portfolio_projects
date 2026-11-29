#include "modules.h"

long double calculation_from_stack(stack *inp_stack_root,
                                   int *error_calc_from_stack) {
  long double result = 0.0;
  if (inp_stack_root != NULL) {
    *error_calc_from_stack = 0;  //// обра
    stack *tmp_stack_root = init_stack_by_null();

    int error = 0;

    while (inp_stack_root != NULL) {
      while ((inp_stack_root != NULL) &&
             (inp_stack_root->token_type == DBL_TYPE)) {
        tmp_stack_root = push_stack(
            tmp_stack_root, inp_stack_root->value, inp_stack_root->operator,
            inp_stack_root->operator_precedence, inp_stack_root->token_type);
        inp_stack_root = move_to_next_element(inp_stack_root);
      }

      arithmetic_operator_handling(&inp_stack_root, &tmp_stack_root, &result,
                                   &error);
      function_handling(&inp_stack_root, &tmp_stack_root, &result, &error);
      inp_stack_root = move_to_next_element(inp_stack_root);
    }

    result = (long double)tmp_stack_root->value;
    tmp_stack_root = pop_stack(tmp_stack_root);

    if ((error == 1) || (tmp_stack_root != NULL)) {
      *error_calc_from_stack = 1;
    }

    tmp_stack_root = destroy_stack(tmp_stack_root);
  }
  return result;
}

void arithmetic_operator_handling(stack **inp_stack_root,
                                  stack **tmp_stack_root, long double *result,
                                  int *error) {
  if ((*inp_stack_root != NULL) && ((*inp_stack_root)->token_type == OP_TYPE)) {
    long double value_1 = 0.0;
    long double value_2 = 0.0;

    if ((*tmp_stack_root == NULL) ||
        ((*tmp_stack_root)->token_type != DBL_TYPE)) {
      *error = 1;
    } else if (((*inp_stack_root)->operator!= 'p') &&
               ((*inp_stack_root)->operator!= 'n') &&
               (((*tmp_stack_root)->next == NULL) ||
                ((*tmp_stack_root)->next->token_type != DBL_TYPE))) {
      *error = 1;
    }

    if (*tmp_stack_root != NULL) {
      value_2 = (long double)(*tmp_stack_root)->value;
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }
    if (((*inp_stack_root)->operator!= 'p') &&
        ((*inp_stack_root)->operator!= 'n')) {
      if (*tmp_stack_root != NULL) {
        value_1 = (long double)(*tmp_stack_root)->value;
        *tmp_stack_root = pop_stack(*tmp_stack_root);
      }
    }

    if ((*inp_stack_root)->operator== '+') {
      *result = value_1 + value_2;
    } else if ((*inp_stack_root)->operator== '-') {
      *result = value_1 - value_2;
    } else if ((*inp_stack_root)->operator== '*') {
      *result = value_1 * value_2;
    } else if ((*inp_stack_root)->operator== '/') {
      *result = value_1 / value_2;
    } else if ((*inp_stack_root)->operator== '^') {
      *result = (long double)pow((double)value_1, (double)value_2);
    } else if ((*inp_stack_root)->operator== 'm') {
      *result = (long double)fmod((double)value_1, (double)value_2);
    } else if ((*inp_stack_root)->operator== 'p') {
      *result = (+1.0) * value_2;
    } else if ((*inp_stack_root)->operator== 'n') {
      *result = (-1.0) * value_2;
    }
    *tmp_stack_root = push_stack(*tmp_stack_root, (double)(*result), '\0',
                                 NO_PRECED, DBL_TYPE);
  }
  return;
}

void function_handling(stack **inp_stack_root, stack **tmp_stack_root,
                       long double *result, int *error) {
  if ((*inp_stack_root != NULL) &&
      ((*inp_stack_root)->token_type == FUNC_TYPE)) {
    long double value_1 = 0.0;

    if (*tmp_stack_root == NULL) {
      *error = 1;
    }
    if ((*tmp_stack_root != NULL) &&
        ((*tmp_stack_root)->token_type != DBL_TYPE)) {
      *error = 1;
    }

    if (*tmp_stack_root != NULL) {
      value_1 = (long double)(*tmp_stack_root)->value;
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }

    if ((*inp_stack_root)->operator== 'c') {
      *result = (long double)cos((double)value_1);
    } else if ((*inp_stack_root)->operator== 's') {
      *result = (long double)sin((double)value_1);
    } else if ((*inp_stack_root)->operator== 't') {
      *result = (long double)tan((double)value_1);
    } else if ((*inp_stack_root)->operator== 'C') {
      *result = (long double)acos((double)value_1);
    } else if ((*inp_stack_root)->operator== 'S') {
      *result = (long double)asin((double)value_1);
    } else if ((*inp_stack_root)->operator== 'T') {
      *result = (long double)atan((double)value_1);
    } else if ((*inp_stack_root)->operator== 'q') {
      *result = (long double)sqrt((double)value_1);
    } else if ((*inp_stack_root)->operator== 'l') {
      *result = (long double)log((double)value_1);
    } else if ((*inp_stack_root)->operator== 'L') {
      *result = (long double)log10((double)value_1);
    }
    *tmp_stack_root = push_stack(*tmp_stack_root, (double)(*result), '\0',
                                 NO_PRECED, DBL_TYPE);
  }
  return;
}