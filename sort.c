#include "stack.h"
#include <stdlib.h>

Node *insertion_sort(Stack *stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    Stack *supported_stack = malloc(sizeof(Stack));
    if (supported_stack == NULL) {
        return NULL;
    }
    supported_stack->top = NULL;
    while (stack->top != NULL) {
        int current;
        pop(stack, &current);
        while (supported_stack->top != NULL && supported_stack->top->data < current) {
            int moved = supported_stack->top->data;
            pop(supported_stack, &moved);
            push(stack, moved);
        }
        push(supported_stack, current);
    }
    while (supported_stack->top != NULL) {
        int moved = supported_stack->top->data;
        pop(supported_stack, &moved);
        push(stack, moved);
    }
    free(supported_stack);
    return stack->top;
}

static void replase_stack(Stack *stack, Stack *extra_stack) {
    while (extra_stack->top != NULL) {
        int current;
        pop(extra_stack, &current);
        push(stack, current);
    }
}

static Stack *merge_sored(Stack *stack, Stack *extra_stack) {
    if (stack->top == NULL && extra_stack->top == NULL) {
        return NULL;
    }
    if (extra_stack->top == NULL) {
        return stack;
    }
    Stack *result_stack = malloc(sizeof(Stack));
    if (result_stack == NULL) {
        return NULL;
    }
    result_stack->top = NULL;
    while (stack->top != NULL && extra_stack->top != NULL) {
        int stack_top = stack->top->data;
        int extra_stack_top = extra_stack->top->data;
        if (stack_top >= extra_stack_top) {
            int moved = stack_top;
            pop(stack, &moved);
            push(result_stack, moved);
        } else {
            int moved = extra_stack_top;
            pop(extra_stack, &moved);
            push(result_stack, moved);
        }
    }
    while (stack->top != NULL) {
        int moved = stack->top->data;
        pop(stack, &moved);
        push(result_stack, moved);
    }
    while (extra_stack->top != NULL) {
        int moved = extra_stack->top->data;
        pop(extra_stack, &moved);
        push(result_stack, moved);
    }
    replase_stack(stack, result_stack);
    free(result_stack);
    return stack;
}

static int counter_of_elements(Stack *stack, Stack *extra_stack) {
    int counter = 0;
    while (stack->top != NULL) {
        int current;
        pop(stack, &current);
        push(extra_stack, current);
        counter++;
    }
    replase_stack(stack, extra_stack);
    return counter;
}

Node *merge_sort(Stack *stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    Stack *extra_stack = malloc(sizeof(Stack));
    if (extra_stack == NULL) {
        return NULL;
    }
    extra_stack->top = NULL;
    int count = counter_of_elements(stack, extra_stack);
    if (count <= 1) {
        free(extra_stack);
        return stack->top;
    }
    for (int i = 0; i < count / 2; i++) {
        int current;
        pop(stack, &current);
        push(extra_stack, current);
    }
    if (merge_sort(stack) == NULL || merge_sort(extra_stack) == NULL) {
        replase_stack(stack, extra_stack);
        free(extra_stack);
        return NULL;
    }

    if (merge_sored(stack, extra_stack) == NULL) {
        replase_stack(stack, extra_stack);
        free(extra_stack);
        return NULL;
    }
    free(extra_stack);
    return stack->top;
}
