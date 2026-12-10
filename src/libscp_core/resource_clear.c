#include "scp.h"

typedef struct ClrRes {
    int a[6];
    void *buf;
    int len;
    int state;
} ClrRes;

int sClrRes_Clear(ClrRes *r) __asm__("FUN_00032a6c");

int sClrRes_Clear(ClrRes *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 1;
    } else {
        if (r->buf != NULL) {
            internStarRec_PAL_free(r->buf);
            r->buf = NULL;
        }
        r->len = 0;
        if (r->state == 1) {
            r->state = 0;
        }
    }
    return ret;
}
