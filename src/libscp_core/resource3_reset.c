#include "scp.h"

typedef struct Res3 {
    int a[6];
    void *buf;
    int flag;
    int state;
} Res3;

int sRes3_Reset(Res3 *r) __asm__("FUN_00033330");

int sRes3_Reset(Res3 *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 1;
    } else {
        if (r->buf != NULL) {
            internStarRec_PAL_free(r->buf);
            r->buf = NULL;
        }
        if (r->flag != 0) {
            r->flag = 0;
        }
        if (r->state == 1) {
            r->state = 0;
        }
    }
    return ret;
}
