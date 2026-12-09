#include "src_types.h"

extern int q_free(void *q) __asm__("FUN_00024d54");
extern int q_used(void *q) __asm__("FUN_00024d9c");

int StarRec_SRC_getFreeEntries(SRC *h)
{
    int rc = 0x18002;

    if (h != 0)
        rc = q_free(h->q.q12);
    return rc;
}

int StarRec_SRC_getUsedEntries(SRC *h)
{
    int rc = 0x18002;

    if (h != 0)
        rc = q_used(h->q.q12);
    return rc;
}
