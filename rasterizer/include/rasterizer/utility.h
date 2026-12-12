#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct  {
    uint32_t count;
    void* data;
} ras_array;

void ras_array_init(ras_array* arr);
// NULL data if needed empty
void ras_array_create(ras_array* arr, size_t size, uint32_t count, void* data);
void ras_array_destroy(ras_array* arr);

#define RAS_ARRAY_GET(idx, type, array, out_val) \
    do { \
            type* data_cast = (type*)array->data; \
            *out_val = data_cast[idx];\
} while (0);\