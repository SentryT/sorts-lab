/* Участник 1: меню и запуск всех сортировок */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "data.h"
#include "report.h"
#include "sort_basic.h"
#include "sort_group2.h"
#include "sort_group3.h"
#include "sort_group4.h"

#define DATA_FILE   "data.txt"
#define REPORT_FILE "report.txt"
#define MAX_SORTS   12

/* Название сортировки, ее функция, нужны ли числа >= 0 */
typedef struct {
    const char *name;
    void (*func)(int *, int, SortStats *);
    int nonneg_only;
} SortEntry;

static const SortEntry SORTS[MAX_SORTS] = {
    {"пузырек",       sort_bubble,    0},
    {"выбор",         sort_selection, 0},
    {"вставками",     sort_insertion, 0},
    {"шейкер",        sort_shaker,    0},
    {"гномья",        sort_gnome,     0},
    {"расческой",     sort_comb,      0},
    {"Шелла",         sort_shell,     0},
    {"быстрая",       sort_quick,     0},
    {"слиянием",      sort_merge,     0},
    {"пирамидальная", sort_heap,      0},
    {"подсчетом",     sort_counting,  1},
    {"поразрядная",   sort_radix,     1},
};

static Dataset ds = {NULL, 0, DATA_RANDOM};   /* текущие данные */
static SortStats results[MAX_SORTS];          /* результаты последнего запуска */
static int have_results = 0;

static const char *type_name(DataType t) {
    if (t == DATA_RANDOM) return "случайные";
    if (t == DATA_DESC)   return "по убыванию";
    return "почти по возрастанию";
}

/* Безопасный ввод целого числа: пока не введут число от min до max - спрашиваем снова.
 * Так "буквы вместо чисел" не ломают программу. */
static int read_int(const char *prompt, int min, int max) {
    char line[64];
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL) return min;   /* конец ввода */
        char *end;
        long v = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\n' || *end == '\r') end++;
        if (end == line || *end != '\0' || v < min || v > max) {
            printf("  Нужно целое число от %d до %d. Попробуйте еще раз.\n", min, max);
            continue;
        }
        return (int)v;
    }
}

static int is_sorted(const int *a, int n) {
    for (int i = 0; i + 1 < n; i++)
        if (a[i] > a[i + 1]) return 0;
    return 1;
}

static int has_negative(const int *a, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] < 0) return 1;
    return 0;
}

static void show_menu(void) {
    printf("\n╔══════════════════════════════════════╗\n");
    printf("║      СРАВНЕНИЕ АЛГОРИТМОВ СОРТИРОВКИ ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║ 1. Сгенерировать данные              ║\n");
    printf("║ 2. Загрузить данные из %-14s║\n", DATA_FILE);
    printf("║ 3. Сохранить данные в %-15s║\n", DATA_FILE);
    printf("║ 4. Запустить все сортировки          ║\n");
    printf("║ 5. Показать таблицу результатов      ║\n");
    printf("║ 6. Сохранить отчет в %-16s║\n", REPORT_FILE);
    printf("║ 0. Выход                             ║\n");
    printf("╚══════════════════════════════════════╝\n");
    if (ds.data != NULL) printf("Сейчас в памяти: %d чисел (%s)\n", ds.n, type_name(ds.type));
    else printf("Сейчас данных нет - выберите пункт 1 или 2.\n");
}

static void action_generate(void) {
    int n = read_int("Сколько чисел (1..20000, лучше 1000-5000): ", 1, 20000);
    printf("Тип: 1 - случайные, 2 - по убыванию, 3 - почти по возрастанию\n");
    int t = read_int("Выберите тип (1-3): ", 1, 3);
    if (ds.data != NULL) dataset_free(&ds);
    if (dataset_generate(&ds, n, (DataType)t) != 0) {
        printf("Не удалось создать массив.\n");
        return;
    }
    have_results = 0;
    printf("Создано %d чисел.\n", ds.n);
}

static void action_load(void) {
    Dataset tmp = {NULL, 0, DATA_RANDOM};
    if (dataset_load(&tmp, DATA_FILE) == 0) {
        if (ds.data != NULL) dataset_free(&ds);
        ds = tmp;
        have_results = 0;
        printf("Загружено %d чисел из %s.\n", ds.n, DATA_FILE);
    }   /* при ошибке сообщение уже напечатала dataset_load */
}

static void action_save(void) {
    if (ds.data == NULL) { printf("Сначала создайте или загрузите данные.\n"); return; }
    if (dataset_save(&ds, DATA_FILE) == 0) printf("Данные сохранены в %s.\n", DATA_FILE);
    else printf("Не удалось сохранить данные (dataset_save еще не написана?).\n");
}

static void action_run(void) {
    if (ds.data == NULL) { printf("Сначала создайте или загрузите данные.\n"); return; }
    int neg = has_negative(ds.data, ds.n);

    for (int i = 0; i < MAX_SORTS; i++) {
        memset(&results[i], 0, sizeof results[i]);       /* обнуляем счетчики */
        results[i].name = SORTS[i].name;

        if (SORTS[i].nonneg_only && neg) {               /* отрицательные - пропускаем */
            results[i].skipped = 1;
            continue;
        }
        int *copy = copy_array(ds.data, ds.n);           /* у каждой сортировки своя копия */
        if (copy == NULL) { printf("Не хватило памяти.\n"); return; }

        clock_t start = clock();
        SORTS[i].func(copy, ds.n, &results[i]);
        results[i].time_ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        results[i].sorted_ok = is_sorted(copy, ds.n);    /* проверяем результат */
        free(copy);
        printf("  готово: %s\n", SORTS[i].name);
    }
    have_results = 1;
    print_table(stdout, results, MAX_SORTS, ds.n, type_name(ds.type));
}

static void action_show(void) {
    if (!have_results) { printf("Сначала запустите сортировки (пункт 4).\n"); return; }
    print_table(stdout, results, MAX_SORTS, ds.n, type_name(ds.type));
}

static void action_report(void) {
    if (!have_results) { printf("Сначала запустите сортировки (пункт 4).\n"); return; }
    if (save_report(REPORT_FILE, results, MAX_SORTS, ds.n, type_name(ds.type)) == 0)
        printf("Отчет сохранен в %s.\n", REPORT_FILE);
    else printf("Не удалось сохранить отчет (save_report еще не написана?).\n");
}

int main(void) {
    srand((unsigned)time(NULL));   /* чтобы случайные числа каждый раз были разные */
    int choice;
    do {
        show_menu();
        choice = read_int("Ваш выбор: ", 0, 6);
        switch (choice) {
            case 1: action_generate(); break;
            case 2: action_load();     break;
            case 3: action_save();     break;
            case 4: action_run();      break;
            case 5: action_show();     break;
            case 6: action_report();   break;
            case 0: printf("До свидания!\n"); break;
        }
    } while (choice != 0);

    if (ds.data != NULL) dataset_free(&ds);
    return 0;
}
