#include "scp.h"

typedef struct PtrArray {
    void **items;
    int a4;
    unsigned int count;
} PtrArray;

int sArray_Set(void *owner, unsigned int index, void *value, PtrArray *arr) __asm__("FUN_000122d4");

int sArray_Set(void *owner, unsigned int index, void *value, PtrArray *arr)
{
    int ret;

    if (owner == NULL || value == NULL || arr == NULL) {
        ret = 2;
    } else if (index >= arr->count) {
        ret = 2;
    } else if (arr->items == NULL) {
        ret = 4;
    } else {
        arr->items[index] = value;
        ret = 0;
    }
    return ret;
}
