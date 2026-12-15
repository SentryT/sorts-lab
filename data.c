/* Участник 1 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "data.h"

int dataset_generate(Dataset *ds, int n, DataType type) {
    if (n <= 0) return -1;
    ds->data = malloc(n * sizeof(int));
    if (ds->data == NULL) return -1;
    ds->n = n;
    ds->type = type;

    if (type == DATA_RANDOM) {
        for (int i = 0; i < n; i++) {
            ds->data[i] = rand() % 10000;   /* случайное число от 0 до 9999 */
        }
    } else if (type == DATA_DESC) {
        for (int i = 0; i < n; i++) {
            ds->data[i] = n - i;            /* n, n-1, ..., 2, 1 - по убыванию */
        }
    } else {
        for (int i = 0; i < n; i++) {
            ds->data[i] = i;                /* сначала идеальный порядок 0, 1, 2... */
        }
        for (int k = 0; k < n / 20 + 1; k++) {   /* потом слегка перемешиваем */
            int i = rand() % n;             /* случайное место 1 */
            int j = rand() % n;             /* случайное место 2 */
            int tmp = ds->data[i];          /* меняем их местами через tmp */
            ds->data[i] = ds->data[j];
            ds->data[j] = tmp;
        }
    }

    return 0;
}

void dataset_free(Dataset *ds) {
    free(ds->data);
    ds->data = NULL;
    ds->n = 0;
}

int *copy_array(const int *src, int n) {
    int *dst = malloc(n * sizeof(int));
    if (dst == NULL) return NULL;
    memcpy(dst, src, n * sizeof(int));
    return dst;
}

int dataset_save(const Dataset *ds, const char *filename) {
    FILE *f = fopen(filename, "w");              /* открыть файл для записи ("w") */
    if (f == NULL) return -1;                    /* не открылся - сообщаем об ошибке */
    for (int i = 0; i < ds->n; i++) {
        fprintf(f, "%d\n", ds->data[i]);         /* по одному числу в строке */
    }
    fclose(f);                                   /* закрыть файл */
    return 0;                                    /* 0 = все хорошо */
}

/* Загрузка из файла с проверками.
 * Возвращает: 0 - успех, -1 - нет файла, -2 - файл пуст, -3 - битая строка, -4 - нет памяти */
int dataset_load(Dataset *ds, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл '%s'\n", filename);
        return -1;
    }

    int capacity = 64, count = 0;
    int *arr = malloc(capacity * sizeof(int));
    if (arr == NULL) { fclose(f); return -4; }

    char line[128];
    int line_no = 0;
    while (fgets(line, sizeof line, f) != NULL) {
        line_no++;

        char *p = line;                       /* пропускаем пустые строки */
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (*p == '\0') continue;

        char *end;                            /* strtol переводит текст в число */
        errno = 0;
        long v = strtol(p, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') end++;
        if (end == p || *end != '\0' || errno != 0 || v > INT_MAX || v < INT_MIN) {
            printf("Ошибка: строка %d содержит не число: %s", line_no, line);
            free(arr);
            fclose(f);
            return -3;
        }

        if (count == capacity) {               /* места не хватило - увеличиваем */
            capacity *= 2;
            int *bigger = realloc(arr, capacity * sizeof(int));
            if (bigger == NULL) { free(arr); fclose(f); return -4; }
            arr = bigger;
        }
        arr[count++] = (int)v;
    }
    fclose(f);

    if (count == 0) {
        printf("Ошибка: файл '%s' пуст\n", filename);
        free(arr);
        return -2;
    }
    ds->data = arr;
    ds->n = count;
    ds->type = DATA_RANDOM;
    return 0;
}
