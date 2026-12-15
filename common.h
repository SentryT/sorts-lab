#ifndef COMMON_H
#define COMMON_H

/* Результат работы одной сортировки */
typedef struct {
    const char *name;        /* название */
    long long comparisons;   /* число сравнений */
    long long swaps;         /* число перестановок */
    double time_ms;          /* время, мс */
    int skipped;             /* 1 - сортировка пропущена */
    int sorted_ok;           /* 1 - массив отсортирован правильно */
} SortStats;

/* Тип данных в массиве */
typedef enum {
    DATA_RANDOM = 1,   /* случайный порядок */
    DATA_DESC   = 2,   /* по убыванию */
    DATA_ALMOST = 3    /* почти по возрастанию */
} DataType;

/* Массив, его размер и тип */
typedef struct {
    int *data;
    int n;
    DataType type;
} Dataset;

/* Правило подсчета во всех сортировках:
 *   st->comparisons++ - перед каждым сравнением двух элементов массива
 *   st->swaps++       - при каждом обмене или перемещении элемента */
#endif
