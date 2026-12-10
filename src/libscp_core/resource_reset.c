#include "scp.h"

typedef struct Res {
    int a[6];
    void *buf;
    int state;
} Res;

int sRes_Reset(Res *r) __asm__("FUN_00032214");

int sRes_Reset(Res *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 1;
    } else {
        if (r->buf != NULL) {
            internStarRec_PAL_free(r->buf);
            r->buf = NULL;
        }
        if (r->state == 1) {
            r->state = 0;
        }
    }
    return ret;
}
