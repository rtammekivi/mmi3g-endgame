#include "sse.h"
void pool_free(SseMem *m, void *p)
{
    if (m != 0 && m->base == 0) {
        if (p != 0)
            internStarRec_PAL_free(p);
    }
}
