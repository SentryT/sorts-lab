#ifndef REPORT_H
#define REPORT_H
#include <stdio.h>
#include "common.h"

void print_table(FILE *out, const SortStats *res, int count, int n, const char *type_name);
int save_report(const char *filename, const SortStats *res, int count, int n, const char *type_name);

#endif
