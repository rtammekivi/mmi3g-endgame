/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppsrv.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *obex_srvConn(struct oppsrv *p) __asm__("FUN_0822341c");
int oppsrv_obexDisconnect(char *l, char *o, int a) __asm__("FUN_081e5c78");
int obex_srvUnlisten(struct oppsrv *p) __asm__("FUN_08225950");
int oppsrv_destroy(struct oppsrv **pp) __asm__("FUN_08210068");

int oppsrv_disconnect(struct oppsrv *p)
{
    int ret = 0;
    char *o;

    if (p == 0)
        return 3;
    switch (p->state) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        o = obex_srvConn(p);
        if (oppsrv_obexDisconnect(o + 0x158, o, 1) != 2)
            ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}

int oppsrv_destroy(struct oppsrv **pp)
{
    if (pp == 0)
        return 3;
    oppsrv_disconnect(*pp);
    if ((*pp)->active != 0)
        obex_srvUnlisten(*pp);
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return 0;
}
