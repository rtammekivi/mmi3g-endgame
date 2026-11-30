/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bths_conn {
    int used;
    struct btser *ser;
    char addr[20];
    int slot;
};

struct bths_msg {
    int type;
    int len;
    void *data;
};

struct bths_sniff {
    int f0;
    int mode;
    unsigned int intv;
};

extern struct bths_conn bths_conns[4] __asm__("d_083b8bb4");

int btser_setSniff(int mode, unsigned int intv) __asm__("FUN_0820c05c");
int btser_setMode(struct btser *s, int mode) __asm__("FUN_0820c0cc");
int btser_send(struct btser *s, void *buf, unsigned short len) __asm__("FUN_0820bf70");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int btser_ctlOn(struct btser *s) __asm__("FUN_0820beec");
int btser_connect(struct btser *s, const char *addr) __asm__("FUN_0820c530");
int btser_disconnect(struct btser *s) __asm__("FUN_0820bf48");
int btser_flowOn(struct btser *s) __asm__("FUN_0820bf98");
int btser_linkConnect(struct btser *s) __asm__("FUN_0820bfc0");
int btser_sniff(struct btser *s) __asm__("FUN_0820bff8");

int bths_write(struct bt_ioh *h, void *arg) __asm__("FUN_081dd320");

int bths_write(struct bt_ioh *h, void *arg)
{
    int found = 2;
    int ret = 1;
    int slot;
    unsigned int i, j;
    struct bths_msg *m;
    struct bths_sniff *s;

    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    if (bths_active == 0)
        return 0;
    slot = (int)h->handler;
    m = arg;
    switch (m->type) {
    case 6:
        if (btser_setSniff(((struct bths_sniff *)m->data)->mode, ((struct bths_sniff *)m->data)->intv) != 0)
            ret = -1;
        break;
    case 7:
        s = m->data;
        if ((unsigned int)bths_slots[slot].f12 > 3)
            ret = -1;
        else if (btser_setMode(bths_conns[bths_slots[slot].f12].ser, s->mode) != 1)
            ret = -1;
        break;
    case 0:
        ret = -1;
        if ((unsigned int)bths_slots[slot].f12 <= 3
            && btser_send(bths_conns[bths_slots[slot].f12].ser, m->data, m->len) == 0)
            ret = m->len;
        break;
    case 1:
        for (i = 0; i < 2 && found == 2; i++)
            if (bths_conns[i].used != 0 && StarRec_PAL_strcmp(m->data, bths_conns[i].addr) == 0)
                found = i;
        if (found != 2) {
            bths_slots[slot].f12 = found;
            bths_conns[found].slot = slot;
            if (btser_ctlOn(bths_conns[found].ser) != 0)
                ret = -1;
            break;
        }
        for (j = 2; j < 4 && bths_conns[j].used != 0; j++)
            ;
        if (j == 4)
            ret = -1;
        else if (btser_connect(bths_conns[j].ser, m->data) != 0)
            ret = -1;
        else {
            bths_conns[j].used = 1;
            bths_slots[slot].f12 = j;
            bths_conns[j].slot = slot;
        }
        break;
    case 2:
        if ((unsigned int)bths_slots[slot].f12 > 3)
            ret = -1;
        else if (btser_disconnect(bths_conns[bths_slots[slot].f12].ser) != 0)
            ret = -1;
        break;
    case 3:
        if ((unsigned int)bths_slots[slot].f12 > 3)
            ret = -1;
        else if (btser_flowOn(bths_conns[bths_slots[slot].f12].ser) != 0)
            ret = -1;
        break;
    case 4:
        if ((unsigned int)bths_slots[slot].f12 > 3)
            ret = -1;
        else if (btser_linkConnect(bths_conns[bths_slots[slot].f12].ser) != 0)
            ret = -1;
        break;
    case 5:
        if ((unsigned int)bths_slots[slot].f12 > 3)
            ret = -1;
        else if (btser_sniff(bths_conns[bths_slots[slot].f12].ser) != 0)
            ret = -1;
        break;
    }
    return ret;
}
