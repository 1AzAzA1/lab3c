#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "sort.h"

int main(int argc, char *argv[]) {
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        FILE *f = fopen(argv[2], "r");
        if (f == NULL) {
            printf("Ошибка открытия файла!\n");
            return 1;
        }
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), f) != NULL) {
            printf("%s", buffer);
        }
        fclose(f);
        return 0;
    } else if (argc > 1) {
        printf("Неверные аргументы. Используйте: %s --file <имя_файла>\n", argv[0]);
        return 1;
    }

    int repeat = 1;
    while (repeat) {
        Queue q = {0};
        int n = 0;

        printf("Введите числа через пробел: ");
        int num;
        char ch;
        while (scanf("%d%c", &num, &ch) == 2) {
            push_queue(&q, num);
            n++;
            if (ch == '\n') break;
        }

        FILE *f = fopen("output.txt", "w");
        if (f == NULL) {
            printf("Ошибка открытия файла\n");
            for (int i = 0; i < n; i++) pop_queue(&q);
            return 1;
        }

        fprintf(f, "Исходный ряд: ");
        for (int i = 0; i < n; i++) {
            int val = pop_queue(&q);
            fprintf(f, "%d ", val);
            push_queue(&q, val);
        }
        fprintf(f, "\n");

        selection_sort_queue(&q, n);

        fprintf(f, "Отсортированный ряд: ");
        for (int i = 0; i < n; i++) {
            int val = pop_queue(&q);
            fprintf(f, "%d ", val);
        }
        fprintf(f, "\n");

        fclose(f);

        printf("Повторить работу? (1 - да, 0 - нет): ");
        if (scanf("%d", &repeat) != 1) {
            repeat = 0;
        }
        while (getchar() != '\n');
    }

    return 0;
}
