#include "modules.h"

stack *init_stack_by_null() { return NULL; }

stack *create_stack_element(double value, char operator,
                            int operator_precedence, int token_type) {
  stack *stac_element = calloc(1, sizeof(stack));
  if (stac_element != NULL) {
    stac_element->value = value;
    stac_element->operator= operator;
    stac_element->operator_precedence = operator_precedence;
    stac_element->token_type = token_type;
    stac_element->next = NULL;
  }
  return stac_element;
}

stack *push_stack(stack *stac_root, double value, char operator,
                  int operator_precedence, int token_type) {
  stack *stack_new_element =
      create_stack_element(value, operator, operator_precedence, token_type);
  if (stack_new_element != NULL) {
    stack_new_element->next = stac_root;
    stac_root = stack_new_element;
  }
  return stac_root;
}

stack *pop_stack(stack *stac_root) {
  if (stac_root != NULL) {
    stack *stack_del_element = stac_root;
    stac_root = stac_root->next;
    free(stack_del_element);
  }
  return stac_root;
}

stack *peak_stack(stack *stac_root) { return stac_root; }

stack *move_to_next_element(stack *stac_root) {
  stack *stack_runner = stac_root;
  if (stack_runner != NULL) {
    stack_runner = stack_runner->next;
  }
  return stack_runner;
}

stack *reverse_stack(stack *stac_root) {
  stack *stack_root_inverted = NULL;
  stack *stack_runner = stac_root;
  while (stack_runner != NULL) {
    stack_root_inverted = push_stack(
        stack_root_inverted, stack_runner->value, stack_runner->operator,
        stack_runner->operator_precedence, stack_runner->token_type);
    stack_runner = stack_runner->next;
  }
  return stack_root_inverted;
}

stack *destroy_stack(stack *stac_root) {
  stack *stack_runner = stac_root;
  while (stack_runner != NULL) {
    stac_root = stac_root->next;
    free(stack_runner);
    stack_runner = stac_root;
  }
  stac_root = stack_runner;
  return stac_root;
}

stack *replace_x_value(stack *stac_root, double *const x_value,
                       int *is_x_in_stack) {
  stack *stack_runner = stac_root;
  if (x_value != NULL) {
    while (stack_runner != NULL) {
      if (stack_runner->operator== 'x') {
        stack_runner->value = *x_value;
        stack_runner->operator= '\0';
        stack_runner->operator_precedence = NO_PRECED;
        stack_runner->token_type = DBL_TYPE;
        *is_x_in_stack = 1;
      }
      stack_runner = stack_runner->next;
    }
  }
  return stac_root;
}

/*
void output_stack(stack *stac_root) {
  stack *stack_runner = stac_root;
  int i = 1;
  printf("\n............................................................\n");
  printf("%-7s %-25s %-15s %-15s %-15s\n", "№", "value", "operator",
         "precedence", "token_type");
  while (stack_runner != NULL) {
    printf("%-5.02d %-25.7lf %-15c %-15d %-15d\n", i, stack_runner->value,
           (stack_runner->operator== '\0') ? ' ' : stack_runner->operator,
           stack_runner->operator_precedence, stack_runner->token_type);
    i++;
    stack_runner = stack_runner->next;
  }
  printf("............................................................\n");
  return;
}
*/