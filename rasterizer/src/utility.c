#include "utility.h"

#include <stdlib.h>
#include <string.h>

void ras_array_init(ras_array *arr) {
    arr->data = NULL;
    arr->count = 0;
}

void ras_array_create(ras_array *arr, size_t size, uint32_t count, void *data) {
    arr->data = malloc(size);
    arr->count = count;
    if (data != NULL) {
        memcpy(arr->data, data, size);
    }
}

void ras_array_destroy(ras_array *arr) {
    free(arr->data);
}
