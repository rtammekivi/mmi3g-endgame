#include "scp.h"

int sPtrArray_Free(void *owner, unsigned int *count, void ***array) __asm__("FUN_0000c560");

int sPtrArray_Free(void *owner, unsigned int *count, void ***array)
{
    int ret = 0;
    void **p;
    unsigned int i;

    if (owner == NULL) {
        ret = 2;
    } else if (count == NULL) {
        ret = 2;
    } else if (*count == 0) {
        ret = 2;
    } else if (array == NULL) {
        ret = 2;
    } else if (*array == NULL) {
        ret = 2;
    } else {
        p = *array;
        for (i = 0; i < *count; i++) {
            internStarRec_PAL_free(*p);
            *p = NULL;
            p++;
        }
        internStarRec_PAL_free(*array);
        *array = NULL;
    }
    return ret;
}
