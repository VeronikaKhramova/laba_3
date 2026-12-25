#include "stack.h"
#include <stdio.h>
#include <time.h>

static Node *read_test_stack(char *filename);

int main(void) {
    Node *for_insertion = read_test_stack("tests/100000.txt");
    Node *for_merge = read_test_stack("tests/100000.txt");
    if (for_insertion == NULL || for_merge == NULL) {
        stack_clear(for_insertion);
        stack_clear(for_merge);
        return 1;
    }
    clock_t start = clock();
    for_insertion = insertion_sort(for_insertion);
    clock_t end = clock();
    double insertion_ms = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    start = clock();
    for_merge = merge_sort(for_merge);
    end = clock();
    double merge_ms = 1000.0 * (end - start) / CLOCKS_PER_SEC;
    printf("Вставками: %.3f мс\n", insertion_ms);
    printf("Слиянием:  %.3f мс\n", merge_ms);
    stack_clear(for_insertion);
    stack_clear(for_merge);
    return 0;
}

static Node *read_test_stack(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть %s\n", filename);
        return NULL;
    }
    Node *top = NULL;
    int number;
    int status;
    while ((status = fscanf(file, "%d", &number)) == 1) {
        Node *new_top = push(top, number);
        if (new_top == NULL) {
            fclose(file);
            stack_clear(top);
            return NULL;
        }
        top = new_top;
    }
    int read_failed = (status != EOF || ferror(file));
    fclose(file);
    if (read_failed) {
        fprintf(stderr, "Ошибка при чтении чисел из %s\n", filename);
        stack_clear(top);
        return NULL;
    }
    return top;
}