#include "stack.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define size_of_buffer 100
static Node *read_numbers(char *original);
static int show_file(char *filename);

int main(int argc, char *argv[]) {
    if (argc != 1) {
        if (argc == 3 && strcmp(argv[1], "--file") == 0) {
            return show_file(argv[2]);
        }
        fprintf(stderr, "Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }
    int again = 1;
    while (again) {
        do {
            char original[size_of_buffer];
            Node *top = read_numbers(original);
            if (top == NULL) {
                puts("Не удалось выделить память для стека.");
                break;
            }
            FILE *file = fopen("result.txt", "w");
            if (file == NULL) {
                puts("Не удалось открыть result.txt для записи.");
                stack_clear(top);
                break;
            }
            fprintf(file, "%s", original);
            if (strchr(original, '\n') == NULL) {
                fputc('\n', file);
            }
            top = insertion_sort(top);
            for (Node *current = top; current != NULL; current = current->next) {
                if (current != top) {
                    fputc(' ', file);
                }
                fprintf(file, "%d", current->data);
            }
            fputc('\n', file);

            int write_failed = ferror(file);
            if (fclose(file) == EOF) {
                write_failed = 1;
            }
            if (write_failed) {
                puts("Не удалось полностью записать result.txt.");
                stack_clear(top);
                break;
            }
            puts("Отсортированный ряд:");
            stack_print(top);
            stack_clear(top);
        } while (0);
        puts("Хотите повторить программу? Введите 1 для повторного запуска или 0 для выхода.");
        char answer[size_of_buffer];
        if (fgets(answer, sizeof answer, stdin) == NULL) {
            break;
        }
        answer[strcspn(answer, "\n")] = '\0';
        if (strcmp(answer, "0") == 0) {
            again = 0;
        } else if (strcmp(answer, "1") != 0) {
            puts("Некорректный ввод. Принудительное завершение программы.");
            again = 0;
        }
    }
    return 0;
}

static int show_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть файл: %s\n", filename);
        return 1;
    }
    char buffer[size_of_buffer];
    while (fgets(buffer, sizeof buffer, file) != NULL) {
        fputs(buffer, stdout);
    }
    int read_failed = ferror(file);
    fclose(file);
    if (read_failed) {
        fprintf(stderr, "Ошибка при чтении файла: %s\n", filename);
        return 1;
    }
    return 0;
}

static Node *read_numbers(char *original) {
    while (1) {
        char buffer[size_of_buffer];
        puts("Введите целые числа через пробел:");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            puts("Ошибка при чтении ряда чисел, повторите ввод");
        } else {
            if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
                while (fgets(buffer, sizeof buffer, stdin) != NULL) {
                    if (strchr(buffer, '\n') != NULL) {
                        break;
                    }
                }
                puts("Строка слишком длинная. Введите ряд заново.");
                continue;
            }
            char check_buffer[sizeof buffer];
            strcpy(check_buffer, buffer);
            check_buffer[strcspn(check_buffer, "\n")] = '\0';
            char *token;
            token = strtok(check_buffer, " ");
            if (token == NULL) {
                puts("Введите хотя бы одно число.");
                continue;
            }
            while (token != NULL) {
                char *end;
                long value = strtol(token, &end, 10);

                if (isspace((unsigned char)token[0]) || end == token || *end != '\0' ||
                    value < INT_MIN || value > INT_MAX) {
                    puts("Некорректное число или число вне диапазона int. Повторите ввод.");
                    break;
                }
                token = strtok(NULL, " ");
            }
            if (token != NULL) {
                continue;
            }
            strcpy(check_buffer, buffer);
            check_buffer[strcspn(check_buffer, "\n")] = '\0';
            token = strtok(check_buffer, " ");
            Node *top = NULL;
            while (token != NULL) {
                int number = atoi(token);
                Node *new_top = push(top, number);
                if (new_top == NULL) {
                    puts("Ошибка при выделении памяти, очистка стека и выход");
                    stack_clear(top);
                    return NULL;
                }
                top = new_top;
                token = strtok(NULL, " ");
            }
            strcpy(original, buffer);
            return top;
        }
    }
}
