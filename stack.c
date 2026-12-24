
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Node *push(Stack *top, int data) {
    Node *new_element = malloc(sizeof(Node));
    if (new_element == NULL) {
        return NULL;
    }
    new_element->data = data;
    new_element->next = Stack->top;
    return new_element;
}

Node *pop(Node *top, int *removed_data) {
    if (top == NULL) {
        return NULL;
    }
    *removed_data = top->data;
    Node *new_top = top->next;
    free(top);
    return new_top;
}
// Данную функцию если она необходима для реализации сортировок следует реализовать с использованием
// других функций работы со стеком, а не напрямую через структуру Node
//она не использовалась в коде так что я ее удалила
Node *stack_clear(Node *top) {
    int removed_data = 0;
    while (top != NULL) {
        top = pop(top, &removed_data);
    }
    return top;
}

void stack_print(Node *top) {
    Node *current = top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    putchar('\n');
}