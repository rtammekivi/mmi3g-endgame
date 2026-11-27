/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

struct opp_msg {
    unsigned type;
    char *addr;
};

unsigned opp_findConn(const char *addr) __asm__("FUN_081de96c");
int opp_connect(int handle) __asm__("FUN_0820ff6c");
int opp_accept(int handle) __asm__("FUN_0820ffac");
int opp_push(int handle) __asm__("FUN_082100f8");
int opp_abort(int handle) __asm__("FUN_082100b4");

int opp_write(struct bt_ioh *h, void *arg) __asm__("FUN_081de9cc");

int opp_write(struct bt_ioh *h, void *arg)
{
    int ret = 1;
    unsigned idx;
    unsigned c;
    struct opp_msg *m;

    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    if (opp_active == 0)
        return 0;
    m = arg;
    idx = (unsigned)h->handler;
    switch (m->type) {
    case 0:
        c = opp_findConn(m->addr);
        if (c == 1)
            ret = -1;
        else {
            opp_slot[idx].f12 = c;
            opp_conns[c].f28 = idx;
            if (opp_connect(opp_conns[c].handle) != 0)
                ret = -1;
        }
        break;
    case 1:
        c = opp_findConn(m->addr);
        if (c != 1 && opp_accept(opp_conns[c].handle) != 0)
            ret = -1;
        break;
    case 2:
        if (opp_push(opp_conns[opp_slot[idx].f12].handle) != 0)
            ret = -1;
        break;
    case 3:
        if (opp_abort(opp_conns[opp_slot[idx].f12].handle) != 0)
            ret = -1;
        break;
    default:
        ret = -1;
    }
    return ret;
}
