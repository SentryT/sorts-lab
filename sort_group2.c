/* Участник 2 */
#include "sort_group2.h"

/* шейкер */
void sort_shaker(int *a, int n, SortStats *st) {
    int left = 0, right = n - 1; /* границы неотсортированной части */
    int swapped = 1; /* были ли обмены в прошлом проходе */
    while (swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) { /* проход вправо */
            st->comparisons++;
            if (a[i] > a[i + 1]) {
                int tmp = a[i]; a[i] = a[i + 1]; a[i + 1] = tmp;
                st->swaps++;
                swapped = 1;
            }
        }
        right--; /* самый большой уже справа */
        for (int i = right; i > left; i--) { /* проход влево */
            st->comparisons++;
            if (a[i - 1] > a[i]) {
                int tmp = a[i - 1]; a[i - 1] = a[i]; a[i] = tmp;
                st->swaps++;
                swapped = 1;
            }
        }
        left++; /* самый маленький уже слева */
    }
}

/* гномья сортировка */
void sort_gnome(int *a, int n, SortStats *st) {
    int i = 0;
    while (i < n) {
        if (i == 0) {
            i++; /* в начале массива идем вправо */
        } else {
            st->comparisons++;
            if (a[i - 1] <= a[i]) {
                i++; /* пара в порядке - идем вправо */
            } else {
                int tmp = a[i - 1]; a[i - 1] = a[i]; a[i] = tmp;
                st->swaps++;
                i--; /* поменяли - шаг назад проверить предыдущую пару */
            }
        }
    }
}

/* сортировка расческой */
void sort_comb(int *a, int n, SortStats *st) {
    int gap = n; /* расстояние между сравниваемыми элементами */
    int swapped = 1;
    while (gap > 1 || swapped) {
        gap = gap * 10 / 13; /* уменьшаем расстояние */
        if (gap < 1) gap = 1;
        swapped = 0;
        for (int i = 0; i + gap < n; i++) {
            st->comparisons++;
            if (a[i] > a[i + gap]) {
                int tmp = a[i]; a[i] = a[i + gap]; a[i + gap] = tmp;
                st->swaps++;
                swapped = 1;
            }
        }
    }
}
