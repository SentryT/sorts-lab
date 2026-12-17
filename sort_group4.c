/* Участник 4 */
#include <stdlib.h>
#include "sort_group4.h"

/* просеивание вниз (для пирамидальной) */
static void sift_down(int *a, int size, int i, SortStats *st) {
    /* TODO */
    while (1) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < size) {
            st->comparisons++;
            if (a[l] > a[largest]) largest = l;
        }
        if (r < size) {
            st->comparisons++;
            if (a[r] > a[largest]) largest = r;
        }
        if (largest == i) break;
        int tmp = a[i]; a[i] = a[largest]; a[largest] = tmp;
        st->swaps++;
        i = largest;
    }
}

/* пирамидальная */
void sort_heap(int *a, int n, SortStats *st) {
    /* TODO */
    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_down(a, n, i, st);
    }
    for (int i = n - 1; i > 0; i--) {
        int tmp = a[0]; a[0] = a[i]; a[i] = tmp;
        st->swaps++;
        sift_down(a, i, 0, st);
    }
}

/* подсчетом */
void sort_counting(int *a, int n, SortStats *st) {
    /* TODO */
    int max = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > max) max = a[i];
    }
    int *count = calloc(max + 1, sizeof(int));
    if (count == NULL) return;
    for (int i = 0; i < n; i++) {
        count[a[i]]++;
    }
    int idx = 0;
    for (int v = 0; v <= max; v++) {
        while (count[v] > 0) {
            a[idx++] = v;
            count[v]--;
            st->swaps++;
        }
    }
    free(count);
}

/* поразрядная */
void sort_radix(int *a, int n, SortStats *st) {
    /* TODO */
    int max = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > max) max = a[i];
    }
    int *out = malloc(n * sizeof(int));
    if (out == NULL) return;
    for (long long place = 1; max / place > 0; place *= 10) {
        int count[10] = {0};
        for (int i = 0; i < n; i++) {
            count[(a[i] / place) % 10]++;
        }
        for (int d = 1; d < 10; d++) {
            count[d] += count[d - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            int d = (a[i] / place) % 10;
            out[count[d] - 1] = a[i];
            count[d]--;
        }
        for (int i = 0; i < n; i++) {
            a[i] = out[i];
            st->swaps++;
        }
    }
    free(out);
}