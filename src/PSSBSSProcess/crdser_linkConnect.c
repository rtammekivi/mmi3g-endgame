/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_linkConnect(struct crdser *s) __asm__("FUN_08211fbc");

int crdser_linkConnect(struct crdser *s)
{
    int ret = 0;

    if (s == 0)
        return 3;
    switch (obex_linkConnect(&s->link)) {
    case 2:
    case 19:
        break;
    case 12:
        ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
