/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

struct sppch_rfev {
    unsigned char type;
    char pad1[3];
    int f4;
    unsigned short f8;
    char pada[2];
    int dev;
};

struct sppch_info {
    char pad0[8];
    int f8;
    unsigned char fc;
};

extern unsigned char sppch_localDisc __asm__("d_083c0af4");

unsigned char sppch_findL2(void *l) __asm__("FUN_081e925c");
void *bt_chMuxGet(void *c) __asm__("FUN_081f430c");
unsigned char sppch_find(void *h, void *x) __asm__("FUN_081e8c18");
int sppch_bind(unsigned char idx, unsigned char flag) __asm__("FUN_081e881c");
int bt_chResume(void *c) __asm__("FUN_081f3dbc");
int sppch_alloc(unsigned char *out) __asm__("FUN_081e8450");
int bt_lnkConnect(void *ctx, void *addr, void *req, void **out) __asm__("FUN_081f0514");
int bt_chSendCtl(void *c, int on) __asm__("FUN_081f3e80");
struct sppch_info *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
void sppch_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_081e8c68");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int obex_linkStart(struct obex_link *l, int keep) __asm__("FUN_081e7fbc");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int bt_linkSetTimeout(void *l, void *param, int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
int bt_linkDrop(void *l) __asm__("FUN_081e7d00");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_chCredit(void *c, unsigned char n) __asm__("FUN_081f4234");
int sppch_disconnect(unsigned char idx) __asm__("FUN_081e86ec");
int bt_lnkRelease(void *r, void *l, unsigned char op, int x) __asm__("FUN_081f0674");

void sppch_rfEvent(void *c, struct sppch_rfev *ev) __asm__("FUN_081e92ac");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

int sppch_inuse(unsigned char idx)
{
    return idx >= 2 || sppch.ch[idx].inuse;
}

