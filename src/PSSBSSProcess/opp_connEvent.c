/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

struct opp_ev {
    unsigned type;
    char *addr;
};

struct opp_ctrl_event {
    int type;
    char *addr;
    void *config;
    int pad[3];
};

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void oppctrl_notify(void *ev) __asm__("FUN_081de80c");
int opp_connNotify(struct opp_conn *c, void *ev) __asm__("FUN_081de82c");

int opp_connEvent(struct opp_ev *ev, unsigned idx) __asm__("FUN_081de858");

int opp_connEvent(struct opp_ev *ev, unsigned idx)
{
    struct opp_ctrl_event e;
    int ret = 1;
    struct opp_conn *c;

    switch (ev->type) {
    case 1:
        opp_conns[idx].state = 1;
        StarRec_PAL_strcpy(opp_conns[idx].addr, ev->addr);
        e.type = 34;
        e.addr = ev->addr;
        e.config = opp_config;
        oppctrl_notify(&e);
        break;
    case 2:
        e.type = 35;
        e.addr = ev->addr;
        e.config = opp_config;
        oppctrl_notify(&e);
        ret = opp_connNotify(&opp_conns[idx], ev);
        break;
    case 3:
        e.type = 36;
        e.addr = ev->addr;
        e.config = opp_config;
        oppctrl_notify(&e);
        c = &opp_conns[idx];
        if (c->f28 != 1) {
            ret = opp_connNotify(c, ev);
            opp_slot[c->f28].f12 = 1;
        }
        c->f28 = 1;
        StarRec_PAL_strcpy(opp_conns[idx].addr, "");
        c->state = 0;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        ret = opp_connNotify(&opp_conns[idx], ev);
        break;
    }
    return ret;
}
