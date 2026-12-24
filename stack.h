#ifndef STACK_H
#define STACK_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Node *push(Stack *stack, int data);
Node *pop(Stack *stack, int *removed_data);
Node *stack_clear(Stack *stack);
void stack_print(Stack *stack);
Node *insertion_sort(Stack *stack);
Node *merge_sort(Stack *stack);
int is_empty(Stack *stack);
int *peek(Stack *stack);

#endif
