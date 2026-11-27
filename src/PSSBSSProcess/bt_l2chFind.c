/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_l2ch *bt_l2chValid(unsigned short cid) __asm__("FUN_08229570");
int bt_l2regCheck(struct bt_l2reg *r) __asm__("FUN_082295b4");
struct bt_l2ch *bt_l2chById(unsigned char id) __asm__("FUN_082295e0");
struct bt_l2ch *bt_l2chByRid(unsigned char id, struct bt_lnk *l) __asm__("FUN_08229624");

struct bt_l2ch *bt_l2chValid(unsigned short cid)
{
    struct bt_l2ch *c;

    if ((unsigned short)(cid - 0x40) >= 0x2b)
        return 0;
    c = &bt_glob.l2ch[cid - 0x40];
    if (c->cid == 0 || c->st == 0)
        return 0;
    return c;
}

int bt_l2regCheck(struct bt_l2reg *r)
{
    unsigned int i;

    for (i = 0; i < 6; i++)
        if (bt_glob.l2reg[i] == r)
            return 1;
    return 0;
}

struct bt_l2ch *bt_l2chById(unsigned char id)
{
    unsigned int i;

    for (i = 0; i < 0x2b; i++)
        if (bt_glob.l2ch[i].cid != 0 && (unsigned char)bt_glob.l2ch[i].id == id)
            return &bt_glob.l2ch[i];
    return 0;
}

struct bt_l2ch *bt_l2chByRid(unsigned char id, struct bt_lnk *l)
{
    unsigned int i;

    for (i = 0; i < 0x2b; i++)
        if (bt_glob.l2ch[i].cid != 0 && bt_glob.l2ch[i].rid == id && bt_glob.l2ch[i].lnk == l)
            return &bt_glob.l2ch[i];
    return 0;
}

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
struct bt_l2ch *bt_l2chNew(struct bt_l2reg *reg) __asm__("FUN_08229684");
struct bt_l2ch *bt_l2chNewPsm(unsigned short psm, unsigned short *st) __asm__("FUN_0822971c");

struct bt_l2ch *bt_l2chNew(struct bt_l2reg *reg)
{
    unsigned int i;
    struct bt_l2ch *c;

    for (i = 0; i < 0x2b; i++) {
        if (bt_glob.l2ch[i].cid == 0) {
            c = &bt_glob.l2ch[i];
            bt_memset(c, 0, 0x78);
            bt_glob.l2ch[i].cid = i + 0x40;
            bt_glob.l2ch[i].flags = 0x800;
            bt_glob.l2ch[i].reg = reg;
            bt_glob.l2ch[i].rcid = 0;
            bt_glob.l2ch[i].mtu = 0x2a0;
            if (reg)
                bt_glob.l2ch[i].f74 = reg->mtu;
            return c;
        }
    }
    return 0;
}

struct bt_l2ch *bt_l2chNewPsm(unsigned short psm, unsigned short *st)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (bt_glob.l2reg[i] != 0 && bt_glob.l2reg[i]->psm == psm) {
            *st = 4;
            return bt_l2chNew(bt_glob.l2reg[i]);
        }
    }
    *st = 2;
    return 0;
}

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_lnkConnected(struct bt_lnk *l) __asm__("FUN_081eeb18");
struct bt_l2ch *bt_l2chAlloc(struct bt_l2reg *reg, struct bt_lnk *l, int *rc) __asm__("FUN_08229774");
void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n) __asm__("FUN_082297c8");
void bt_l2chFree(struct bt_l2ch *c) __asm__("FUN_08229814");

struct bt_l2ch *bt_l2chAlloc(struct bt_l2reg *reg, struct bt_lnk *l, int *rc)
{
    struct bt_l2ch *c;
    int r;

    if (l != 0 && l->used == 3) {
        c = bt_l2chNew(reg);
        if (c) {
            l->nch++;
            c->lnk = l;
            *rc = 0;
            return c;
        }
        r = 12;
    } else
        r = 17;
    *rc = r;
    return 0;
}

void bt_l2chDeliver(struct bt_l2ch *c, unsigned char ev, unsigned short n)
{
    unsigned int b = c->flags >> 10 & 1;

    if (b == 0) {
        bt_glob.ev.code = ev;
        bt_glob.ev.n = n;
        c->reg->cb(c->cid, &bt_glob.ev);
        bt_glob.ev.code = b;
    }
}

void bt_l2chFree(struct bt_l2ch *c)
{
    struct bt_lnk *l;

    c->st = 0;
    if (c->flags & 0xc)
        bt_timerStop(&c->tmr, 1);
    if (!(c->flags & 1)) {
        c->cid = 0;
        l = c->lnk;
        if (l) {
            l->nch--;
            c->lnk = 0;
            if (l->regs.next == &l->regs && l->nch == 0 && l->f74 != 0)
                bt_lnkConnected(l);
        }
    }
}
