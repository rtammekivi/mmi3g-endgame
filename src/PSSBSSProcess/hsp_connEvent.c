/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

#define EMPTY ((const char *)0x083864c4)

void hspctrl_event(struct hsp_conn *conn, int *ev) __asm__("FUN_081de124");
int hsp_connNotify(struct hsp_conn *c, int *ev) __asm__("FUN_081de100");

int hsp_connEvent(int *ev, int idx) __asm__("FUN_081de1a8");

int hsp_connEvent(int *ev, int idx)
{
    int ret = 1;
    struct hsp_conn *c;

    switch (ev[0]) {
    case 1:
        hsp_conns[idx].state = 1;
        StarRec_PAL_strncpy((char *)hsp_conns[idx].pad, (const char *)ev[1], 18);
        hspctrl_event(&hsp_conns[idx], ev);
        return ret;
    case 2:
        c = &hsp_conns[idx];
        hspctrl_event(c, ev);
        ret = hsp_connNotify(c, ev);
        break;
    case 3:
        c = &hsp_conns[idx];
        if (c->f28 != 1) {
            ret = hsp_connNotify(c, ev);
            hsp_slot[c->f28].f12 = 2;
        }
        c->f28 = 1;
        StarRec_PAL_strcpy((char *)hsp_conns[idx].pad, EMPTY);
        c->state = 0;
        break;
    case 5:
        c = &hsp_conns[idx];
        hspctrl_event(c, ev);
        if (c->f28 != 1) {
            ret = hsp_connNotify(c, ev);
            hsp_slot[c->f28].f12 = 2;
        }
        c->f28 = 1;
        StarRec_PAL_strcpy((char *)hsp_conns[idx].pad, EMPTY);
        c->state = 0;
        break;
    case 6:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 7:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 8:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 9:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 10:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 11:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    case 12:
        ret = hsp_connNotify(&hsp_conns[idx], ev);
        break;
    }
    return ret;
}
