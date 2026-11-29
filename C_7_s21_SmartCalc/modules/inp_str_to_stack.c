#include "modules.h"

void convert_inp_str_to_stack(char *inp_str, stack **out_stack_root,
                              int *error_str_convert) {
  if (inp_str != NULL) {
    *error_str_convert = 0;
    int error_unknown_symbol = 0;
    char *error_str_ptr = inp_str;
    change_separator_in_inp_str(inp_str, DBL_SEPARATOR);
    while ((*inp_str != '\0') && (error_unknown_symbol == 0)) {
      convert_double_to_stack(&inp_str, out_stack_root);
      convert_arithmetic_operator_to_stack(&inp_str, out_stack_root);
      convert_function_to_stack(&inp_str, out_stack_root);
      convert_x_to_stack(&inp_str, out_stack_root);
      convert_additional_operator_to_stack(&inp_str, out_stack_root);
      if (error_str_ptr == inp_str) {
        error_unknown_symbol = 1;
        *error_str_convert = 1;
      }
      error_str_ptr = inp_str;
    }
  }
  return;
}

void change_separator_in_inp_str(char *inp_str, char dbl_separator) {
  while (*inp_str != '\0') {
    if (*inp_str == ',' || *inp_str == '.') {
      *inp_str = dbl_separator;
    }
    inp_str++;
  }
  return;
}

void convert_double_to_stack(char **inp_str, stack **out_stack_root) {
  if ((**inp_str != '\0') &&
      ((**inp_str >= '0' && **inp_str <= '9') ||
       (((**inp_str == DBL_SEPARATOR)) &&
        (*(*inp_str + 1) >= '0' && *(*inp_str + 1) <= '9')))) {
    double value = 0;
    setlocale(LC_NUMERIC, "en_US.UTF-8");
    sscanf(*inp_str, "%lf", &value);
    *out_stack_root =
        push_stack(*out_stack_root, value, '\0', NO_PRECED, DBL_TYPE);

    int sep_count = 0;
    if ((**inp_str == DBL_SEPARATOR)) {
      while ((**inp_str >= '0' && **inp_str <= '9') ||
             (((**inp_str == DBL_SEPARATOR)) && (sep_count == 0))) {
        if ((**inp_str == DBL_SEPARATOR)) {
          sep_count++;
        }
        (*inp_str)++;
      }
    } else if (**inp_str >= '0' && **inp_str <= '9') {
      while ((**inp_str >= '0' && **inp_str <= '9') ||
             (((**inp_str == DBL_SEPARATOR)) && (sep_count == 0) &&
              (*(*inp_str + 1) >= '0' && *(*inp_str + 1) <= '9'))) {
        if ((**inp_str == DBL_SEPARATOR)) {
          sep_count++;
        }
        (*inp_str)++;
      }
    }
  }
  return;
}

void convert_arithmetic_operator_to_stack(char **inp_str,
                                          stack **out_stack_root) {
  if (**inp_str != '\0') {
    if (**inp_str == '(') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '(', NO_PRECED, L_PARENTHESIS_TYPE);
      (*inp_str)++;
    } else if (**inp_str == ')') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, ')', NO_PRECED, R_PARENTHESIS_TYPE);
      (*inp_str)++;
    } else if ((**inp_str == '+') && (*out_stack_root != NULL) &&
               (((*out_stack_root)->token_type == DBL_TYPE) ||
                ((*out_stack_root)->token_type == R_PARENTHESIS_TYPE))) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '+', ADD_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if ((**inp_str == '-') && (*out_stack_root != NULL) &&
               (((*out_stack_root)->token_type == DBL_TYPE) ||
                ((*out_stack_root)->token_type == R_PARENTHESIS_TYPE))) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '-', SUB_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if (**inp_str == '*') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '*', MULT_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if (**inp_str == '/') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '/', DIV_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if (**inp_str == '^') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, '^', POW_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if (strncmp(*inp_str, "mod", 3) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'm', MOD_PRECED, OP_TYPE);
      (*inp_str) = (*inp_str) + 3;
    } else if (**inp_str == '+') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'p', UNARY_PRECED, OP_TYPE);
      (*inp_str)++;
    } else if (**inp_str == '-') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'n', UNARY_PRECED, OP_TYPE);
      (*inp_str)++;
    }
  }
  return;
}

void convert_function_to_stack(char **inp_str, stack **out_stack_root) {
  if (**inp_str != '\0') {
    if (strncmp(*inp_str, "cos", 3) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'c', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 3;
    } else if (strncmp(*inp_str, "sin", 3) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 's', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 3;
    } else if (strncmp(*inp_str, "tan", 3) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 't', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 3;
    } else if (strncmp(*inp_str, "acos", 4) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'C', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 4;
    } else if (strncmp(*inp_str, "asin", 4) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'S', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 4;
    } else if (strncmp(*inp_str, "atan", 4) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'T', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 4;
    } else if (strncmp(*inp_str, "sqrt", 4) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'q', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 4;
    } else if (strncmp(*inp_str, "ln", 2) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'l', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 2;
    } else if (strncmp(*inp_str, "log", 3) == 0) {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'L', NO_PRECED, FUNC_TYPE);
      (*inp_str) = (*inp_str) + 3;
    }
  }
  return;
}

void convert_x_to_stack(char **inp_str, stack **out_stack_root) {
  if (**inp_str != '\0') {
    if (**inp_str == 'x') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, 'x', NO_PRECED, DBL_TYPE);
      (*inp_str)++;
    }
  }
  return;
}

void convert_additional_operator_to_stack(char **inp_str,
                                          stack **out_stack_root) {
  if (**inp_str != '\0') {
    if ((**inp_str == DBL_SEPARATOR) &&
        (*(*inp_str + 1) < '0' || *(*inp_str + 1) > '9')) {
      *out_stack_root = push_stack(*out_stack_root, NAN, DBL_SEPARATOR,
                                   NO_PRECED, DBL_SEPARATOR_TYPE);
      (*inp_str)++;
    }
    /*
    else if (**inp_str == ';') {
      *out_stack_root =
          push_stack(*out_stack_root, NAN, ';', NO_PRECED, SEMICOLON_TYPE);
      (*inp_str)++;
    }
    */
  }
  return;
}
