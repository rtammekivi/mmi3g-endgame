#include "scp.h"

int sPtr_Free(void **p) __asm__("FUN_00022dd0");

int sPtr_Free(void **p)
{
    int ret = 7;

    if (p != NULL) {
        if (*p != NULL) {
            internStarRec_PAL_free(*p);
        }
        *p = NULL;
        ret = 0;
    }
    return ret;
}
