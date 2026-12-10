#include "scp.h"

typedef struct Holder {
    void *first;
} Holder;

int sHolder_Free(Holder **h) __asm__("FUN_000230f0");

int sHolder_Free(Holder **h)
{
    int ret = 0;

    if (h == NULL) {
        ret = 3;
    } else if (*h == NULL) {
        ret = 3;
    } else {
        if ((*h)->first != NULL) {
            internStarRec_PAL_free((*h)->first);
        }
        internStarRec_PAL_free(*h);
        *h = NULL;
    }
    return ret;
}
