#include <stdlib.h>
#include "sort_group3.h"

/* Сортировка Шелла */
void sort_shell(int *a, int n, SortStats *st) {
    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            int key = a[i];
            int j = i;
            while (j >= gap) {
                st->comparisons++;
                if (a[j - gap] > key) {
                    a[j] = a[j - gap];
                    st->swaps++;
                    j = j - gap;
                } else {
                    break;
                }
            }
            a[j] = key;
            st->swaps++;  /* считаем финальную вставку */
        }
    }
}

/* Быстрая сортировка */
static void quick_rec(int *a, int lo, int hi, SortStats *st) {
    if (lo >= hi) return;
    
    int mid = lo + (hi - lo) / 2;
    if (mid != hi) {  /* не считаем swap, если элементы на одном месте */
        int tmp = a[mid]; a[mid] = a[hi]; a[hi] = tmp;
        st->swaps++;
    }
    
    int pivot = a[hi];
    int i = lo - 1;
    
    for (int j = lo; j < hi; j++) {
        st->comparisons++;
        if (a[j] < pivot) {
            i++;
            if (i != j) {  /* не считаем swap, если элементы на одном месте */
                int tmp = a[i]; a[i] = a[j]; a[j] = tmp;
                st->swaps++;
            }
        }
    }
    
    i++;
    if (i != hi) {  /* не считаем swap, если элементы на одном месте */
        int tmp = a[i]; a[i] = a[hi]; a[hi] = tmp;
        st->swaps++;
    }
    
    quick_rec(a, lo, i - 1, st);
    quick_rec(a, i + 1, hi, st);
}

void sort_quick(int *a, int n, SortStats *st) {
    quick_rec(a, 0, n - 1, st);
}

/* Сортировка слиянием */
static void merge_rec(int *a, int *tmp, int l, int r, SortStats *st) {
    if (l >= r) return;
    
    int m = (l + r) / 2;
    merge_rec(a, tmp, l, m, st);
    merge_rec(a, tmp, m + 1, r, st);
    
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        st->comparisons++;
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
        st->swaps++;
    }
    
    while (i <= m) { tmp[k++] = a[i++]; st->swaps++; }
    while (j <= r) { tmp[k++] = a[j++]; st->swaps++; }
    
    for (k = l; k <= r; k++) {
        a[k] = tmp[k];
        st->swaps++;  /* считаем обратное копирование */
    }
}

void sort_merge(int *a, int n, SortStats *st) {
    int *tmp = malloc(n * sizeof(int));
    if (tmp == NULL) return;
    merge_rec(a, tmp, 0, n - 1, st);
    free(tmp);
}