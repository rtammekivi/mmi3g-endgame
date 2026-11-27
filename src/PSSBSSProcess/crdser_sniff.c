/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_sniff(struct crdser *s) __asm__("FUN_08211ff4");
int crdser_nop(void) __asm__("FUN_08212058");

int crdser_sniff(struct crdser *s)
{
    int ret = 0;
    int r;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    if (s == 0)
        return 3;
    r = obex_linkSniff(&s->link);
    switch (r) {
    case 0:
        uev.code = 12;
        s->cb(&uev, s->ctx);
        break;
    case 2:
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}

int crdser_nop(void)
{
    return 0;
}
