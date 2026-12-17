/* Участник 2 */
#include <stdio.h>
#include "report.h"

/* Печатает строку и добивает пробелами до ширины width (считает буквы, а не байты) */
static void print_padded(FILE *out, const char *s, int width) {
    int chars = 0;
    for (const char *p = s; *p; p++)
        if (((unsigned char)*p & 0xC0) != 0x80) chars++;
    fputs(s, out);
    for (int i = chars; i < width; i++) fputc(' ', out);
}

static void print_bar(FILE *out, double value, double max, int width) {
    if (max <= 0) return; /* рисовать нечего */
    int len = (int)(value / max * width); /* длина столбика пропорциональна времени */
    if (value > 0 && len == 0) len = 1; /* чтобы маленькое значение не пропало */
    for (int i = 0; i < len; i++) {
        fputs("█", out); /* если █ не видно - замените на "#" */
    }
}

void print_table(FILE *out, const SortStats *res, int count, int n, const char *type_name) {
    double max_time = 0;
    for (int i = 0; i < count; i++)
        if (!res[i].skipped && res[i].time_ms > max_time) max_time = res[i].time_ms;

    fprintf(out, "\nN=%d, данные: %s\n", n, type_name);
    print_padded(out, "алгоритм", 15);
    fprintf(out, "%12s %13s %12s  %-8s\n", "сравнений", "перестановок", "время", "проверка");

    for (int i = 0; i < count; i++) {
        print_padded(out, res[i].name, 15);
        if (res[i].skipped) {
            fprintf(out, "   пропущена (нужны числа >= 0)\n");
            continue;
        }
        fprintf(out, "%12lld %13lld %9.3f мс  ", res[i].comparisons, res[i].swaps, res[i].time_ms);
        print_padded(out, res[i].sorted_ok ? "OK" : "ОШИБКА!", 8);
        fputc(' ', out);
        print_bar(out, res[i].time_ms, max_time, 16);
        fputc('\n', out);
    }
}

int save_report(const char *filename, const SortStats *res, int count, int n, const char *type_name) {
    FILE *f = fopen(filename, "w"); /* открыть файл для записи */
    if (f == NULL) return -1; /* не открылся - ошибка */
    print_table(f, res, count, n, type_name); /* та же таблица, но в файл, а не на экран */
    fclose(f); /* закрыть файл */
    return 0; /* 0 = все хорошо */

}
