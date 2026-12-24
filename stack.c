
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Node *push(Stack *stack, int data) {
    Node *new_element = malloc(sizeof(Node));
    if (new_element == NULL) {
        return NULL;
    }
    new_element->data = data;
    new_element->next = stack->top;
    stack->top = new_element    ;
    return new_element;
}

Node *pop(Stack *stack, int *removed_data) {
    if (stack->top == NULL) {
        return NULL;
    }
    *removed_data = stack->top->data;
    Node *new_top = stack->top->next;
    free(stack->top);
    stack->top = new_top;
    return new_top;
}
// Данную функцию если она необходима для реализации сортировок следует реализовать с использованием
// других функций работы со стеком, а не напрямую через структуру Node
//она не использовалась в коде так что я ее удалила

Node *stack_clear(Stack *stack) {
    int removed_data = 0;
    while (stack -> top != NULL) {
        stack->top = pop(stack, &removed_data);
    }
    return stack->top;
}

void stack_print(Stack *stack) {
    Node *current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    putchar('\n');
}

int is_empty(Stack *stack) {
    if(stack->top == NULL) {
        return 1;
    }
    return 0;
}

int* peek(Stack *stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    return &(stack->top->data);
}