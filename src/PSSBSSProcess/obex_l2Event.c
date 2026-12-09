/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

struct obex_link_ext {
    struct obex_link l;
    unsigned short f84;
};

struct obex_l2ev {
    unsigned char type;
    unsigned char status;
    char pad2[2];
    void *reg;
    struct obex_dev *dev;
    unsigned char f0c;
    char pad0d;
    unsigned short f0e;
    struct obex_acl *acl;
};

struct obex_l2acl {
    char pad0[0x1c];
    struct obex_acl *acl;
};

struct obex_l2timer {
    char pad0[8];
    struct obex_timer t;
};

extern unsigned char obex_linkMode __asm__("d_083d5490");
extern struct obex_l2timer obex_l2Timer __asm__("d_083d549c");
extern char obex_l2Owner[] __asm__("d_083d547c");
int obex_linkAnyFlag8(void) __asm__("FUN_081e7110");
void obex_linkRearm(struct obex_dev *dev) __asm__("FUN_081e6f90") __attribute__((nothrow));
int obex_lnkReq24(struct obex_dev *dev) __asm__("FUN_081f1008");
int obex_devUnpark(struct obex_dev *dev) __asm__("FUN_081f0fc0");
int obex_devResume(struct obex_dev *dev) __asm__("FUN_081f0f78");
unsigned char bt_setF178(unsigned char v) __asm__("FUN_081f0824");
int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
int obex_l2Open(void *p, unsigned char *addr, void *a, struct obex_dev **dev) __asm__("FUN_081f0514");
int obex_linkDevActive(struct obex_dev *dev) __asm__("FUN_081e7224");
int obex_linkEvent(struct obex_l2ev *e, unsigned char ev, int arg) __asm__("FUN_081e7144") __attribute__((nothrow));
int obex_linkAccept(struct obex_acl *r) __asm__("FUN_081e73d8");
int bt_scoReject(struct obex_acl *s, void *r, unsigned char reason) __asm__("FUN_081f28a4");
int obex_linkSetup(struct obex_acl **acl, struct obex_dev *dev, unsigned char mode) __asm__("FUN_081e72a8");
unsigned char obex_linkSharedFlags(struct obex_link *l) __asm__("FUN_081e70cc");

void obex_l2Event(struct obex_l2ev *ev) __asm__("FUN_081e7508");

#define LINKS ((struct dl *)((char *)&obex_mgr + 16))

