/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

struct sdp_query {
    char pad0[8];
    void *dev;
};

struct sppch_link {
    char pad0[0x68];
    void *req;
};

struct sppch_chev {
    unsigned char type;
    unsigned char status;
    char pad2[2];
    void *req;
    union {
        void *dev;
        struct sdp_query *query;
        struct sppch_link *link;
        int i;
    } u;
    unsigned char local;
};

unsigned char sppch_find(void *h, void *x) __asm__("FUN_081e8c18");
int sppch_bind(unsigned char idx, unsigned char flag) __asm__("FUN_081e881c");
int sppch_disconnect(unsigned char idx) __asm__("FUN_081e86ec");
int sppch_sdpParse(unsigned char idx, struct sdp_query *q) __asm__("FUN_081e88c8");
int bt_lnkSetCtx(void *ctx, void *l) __asm__("FUN_081f09d0");
int bt_chAccept(void *l, unsigned char srv, void *c, unsigned char n) __asm__("FUN_081f3ca8");

void sppch_chEvent(struct sppch_chev *e) __asm__("FUN_081e8d88");

void sppch_chEvent(struct sppch_chev *e)
{
    unsigned char idx;
    unsigned char state;
    int ret;
    int code;

    switch (e->type) {
    case 7:
        idx = sppch_find(e->u.dev, e->req);
        if (idx == 0xff)
            return;
        if (e->status == 0) {
            sppch.ch[idx].state = 2;
            if (bt_lnkSetCtx(sppch.ch[idx].f1a8, sppch.ch[idx].f1a4) != 0)
                return;
            if (sppch_bind(idx, 0) == 2)
                sppch.ch[idx].state = 3;
            else {
                sppch.ch[idx].evt.idx = idx;
                sppch.ch[idx].evt.type = 1;
                sppch.ch[idx].evt.fc = 1;
                sppch.ch[idx].evt.f14.i = e->u.i;
                sppch.ch[idx].evt.f10 = e->status;
                sppch_disconnect(idx);
            }
        } else {
            sppch.ch[idx].state = 0;
            sppch.ch[idx].inuse = 0;
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].evt.type = 1;
            sppch.ch[idx].evt.f14.i = e->u.i;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].evt.f10 = e->status;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
            sppch.ch[idx].evt.f14.i = 0;
        }
        break;
    case 6:
        idx = sppch_find(e->u.dev, e->req);
        if (idx == 0xff)
            return;
        sppch.ch[idx].state = 0;
        sppch.ch[idx].inuse = 0;
        sppch.ch[idx].evt.idx = idx;
        if (e->local != 0)
            sppch.ch[idx].evt.f4 = 0;
        else {
            switch (e->status) {
            case 8:
                sppch.ch[idx].evt.f4 = 8;
                break;
            case 19:
                sppch.ch[idx].evt.f4 = 19;
                break;
            default:
                sppch.ch[idx].evt.f4 = 0;
                break;
            }
        }
        sppch.ch[idx].evt.f10 = e->status;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        break;
    case 45:
        idx = sppch_find(e->u.link, e->u.link->req);
        if (idx == 0xff)
            return;
        if (e->status == 0) {
            if (sppch_bind(idx, 0) == 2)
                sppch.ch[idx].state = 3;
            else {
                sppch.ch[idx].evt.f4 = 22;
                sppch.ch[idx].evt.idx = idx;
                sppch.ch[idx].evt.type = 1;
                sppch.ch[idx].evt.fc = 1;
                sppch.ch[idx].evt.f14.i = e->u.i;
                sppch.ch[idx].evt.f10 = e->status;
                sppch_disconnect(idx);
            }
        } else {
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].evt.type = 1;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].evt.f14.i = e->u.i;
            sppch.ch[idx].evt.f10 = e->status;
            sppch_disconnect(idx);
        }
        break;
    case 50:
        idx = sppch_find(e->u.query->dev, 0);
        if (idx == 0xff)
            return;
        ret = sppch_sdpParse(idx, e->u.query);
        if (ret == 0) {
            ret = sppch.ch[idx].f8;
            if (ret == 1) {
                state = sppch.ch[idx].state;
                sppch.ch[idx].state = 5;
                ret = bt_chAccept(sppch.ch[idx].f1a4, sppch.ch[idx].f128, &sppch.ch[idx].f1c[0x84], 1);
                if (ret != 2) {
                    sppch.ch[idx].state = state;
                    code = 1;
                    sppch.ch[idx].evt.idx = idx;
                    sppch.ch[idx].evt.type = code;
                    sppch.ch[idx].evt.f14.i = e->u.i;
                    sppch.ch[idx].evt.fc = code;
                    sppch.ch[idx].evt.f10 = e->status;
                    sppch_disconnect(idx);
                    sppch.ch[idx].evt.f14.i = 0;
                } else
                    sppch.ch[idx].f124 = &sppch.ch[idx].f1c[0x84];
            }
        } else if (ret == 24) {
            if (sppch_bind(idx, 1) != 2) {
                sppch.ch[idx].evt.idx = idx;
                sppch.ch[idx].evt.type = 1;
                sppch.ch[idx].evt.f14.i = e->u.i;
                sppch.ch[idx].evt.fc = 1;
                sppch.ch[idx].evt.f10 = e->status;
                sppch_disconnect(idx);
                sppch.ch[idx].evt.f14.i = 0;
            }
        } else if (sppch.ch[idx].f8 == 1) {
            sppch.ch[idx].state = 2;
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].evt.f14.i = e->u.i;
            sppch.ch[idx].evt.type = 1;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].evt.f10 = e->status;
            sppch_disconnect(idx);
        }
        break;
    case 51:
    case 52:
        idx = sppch_find(e->u.query->dev, 0);
        if (idx == 0xff)
            return;
        if (sppch.ch[idx].f8 == 1) {
            sppch.ch[idx].state = 2;
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].evt.type = 1;
            sppch.ch[idx].evt.f14.i = e->u.i;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].evt.f10 = e->status;
            sppch_disconnect(idx);
            sppch.ch[idx].evt.f14.i = 0;
        } else {
            sppch.ch[idx].evt.type = 6;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].evt.f10 = e->status;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
        }
        break;
    }
}
