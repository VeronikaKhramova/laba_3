#ifndef STACK_H
#define STACK_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;
Node *push(Node *top, int data);
Node *pop(Node *top, int *removed_data);
int stack_set(Node *top, int position, int data);
Node *stack_clear(Node *top);
void stack_print(Node *top);
Node *insertion_sort(Node *top);
Node *merge_sort(Node *top);

#endif
