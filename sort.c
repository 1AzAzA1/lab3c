#include <stddef.h>
#include "sort.h"

void selection_sort_queue(Queue *q, int n) {
    if (q == NULL || n <= 1) return;

    Queue temp = {0};
    Queue sorted = {0};

    for (int i = 0; i < n; i++) {
        int remaining = n - i;
        int min_val = pop_queue(q);

        for (int j = 1; j < remaining; j++) {
            int val = pop_queue(q);
            if (val < min_val) {
                push_queue(&temp, min_val);
                min_val = val;
            } else {
                push_queue(&temp, val);
            }
        }

        push_queue(&sorted, min_val);

        for (int j = 0; j < remaining - 1; j++) {
            push_queue(q, pop_queue(&temp));
        }
    }

    for (int i = 0; i < n; i++) {
        push_queue(q, pop_queue(&sorted));
    }
}

void quick_sort_queue(Queue *q, int n) {
    if (q == NULL || n <= 1) return;

    int pivot = pop_queue(q);
    Queue less = {0};
    Queue greater = {0};
    int count_less = 0;
    int count_greater = 0;

    for (int i = 0; i < n - 1; i++) {
        int val = pop_queue(q);
        if (val < pivot) {
            push_queue(&less, val);
            count_less++;
        } else {
            push_queue(&greater, val);
            count_greater++;
        }
    }

    quick_sort_queue(&less, count_less);
    quick_sort_queue(&greater, count_greater);

    for (int i = 0; i < count_less; i++) {
        push_queue(q, pop_queue(&less));
    }
    push_queue(q, pivot);
    for (int i = 0; i < count_greater; i++) {
        push_queue(q, pop_queue(&greater));
    }
}