void sppch_rfEvent(void *c, struct sppch_rfev *ev)
{
    unsigned char idx;
    struct obex_link *l;
    struct obex_link *m;
    unsigned char *addr;
    struct sppch_info *info;
    struct sppch_chan *ch;
    unsigned char *dev;
    unsigned char disc;

    idx = sppch_findL2(c);
    if (ev->type == 3 || ev->type == 4)
        a2dp_dbg_conn("spprf", ev->type, idx, idx != 0xff ? sppch.ch[idx].state : -1);
    switch (ev->type) {
    case 1:
        idx = sppch_find(bt_chMuxGet(c), 0);
        if (idx != 0xff) {
            switch (sppch.ch[idx].state) {
            case 6:
            case 7:
            case 8:
            case 9:
            case 11:
            case 16:
                goto reject;
            case 2:
                sppch_bind(idx, 0);
            case 3:
            case 4:
            case 5:
                if (sppch.ch[idx].state == 5)
                    bt_chResume(sppch.ch[idx].f124);
                sppch.ch[idx].state = 5;
                sppch.ch[idx].f8 = 0;
                sppch.ch[idx].f124 = c;
                bt_chSendCtl(c, 1);
                return;
            default:
                return;
            }
        }
        if (sppch_alloc(&idx) != 0)
            goto reject;
        sppch.ch[idx].state = 5;
        sppch.ch[idx].f8 = 0;
        sppch.ch[idx].f1a4 = bt_chMuxGet(c);
        sppch.ch[idx].f124 = c;
        bt_lnkConnect(sppch.ch[idx].f1a8, (char *)sppch.ch[idx].f1a4 + 60, 0, &sppch.ch[idx].f1a4);
        sppch.ch[idx].evt.type = 3;
        sppch.ch[idx].evt.idx = idx;
        sppch.ch[idx].evt.f14.i = (int)sppch.ch[idx].f1a4;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        return;
    reject:
        bt_chSendCtl(c, 0);
        return;
    case 2:
        if (idx == 0xff)
            return;
        sppch.ch[idx].state = 6;
        ch = &sppch.ch[idx];
        dev = (unsigned char *)ev->dev;
        info = btmgr_getLocalInfo();
        l = &ch->link;
        addr = dev + 60;
        if (obex_linkAdd(l, sppch_linkEvent) != 18) {
            if (obex_linkOpen(l, addr) == 0) {
                if (obex_linkStart(l, 0) == 0) {
                    __asm__ volatile ("" : : "r" (l));
                    if (bt_linkSetTimeout(l, info, info->f8) == 0 && obex_linkSetF5d(l, info->fc) == 0)
                        goto up;
                    obex_linkClose(l);
                    bt_linkDrop(l);
                } else
                    obex_linkClose(l);
            }
            obex_linkRemove(l);
        }
    up:
        sppch.ch[idx].state = 11;
        sppch.ch[idx].evt.type = 1;
        sppch.ch[idx].evt.idx = idx;
        sppch.ch[idx].evt.f14.i = (int)sppch.ch[idx].f1a4;
        sppch.ch[idx].evt.fc = 0;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        return;
    case 6:
        dl_append(&sppch.pool, (struct dl *)ev->dev);
        if (idx == 0xff)
            return;
        sppch.ch[idx].evt.idx = idx;
        sppch.ch[idx].evt.type = 28;
        sppch.ch[idx].evt.fc = ev->f4;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        return;
    case 5:
        bt_chCredit(c, 1);
        if (idx == 0xff)
            return;
        sppch.ch[idx].evt.idx = idx;
        sppch.ch[idx].evt.type = 27;
        sppch.ch[idx].evt.f14.i = ev->dev;
        sppch.ch[idx].evt.f18 = ev->f8;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        return;
    case 3:
        if (idx != 0xff)
            sppch.ch[idx].state = 4;
        disc = 1;
        break;
    case 4:
        if (idx != 0xff) {
            ch = &sppch.ch[idx];
            m = &ch->link;
            bt_linkDrop(m);
            obex_linkClose(m);
            obex_linkRemove(m);
            sppch.ch[idx].evt.idx = idx;
            switch (sppch.ch[idx].state) {
            case 5:
                sppch.ch[idx].state = 4;
                if (sppch.ch[idx].f8 == 1) {
                    sppch.ch[idx].evt.type = 1;
                    sppch.ch[idx].evt.fc = 1;
                    sppch.ch[idx].evt.f14.i = ev->dev;
                    sppch.ch[idx].evt.f10 = 19;
                    sppch_disconnect(idx);
                } else if (sppch.ch[idx].fc == 1) {
                    sppch.ch[idx].evt.type = 2;
                    sppch.ch[idx].evt.fc = 0;
                    sppch.ch[idx].evt.f14.i = ev->dev;
                    sppch.ch[idx].evt.f10 = 19;
                    bt_lnkRelease(sppch.ch[idx].f1a8, sppch.ch[idx].f1a4, 19, 0);
                    sppch.ch[idx].fc = 0;
                    sppch.ch[idx].state = 0;
                    sppch.ch[idx].inuse = 0;
                    sppch.ch[idx].f8 = 0;
                    sppch.ch[idx].f240(&sppch.ch[idx].evt);
                } else {
                    sppch.ch[idx].evt.type = 2;
                    sppch.ch[idx].evt.fc = 0;
                    sppch.ch[idx].evt.f14.i = ev->dev;
                }
                sppch.ch[idx].evt.f10 = 0;
                break;
            case 4:
                sppch.ch[idx].evt.type = 2;
                sppch.ch[idx].evt.fc = 0;
                sppch.ch[idx].evt.f10 = 0;
                sppch.ch[idx].evt.f14.i = ev->dev;
                if (sppch_localDisc == 1)
                    sppch.ch[idx].evt.f4 = 19;
                else
                    sppch.ch[idx].evt.f4 = 22;
                sppch_disconnect(idx);
                break;
            case 11:
                sppch.ch[idx].evt.type = 2;
                sppch.ch[idx].evt.f4 = 0;
                sppch.ch[idx].evt.f14.i = ev->dev;
                sppch.ch[idx].state = 2;
                break;
            case 10:
                sppch.ch[idx].evt.type = 2;
                sppch.ch[idx].evt.f4 = 0;
                sppch.ch[idx].evt.f14.i = ev->dev;
                sppch.ch[idx].state = 0;
                sppch.ch[idx].inuse = 0;
                sppch.ch[idx].f8 = 0;
                bt_lnkRelease(sppch.ch[idx].f1a8, sppch.ch[idx].f1a4, 19, 0);
                sppch.ch[idx].f240(&sppch.ch[idx].evt);
                break;
            }
            sppch.ch[idx].f8 = 0;
        }
        disc = 0;
        break;
    default:
        return;
    }
    sppch_localDisc = disc;
}