void obex_l2Event(struct obex_l2ev *ev)
{
    int f = 0;
    struct obex_link *l, *next;

    switch (ev->type) {
    case 4: {
        l = ev->reg;
        if (&obex_mgr != (void *)l || ev->status != 0)
            break;
        obex_mgr.f18++;
        if (obex_linkAnyFlag8())
            obex_mgr.f1c = 1;
        for (l = (struct obex_link *)LINKS->next, next = (struct obex_link *)l->dl.next;
             l != (struct obex_link *)LINKS; l = next, next = (struct obex_link *)l->dl.next) {
            if (obex_linkConnected(l) == 0) {
                l->f14 = (int)ev->dev;
                l->f10 = ev->status;
                l->cb(l, 2, 0);
            }
        }
        obex_linkRearm(ev->dev);
        obex_mgr.mode = obex_mgr.reqMode;
        break;
    }
    case 6: {
        if (ev->f0c != 0)
            break;
        if (ev->reg != &obex_mgr)
            break;
        obex_mgr.f18--;
        for (l = (struct obex_link *)LINKS->next, next = (struct obex_link *)l->dl.next;
             l != (struct obex_link *)LINKS; l = next, next = (struct obex_link *)l->dl.next) {
            if (l->acl != 0 && l->acl->dev == ev->dev)
                l->acl = 0;
            if (obex_linkConnected(l) == 0) {
                l->f14 = (int)ev->dev;
                l->f10 = ev->status;
                l->cb(l, 3, 0);
            }
        }
        break;
    }
    case 14:
        if (ev->reg != &obex_mgr)
            break;
        if (ev->f0c == 0) {
            if (obex_linkAnyFlag8())
                bt_setF178(0);
            else
                bt_setF178(2);
        } else if (obex_mgr.f1c != 0)
            obex_lnkReq24(ev->dev);
        else
            bt_setF178(2);
        obex_mgr.f1c = 0;
        break;
    case 7: {
        l = (struct obex_link *)((char *)ev->reg - 0x24);
        if (ev->reg == &obex_mgr) {
            if (ev->status == 0)
                obex_mgr.f18++;
            break;
        }
        if (ev->status == 0) {
            if (obex_linkAnyFlag8())
                bt_setF178(0);
        } else
            f = 1;
        l->f14 = (int)ev->dev;
        l->f10 = ev->status;
        l->cb(l, 1, f);
        if (f == 0 && dl_contains(LINKS, &l->dl) && l->acl != 0)
            obex_linkRearm(l->acl->dev);
        break;
    }
    case 27: {
        int r;

        for (l = (struct obex_link *)LINKS->next, next = (struct obex_link *)l->dl.next;
             l != (struct obex_link *)LINKS; l = next, next = (struct obex_link *)l->dl.next) {
            if (l->flags & 0x20) {
                l->flags &= ~0x20;
                l->f10 = ev->status;
                if (ev->status == 0) {
                    struct obex_acl *a = ((struct obex_l2acl *)ev->dev)->acl;

                    l->acl = a;
                    r = obex_l2Open(&l->f24, a->addr, a->pad10, &a->dev);
                    if (r == 0) {
                        l->cb(l, 1, 0);
                        continue;
                    }
                    if (r == 2)
                        continue;
                }
                l->cb(l, 1, 1);
            }
        }
        break;
    }
    case 5:
        if (ev->status != 0)
            f = 1;
        obex_linkEvent(ev, 5, f);
        break;
    case 24:
        if (obex_linkDevActive(ev->acl->dev)) {
            bt_scoReject(ev->acl, obex_l2Owner, 13);
            break;
        }
        __asm__ ("" : : "r" (f));
        if (obex_linkEvent(ev, 4, 0) == 0) {
            obex_linkAccept(ev->acl);
            obex_mgr.f30 = 0;
        }
        break;
    case 16:
        if (ev->status != 0)
            if (ev->status != 0xf2) {
            f = 1;
            if (obex_linkMode != 1) {
                if (obex_linkMode == 5)
                    obex_linkMode = 2;
                else
                    obex_linkMode--;
                obex_l2Timer.t.owner = (struct obex_link *)ev->acl;
                obex_timerStart(&obex_l2Timer.t, 0, 1);
                break;
            }
        }
        obex_linkEvent(ev, 5, f);
        if (ev->status != 0)
            obex_linkRearm(ev->acl->dev);
        break;
    case 15:
        if (ev->status != 0)
            f = 1;
        obex_linkEvent(ev, 6, f);
        obex_linkRearm(ev->acl->dev);
        break;
    case 19:
        if (ev->status != 0)
            f = 1;
        obex_linkEvent(ev, 8, f);
        break;
    case 18:
        obex_linkEvent(ev, 7, 0);
        break;
    case 9: {
        int r;

        if (ev->reg != &obex_mgr)
            break;
        for (l = (struct obex_link *)LINKS->next; l != (struct obex_link *)LINKS; l = (struct obex_link *)l->dl.next) {
            __asm__ volatile ("" : : "r" (next));
            if (l->acl == 0 || l->acl->dev != ev->dev || l->f78 == 0 || obex_linkConnected(l) == 0)
                continue;
            l->f10 = ev->status;
            if (ev->f0c == 0) {
                l->cb(l, 10, 0);
                if (dl_contains(LINKS, &l->dl) == 0)
                    return;
                if (l->f10 == 0 && l->acl != 0)
                    obex_linkRearm(l->acl->dev);
                if (l->flags & 4) {
                    l->flags &= ~4;
                    r = obex_linkSetup(&l->f34, l->acl->dev, obex_linkMode);
                    if (r == 2)
                        break;
                    l->cb(l, 5, r);
                }
            } else {
                ((struct obex_link_ext *)l)->f84 = ev->f0e;
                l->cb(l, 9, 0);
            }
        }
        break;
    }
    case 99: {
        struct dl *p;
        struct obex_dev *d = ev->dev;

        if (d->f43 == 3) {
            obex_devUnpark(d);
            break;
        }
        if (d->f43 != 2)
            break;
        for (p = LINKS->next; p != LINKS; p = p->next)
            if (((struct obex_link *)p)->acl != 0 && ((struct obex_link *)p)->acl->dev == d)
                break;
        if (p == LINKS)
            p = 0;
        l = (struct obex_link *)p;
        if (l != 0 && (obex_linkSharedFlags(l) & 1))
            obex_devResume(ev->dev);
        break;
    }
    }
}
