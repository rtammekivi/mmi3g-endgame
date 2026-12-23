#include <stddef.h>

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *internStarRec_PAL_realloc(void *ptr, unsigned int size);
void internStarRec_PAL_free(void *ptr);
void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);

typedef struct DynArray {
    unsigned int size;
    int *data;
} DynArray;

int StarRec_DynArray_Init(DynArray **pa, unsigned int size)
{
    int rc = 0;
    DynArray *a;

    if (pa == NULL) {
        rc = 1;
    } else {
        a = internStarRec_PAL_calloc(1, sizeof(DynArray));
        if (a == NULL) {
            rc = 2;
        } else {
            a->size = 0;
            a->data = NULL;
            if (size != 0) {
                a->data = internStarRec_PAL_calloc(size, sizeof(int));
                if (a->data == NULL) {
                    internStarRec_PAL_free(a);
                    rc = 2;
                    a = NULL;
                } else {
                    a->size = size;
                }
            }
            *pa = a;
        }
    }
    return rc;
}

int StarRec_DynArray_DeInit(DynArray **pa)
{
    int rc = 0;

    if (pa == NULL || *pa == NULL) {
        rc = 1;
    } else {
        if ((*pa)->data != NULL)
            internStarRec_PAL_free((*pa)->data);
        internStarRec_PAL_free(*pa);
        *pa = NULL;
    }
    return rc;
}

int StarRec_DynArray_Clear(DynArray *a)
{
    int rc = 0;

    if (a == NULL) {
        rc = 1;
    } else {
        internStarRec_PAL_free(a->data);
        a->data = NULL;
        a->size = 0;
    }
    return rc;
}

int StarRec_DynArray_Set(DynArray *a, unsigned int index, int value)
{
    int rc = 0;

    if (a == NULL || index >= a->size)
        rc = 1;
    else
        a->data[index] = value;
    return rc;
}

int StarRec_DynArray_Get(DynArray *a, unsigned int index, int *value)
{
    int rc = 0;

    if (a == NULL || value == NULL || index >= a->size)
        rc = 1;
    else
        *value = a->data[index];
    return rc;
}

int StarRec_DynArray_Inc(DynArray *a, unsigned int count)
{
    int rc = 0;
    unsigned int total;
    int *p;

    if (a == NULL) {
        rc = 1;
    } else if (count != 0) {
        if (a->data != NULL) {
            total = a->size + count;
            if (total != 0) {
                p = internStarRec_PAL_realloc(a->data, total * sizeof(int));
                if (p == NULL) {
                    rc = 2;
                } else {
                    a->data = p;
                    StarRec_PAL_memset(p + a->size, 0, count * sizeof(int));
                    a->size += count;
                }
            } else {
                rc = 3;
            }
        } else {
            a->data = internStarRec_PAL_calloc(count, sizeof(int));
            if (a->data == NULL)
                rc = 2;
            else
                a->size = count;
        }
    }
    return rc;
}

int StarRec_DynArray_GetSize(DynArray *a, unsigned int *size)
{
    int rc = 0;

    if (a == NULL || size == NULL)
        rc = 1;
    else
        *size = a->size;
    return rc;
}

short clamp_abs(int limit, int value) __asm__("FUN_000296fa");

short clamp_abs(int limit, int value)
{
    limit = __builtin_abs(limit);
    if (value > limit)
        value = limit;
    return value;
}
