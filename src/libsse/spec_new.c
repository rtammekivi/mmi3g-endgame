#include "sse.h"

typedef struct {
    int n;
    void *buf;
    int f8;
} Spec;

int spec_new(int n, Spec **pp)
{
    int ret = 0;

    if (pp == 0)
        ret = 2;
    else {
        *pp = 0;
        if (n > 0x200)
            ret = 3;
        else {
            *pp = internStarRec_PAL_calloc(1, sizeof(Spec));
            if (*pp == 0)
                ret = 1;
        }
        if (ret == 0) {
            (*pp)->n = n;
            (*pp)->buf = internStarRec_PAL_calloc((n + 2) / 2, 8);
            if ((*pp)->buf == 0)
                ret = 1;
        }
    }
    return ret;
}
