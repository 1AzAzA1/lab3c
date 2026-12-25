#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "sort.h"

int main(void) {
    srand((unsigned int)time(NULL));
    int sizes[] = {1000, 3000, 6000, 10000, 15000, 20000, 25000};
    int count = 7;

    printf("Размер\t\tПрямой выбор\tХоар\n");

    for (int s = 0; s < count; s++) {
        int n = sizes[s];
        char filename[64];
        sprintf(filename, "test_%d.txt", n);
        FILE *f = fopen(filename, "w");
        if (f == NULL) return 1;
        for (int i = 0; i < n; i++) {
            fprintf(f, "%d ", rand() % 100000);
        }
        fclose(f);

        //Замер прямого выьора
        Queue q1 = {0};
        f = fopen(filename, "r");
        int val;
        for (int i = 0; i < n; i++) {
            if (fscanf(f, "%d", &val) == 1) push_queue(&q1, val);
        }
        fclose(f);

        clock_t t1 = clock();
        selection_sort_queue(&q1, n);
        clock_t t2 = clock();
        double time_sel = (double)(t2 - t1) / CLOCKS_PER_SEC;
        for (int i = 0; i < n; i++) pop_queue(&q1);

        //Замеряем Хоара
        Queue q2 = {0};
        f = fopen(filename, "r");
        for (int i = 0; i < n; i++) {
            if (fscanf(f, "%d", &val) == 1) push_queue(&q2, val);
        }
        fclose(f);

        clock_t t3 = clock();
        quick_sort_queue(&q2, n);
        clock_t t4 = clock();
        double time_quick = (double)(t4 - t3) / CLOCKS_PER_SEC;
        for (int i = 0; i < n; i++) pop_queue(&q2);

        printf("%-10d\t%f\t%f\n", n, time_sel, time_quick);
    }

    return 0;
}
