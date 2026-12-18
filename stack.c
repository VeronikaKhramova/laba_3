
#include <stdlib.h>
#include <stdio.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *push(Node *top, int data){
    Node *new_element = malloc(sizeof(Node));
    if (new_element == NULL){
        return NULL;
    }
    new_element->data = data;
    new_element->next = top;
    return new_element;
}
Node *pop(Node *top, int *removed_data){
    if (top == NULL){
        return NULL;
    }
    *removed_data = top->data;
    Node *new_top = top->next;
    free(top);
    return new_top;
}

int stack_set(Node *top, int position, int data){
    if (position<1){
        return 0;
    }
    Node *current = top;
    for(int i=0; i<position-1; i++){
        if (current == NULL){
            return 0;
        }
        current=current->next;
    }
    if (current == NULL){
            return 0;
    }
    current->data=data;
    return 1;
}

Node *stack_clear(Node *top){
    int removed_data = 0;
    while (top != NULL){
        top = pop(top, &removed_data);
    }
    return top;
}

void stack_print(Node *top){
    Node *current = top;
    while (current != NULL){
        printf("%d ", current->data);
        current = current->next;
    }
    putchar('\n');
}