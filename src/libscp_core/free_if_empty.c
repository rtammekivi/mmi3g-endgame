#include "scp.h"

void sFree_IfEmpty(void *unused, void **p) __asm__("FUN_000376b8");

void sFree_IfEmpty(void *unused, void **p)
{
    if (p != NULL) {
        if (*p == NULL) {
            internStarRec_PAL_free(p);
        }
    }
}
