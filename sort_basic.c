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
    for (int i = 0; i < n - 1; i++) {
        int min = i;                          /* пока считаем, что минимум стоит на месте i */
        for (int j = i + 1; j < n; j++) {     /* ищем настоящий минимум правее */
            st->comparisons++;                /* сравнили два элемента */
            if (a[j] < a[min]) {
                min = j;                      /* нашли меньше - запоминаем */
            }
        }
        if (min != i) {                       /* если минимум не на своем месте - меняем */
            int tmp = a[i];
            a[i] = a[min];
            a[min] = tmp;
            st->swaps++;                      /* одна перестановка */
        }
    }
}

/* Сортировка вставками */
void sort_insertion(int *a, int n, SortStats *st) {
    for (int i = 1; i < n; i++) {
        int key = a[i];                       /* берем элемент, который будем вставлять */
        int j = i - 1;                        /* смотрим на элементы левее */
        while (j >= 0) {
            st->comparisons++;                /* сравнили key с a[j] */
            if (a[j] > key) {
                a[j + 1] = a[j];              /* сдвигаем большой элемент вправо */
                st->swaps++;                  /* считаем сдвиг как перемещение */
                j--;
            } else {
                break;                        /* нашли место - хватит */
            }
        }
        a[j + 1] = key;                       /* вставляем key на найденное место */
    }
}
