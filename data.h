#ifndef DATA_H
#define DATA_H
#include "common.h"

int dataset_generate(Dataset *ds, int n, DataType type);
void dataset_free(Dataset *ds);
int *copy_array(const int *src, int n);
int dataset_save(const Dataset *ds, const char *filename);
int dataset_load(Dataset *ds, const char *filename);

#endif
