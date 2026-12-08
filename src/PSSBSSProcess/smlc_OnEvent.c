/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_evPart {
    char pad00[0x1c];
    unsigned int pos;
    char pad20[0x34 - 0x20];
    unsigned int off;
    unsigned short left;
};

struct smlc_evData {
    char pad00[0x0c];
    union { char *data; char c; };
    unsigned short len;
    char pad12[0x1c - 0x12];
    struct smlc_evPart *part;
    char pad20[0x28 - 0x20];
    unsigned char flags;
};

struct smlc_evRef {
    char pad00[0x0c];
    unsigned int pos;
};

struct smlc_evItem {
    char pad00[0x14];
    unsigned char kind;
    unsigned char flags;
    char pad16[0x1c - 0x16];
    union {
        struct smlc_evData inl;
        struct {
            char pad1c[0x44 - 0x1c];
            struct smlc_evRef *ref;
        } r;
    } u;
};

struct smlc_evPend {
    char pad00[0x1c];
    unsigned int pos;
};

void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");
void smlc_StartTimerRn(unsigned short timeout) __asm__("FUN_080c4d5c") __attribute__((renesas));

extern const char str_082e5f58[] __asm__("s_082e5f58");

void smlc_OnEvent(void *arg) __asm__("FUN_080d979c");

void smlc_OnEvent(void *arg)
{
    struct wbxml_ev *ev = arg;
    struct smlc_evItem *it;
    struct smlc_evPend *p;
    struct smlc_evData *d;

    if (ev->type == 4) {
        smlc_StartTimerRn(512);
    } else if (smlc.state <= 13) {
        if (ev->type == 1) {
            it = ev->u.item;
            if (it->kind == 7) {
                p = smlc.pendingData;
                if (p != 0 && it->u.r.ref != 0 && it->u.r.ref->pos == p->pos) {
                    smlc.pendingData = 0;
                    smlc.done.item = p;
                    smlc_Notify(17, 200);
                }
            }
            it = ev->u.item;
            if (it->flags & 0x10) {
                switch (it->kind) {
                case 22:
                case 24:
                    d = *(struct smlc_evData **)((char *)ev->u.item + 0x28);
                    break;
                case 35:
                    d = *(struct smlc_evData **)((char *)it + 0x30);
                    break;
                case 12:
                    d = &it->u.inl;
                    break;
                }
                if (d->flags & 0x40) {
                    smlc.pendItem = ev->u.item;
                    d->part->off = 0;
                    d->part->left = 0;
                    d->data = (char *)smlc.user + smlc.userSent;
                    {
                        unsigned short sent = smlc.userSent;
                        d->len = smlc.userLen - sent;
                    }
                    d->flags &= ~0x40;
                    return;
                }
                smlc.userSent = 0;
            }
            goto free;
        } else {
            smlc.done.item = ev->u.item;
            if (ev->type == 0) {
                if ((smlc.mode & 0x60) == 0x20)
                    smlc_Notify(7, 0x191);
                else
                    smlc_Notify(7, 200);
            } else {
                smlc.flags |= 0x40;
                if (ev->type == 3) {
                    smlc.mode &= ~0x40;
                    smlc.flags &= ~0x500;
                    smlc.done.result = 0;
                } else {
                    smlc.done.result = 1;
                }
                smlc.done.cred = 0;
                smlc.done.uri = smlc.tgtUri;
                if (smlc.cb->mode <= 3)
                    smlc.done.str = str_082e5f58;
                smlc_Notify(5, 200);
            }
        }
    } else if (ev->type == 1) {
free:
        smlc_ItemFree(ev->u.item);
    } else {
        smlc.done.item = ev->u.item;
        __asm__ volatile ("" : : "r" (ev));
        if (ev->type == 0)
            smlc_Notify(7, 200);
    }
}
