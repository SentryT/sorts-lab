/* Участник 3 */
#include <stdlib.h>
#include "sort_group3.h"

/* шелла */
void sort_shell(int *a, int n, SortStats *st) {
    /* TODO */
}

/* быстрая */
static void quick_rec(int *a, int lo, int hi, SortStats *st) {
    /* TODO */
}

void sort_quick(int *a, int n, SortStats *st) {
    quick_rec(a, 0, n - 1, st);
}

/* слиянием */
static void merge_rec(int *a, int *tmp, int l, int r, SortStats *st) {
    /* TODO */
}

void sort_merge(int *a, int n, SortStats *st) {
    int *tmp = malloc(n * sizeof(int));
    if (tmp == NULL) return;
    merge_rec(a, tmp, 0, n - 1, st);
    free(tmp);
}
