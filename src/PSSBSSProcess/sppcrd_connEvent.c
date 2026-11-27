/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

#define EMPTY ((const char *)0x083866b4)

void sppcrdctrl_event(struct sppcrd_conn *conn, int *ev) __asm__("FUN_081e0538");
int sppcrd_connNotify(struct sppcrd_conn *c, int *ev) __asm__("FUN_081e0514");

int sppcrd_connEvent(int *ev, int idx) __asm__("FUN_081e05bc");

int sppcrd_connEvent(int *ev, int idx)
{
    int ret = 1;
    struct sppcrd_conn *c;

    switch (ev[0]) {
    case 1:
        sppcrd_conns[idx].state = 1;
        StarRec_PAL_strncpy((char *)sppcrd_conns[idx].pad, (const char *)ev[1], 18);
        sppcrdctrl_event(&sppcrd_conns[idx], ev);
        return ret;
    case 2:
        c = &sppcrd_conns[idx];
        sppcrdctrl_event(c, ev);
        ret = sppcrd_connNotify(c, ev);
        break;
    case 3:
        c = &sppcrd_conns[idx];
        if (c->f28 != 1) {
            ret = sppcrd_connNotify(c, ev);
            sppcrd_slot[c->f28].f12 = 2;
        }
        c->f28 = 1;
        StarRec_PAL_strcpy((char *)sppcrd_conns[idx].pad, EMPTY);
        c->state = 0;
        break;
    case 5:
        c = &sppcrd_conns[idx];
        sppcrdctrl_event(c, ev);
        if (c->f28 != 1) {
            ret = sppcrd_connNotify(c, ev);
            sppcrd_slot[c->f28].f12 = 2;
        }
        c->f28 = 1;
        StarRec_PAL_strcpy((char *)sppcrd_conns[idx].pad, EMPTY);
        c->state = 0;
        break;
    case 6:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 7:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 8:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 9:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 10:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 11:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 12:
        ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 14:
        if (sppcrd_conns[idx].f28 != 1)
            ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    case 13:
        if (sppcrd_conns[idx].f28 != 1)
            ret = sppcrd_connNotify(&sppcrd_conns[idx], ev);
        break;
    }
    return ret;
}
