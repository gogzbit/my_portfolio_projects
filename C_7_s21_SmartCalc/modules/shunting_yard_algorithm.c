#include "modules.h"

stack* convert_stack_by_shunting_yard_algorithm(
    stack* inp_stack_root, int* error_shunting_yard_convert) {
  stack* out_stack_root = init_stack_by_null();

  if (inp_stack_root != NULL) {
    *error_shunting_yard_convert = 0;
    stack* tmp_stack_root = init_stack_by_null();
    int error = 0;

    while (inp_stack_root != NULL) {
      token_is_double(&inp_stack_root, &out_stack_root);
      token_is_function(&inp_stack_root, &tmp_stack_root);
      /*
      token_is_semicolon(&inp_stack_root, &tmp_stack_root, &out_stack_root,
                         &error);
      */
      token_is_operator(&inp_stack_root, &tmp_stack_root, &out_stack_root,
                        &error);
      token_is_right_parenthesis(&inp_stack_root, &tmp_stack_root,
                                 &out_stack_root, &error);
      token_is_comma_point(&inp_stack_root, &error);
      inp_stack_root = move_to_next_element(inp_stack_root);
    }

    while (tmp_stack_root != NULL) {
      move_tokens_to_out_stack(&tmp_stack_root, &out_stack_root, &error);
    }

    if (error == 1) {
      *error_shunting_yard_convert = 1;
      out_stack_root = destroy_stack(out_stack_root);
    }
  }
  return out_stack_root;
}

void token_is_double(stack** inp_stack_root, stack** out_stack_root) {
  if ((*inp_stack_root)->token_type == DBL_TYPE) {
    *out_stack_root = push_stack(
        *out_stack_root, (*inp_stack_root)->value,
        (*inp_stack_root)->operator,(*inp_stack_root)->operator_precedence,
        (*inp_stack_root)->token_type);
  }
  return;
}

void token_is_function(stack** inp_stack_root, stack** tmp_stack_root) {
  if ((*inp_stack_root)->token_type == FUNC_TYPE ||
      (*inp_stack_root)->token_type == L_PARENTHESIS_TYPE) {
    *tmp_stack_root = push_stack(
        *tmp_stack_root, (*inp_stack_root)->value,
        (*inp_stack_root)->operator,(*inp_stack_root)->operator_precedence,
        (*inp_stack_root)->token_type);
  }
  return;
}

/*
void token_is_semicolon(stack** inp_stack_root, stack** tmp_stack_root,
                        stack** out_stack_root, int* error) {
  if ((*inp_stack_root)->token_type == SEMICOLON_TYPE) {
    while ((*tmp_stack_root != NULL) &&
           ((*tmp_stack_root)->token_type != L_PARENTHESIS_TYPE)) {
      *out_stack_root = push_stack(
          *out_stack_root, (*tmp_stack_root)->value,
          (*tmp_stack_root)->operator,(*tmp_stack_root)->operator_precedence,
          (*tmp_stack_root)->token_type);
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }
    if ((*tmp_stack_root == NULL) ||
        ((*tmp_stack_root)->token_type != L_PARENTHESIS_TYPE)) {
      *error = 1;
    }
  }
  return;
}
*/

void token_is_operator(stack** inp_stack_root, stack** tmp_stack_root,
                       stack** out_stack_root, int* error) {
  if ((*inp_stack_root)->token_type == OP_TYPE) {
    if ((*inp_stack_root)->next != NULL &&
        (*inp_stack_root)->operator_precedence == UNARY_PRECED &&
        (*inp_stack_root)->next->operator_precedence == UNARY_PRECED) {
      *error = 1;
    }

    while ((*tmp_stack_root != NULL) &&
           ((*tmp_stack_root)->token_type == OP_TYPE) &&
           (((*tmp_stack_root)->operator_precedence >
             (*inp_stack_root)->operator_precedence) ||
            ((*tmp_stack_root)->operator_precedence ==
                 (*inp_stack_root)->operator_precedence &&
             (*inp_stack_root)->operator!= '^'))) {
      *out_stack_root = push_stack(
          *out_stack_root, (*tmp_stack_root)->value,
          (*tmp_stack_root)->operator,(*tmp_stack_root)->operator_precedence,
          (*tmp_stack_root)->token_type);
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }

    if (*inp_stack_root != NULL) {
      *tmp_stack_root = push_stack(
          *tmp_stack_root, (*inp_stack_root)->value,
          (*inp_stack_root)->operator,(*inp_stack_root)->operator_precedence,
          (*inp_stack_root)->token_type);
    }
  }
  return;
}

void token_is_right_parenthesis(stack** inp_stack_root, stack** tmp_stack_root,
                                stack** out_stack_root, int* error) {
  if ((*inp_stack_root)->token_type == R_PARENTHESIS_TYPE) {
    while ((*tmp_stack_root != NULL) &&
           ((*tmp_stack_root)->token_type != L_PARENTHESIS_TYPE)) {
      *out_stack_root = push_stack(
          *out_stack_root, (*tmp_stack_root)->value,
          (*tmp_stack_root)->operator,(*tmp_stack_root)->operator_precedence,
          (*tmp_stack_root)->token_type);
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }
    if ((*tmp_stack_root == NULL) ||
        ((*tmp_stack_root)->token_type != L_PARENTHESIS_TYPE)) {
      *error = 1;
    }
    if ((*tmp_stack_root != NULL) &&
        ((*tmp_stack_root)->token_type == L_PARENTHESIS_TYPE)) {
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }
    if ((*tmp_stack_root != NULL) &&
        ((*tmp_stack_root)->token_type == FUNC_TYPE)) {
      *out_stack_root = push_stack(
          *out_stack_root, (*tmp_stack_root)->value,
          (*tmp_stack_root)->operator,(*tmp_stack_root)->operator_precedence,
          (*tmp_stack_root)->token_type);
      *tmp_stack_root = pop_stack(*tmp_stack_root);
    }
  }
  return;
}

void token_is_comma_point(stack** inp_stack_root, int* error) {
  if ((*inp_stack_root)->token_type == DBL_SEPARATOR_TYPE) {
    *error = 1;
  }
  return;
}

void move_tokens_to_out_stack(stack** tmp_stack_root, stack** out_stack_root,
                              int* error) {
  if (*tmp_stack_root != NULL) {
    if (((*tmp_stack_root)->token_type == L_PARENTHESIS_TYPE) ||
        ((*tmp_stack_root)->token_type == R_PARENTHESIS_TYPE)) {
      *error = 1;
    }
    *out_stack_root = push_stack(
        *out_stack_root, (*tmp_stack_root)->value,
        (*tmp_stack_root)->operator,(*tmp_stack_root)->operator_precedence,
        (*tmp_stack_root)->token_type);
    *tmp_stack_root = pop_stack(*tmp_stack_root);
  }
  return;
}
