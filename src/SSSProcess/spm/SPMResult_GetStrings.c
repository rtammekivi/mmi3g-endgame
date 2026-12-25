/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

void *internStarRec_PAL_calloc(unsigned count, unsigned size);
void *internStarRec_PAL_realloc(void *p, unsigned size);
int SPMResult_GetStrings(struct SPMResult *result, struct SPMResultItem *first, unsigned column, const char ***strings,
    unsigned *count) __asm__("FUN_08082768");

static inline int SPMResult_Grow(struct SPMResult *result, unsigned count)
{
    unsigned size;
    void *p;
    int ret = 1;

    if (result == 0) {
        ret = 0;
    } else if (result->buffer == 0) {
        if (count <= 2)
            size = 3;
        else
            size = count;
        result->buffer = internStarRec_PAL_calloc(size, 4);
        if (result->buffer == 0)
            ret = 0;
        else
            result->bufferSize = size;
    } else {
        result->bufferSize *= 2;
        if (result->bufferSize < count)
            result->bufferSize = count;
        p = internStarRec_PAL_realloc(result->buffer, result->bufferSize * 4);
        if (p == 0) {
            internStarRec_PAL_free(result->buffer);
            result->buffer = 0;
            result->bufferSize = 0;
            ret = 0;
        } else {
            result->buffer = p;
        }
    }
    return ret;
}

int SPMResult_GetStrings(struct SPMResult *result, struct SPMResultItem *first, unsigned column, const char ***strings,
    unsigned *count)
{
    struct SPMResultItem *item;
    unsigned n = 0;
    unsigned i;
    int ret = 1;

    if (first == 0 || strings == 0 || result == 0 || count == 0) {
        ret = 0;
    } else {
        *strings = 0;
        *count = 0;
        for (item = first; item != 0; item = item->f16)
            n++;
        if (n > result->bufferSize) {
            if (SPMResult_Grow(result, n) == 0)
                ret = 0;
        }
        item = first;
        if (ret == 1) {
            for (i = 0; i < n; i++) {
                result->buffer[i] = item->strings[column];
                item = item->f16;
            }
            *count = n;
            *strings = (const char **)result->buffer;
        }
    }
    return ret;
}
