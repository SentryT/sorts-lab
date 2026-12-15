/* Участник 1 */
#include "sort_basic.h"

/* Пузырек */
void sort_bubble(int *a, int n, SortStats *st) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            st->comparisons++;
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                st->swaps++;
            }
        }
    }
}

/* Сортировка выбором */
void sort_selection(int *a, int n, SortStats *st) {
    /* TODO */
}

/* Сортировка вставками */
void sort_insertion(int *a, int n, SortStats *st) {
    /* TODO */
}
