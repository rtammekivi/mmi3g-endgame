#include "scp.h"

int sNode_Close(void *n) __asm__("FUN_0000c7a4");
int sNode_Free(void **n) __asm__("FUN_0000c834");

int sNode_Free(void **n)
{
    int ret = 2;

    if (n != NULL && *n != NULL) {
        ret = sNode_Close(*n);
        if (ret == 0) {
            internStarRec_PAL_free(*n);
            *n = NULL;
        }
    }
    return ret;
}
