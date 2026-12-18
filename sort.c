#include "stack.h"
#include <stddef.h>

static Node *insert_sorted(Node *sorted, Node *new_node){
    if (sorted == NULL || new_node->data < sorted->data) {
        new_node->next = sorted;
        return new_node;
    }
    Node *current = sorted;
    while (current->next != NULL && current->next->data < new_node->data) {
        current = current->next;
    }
    new_node->next = current->next;
    current->next = new_node;
    return sorted;
}

Node *insertion_sort(Node *top){
    Node *sorted = NULL;
    Node *current = top;
    while (current != NULL) {
        Node *next = current->next;
        sorted = insert_sorted(sorted, current);
        current = next;
    }
    return sorted;
}

static Node *merge_sorted(Node *left, Node *right){
    if (left == NULL){ 
        return right;
    }
    if (right == NULL){
        return left;
    }
    Node *result = NULL;
    Node *tail = NULL;
    while (left != NULL && right != NULL){
        Node *chosen;
        if (left->data <= right->data){
            chosen = left;
            left = left->next;
        } else {
            chosen = right;
            right = right->next;
        }
        if (result == NULL){
            result = chosen;
            tail = chosen;
        } else {
            tail->next = chosen;
            tail = chosen;
        }
    }
    if (left != NULL){
        tail->next = left;
    } else {
        tail->next = right;
    }
    return result;
}

Node *merge_sort(Node *top){
    if (top == NULL || top->next == NULL){
        return top;
    }
    Node *current = top;
    int k = 0;
    while (current!= NULL){
        current = current->next;
        k++;
    }
    int mid = 0;
    Node *left = top;
    Node *current_left = top;
    while (mid < k / 2-1){
        current_left = current_left->next;
        mid++;
    }
    Node *right = current_left->next;
    current_left->next = NULL;
    left = merge_sort(left);
right = merge_sort(right);
return merge_sorted(left, right);
}
