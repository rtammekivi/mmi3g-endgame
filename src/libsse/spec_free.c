#include "sse.h"

typedef struct {
    int n;
    void *buf;
    int f8;
} Spec;

int spec_free(Spec **pp)
{
    if (pp && *pp && !(*pp)->f8) {
        if ((*pp)->buf != 0)
            internStarRec_PAL_free((*pp)->buf);
        internStarRec_PAL_free(*pp);
        *pp = 0;
        return 0;
    }
    return 0;
}
