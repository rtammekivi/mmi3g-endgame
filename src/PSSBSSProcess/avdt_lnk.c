/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void avdt_lnkClosed(struct avdt_lnk *l, int reason) __asm__("FUN_0821cc4c");
void avdt_lnkIdle(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cc84");
void avdt_lnkConnecting(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821ccc8");
void avdt_lnkAccepting(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cd1c");
void avdt_lnkConfig(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cd70");
void avdt_lnkConfig2(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cdb8");
void avdt_lnkOpen(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821ce00");

void avdt_lnkClosed(struct avdt_lnk *l, int reason)
{
    struct avdt_lev ev;

    ev.f4 = reason;
    if (l->state != 0) {
        l->state = 0;
        l->cid = 0;
        ev.type = 3;
        ev.fc = l->f8;
        l->f8 = 0;
        l->cb(l, &ev);
    }
}

void avdt_lnkIdle(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;
    void *p;

    switch (e->type) {
    case 1:
        p = e->f4;
        ev.type = 2;
        ev.fc = l->f8 = p;
        l->cb(l, &ev);
        break;
    case 4:
        avdt_lnkClosed(l, e->cid);
        break;
    }
}

void avdt_lnkConnecting(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;
    void *p;

    ev.f4 = e->cid;
    switch (e->type) {
    case 2:
        l->state = 5;
        p = e->f4;
        ev.type = 1;
        ev.fc = l->f8 = p;
        l->cb(l, &ev);
        break;
    case 4:
        avdt_lnkClosed(l, ev.f4);
        break;
    }
}

void avdt_lnkAccepting(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;
    void *p;

    ev.f4 = e->cid;
    switch (e->type) {
    case 2:
        l->state = 5;
        p = e->f4;
        ev.type = 1;
        ev.fc = l->f8 = p;
        l->cb(l, &ev);
        break;
    case 4:
        avdt_lnkClosed(l, ev.f4);
        break;
    }
}

void avdt_lnkConfig(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;

    ev.f4 = e->cid;
    switch (e->type) {
    case 4:
        avdt_lnkClosed(l, ev.f4);
        break;
    case 6:
        ev.type = 4;
        ev.fc = e->f10;
        l->cb(l, &ev);
        break;
    }
}

void avdt_lnkConfig2(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;

    ev.f4 = e->cid;
    switch (e->type) {
    case 4:
        avdt_lnkClosed(l, ev.f4);
        break;
    case 6:
        ev.type = 4;
        ev.fc = e->f10;
        l->cb(l, &ev);
        break;
    }
}

void avdt_lnkOpen(struct avdt_lnk *l, struct avdt_l2ev *e)
{
    struct avdt_lev ev;

    ev.f4 = e->cid;
    switch (e->type) {
    case 4:
        avdt_lnkClosed(l, ev.f4);
        break;
    case 6:
        ev.type = 4;
        ev.fc = e->f10;
        l->cb(l, &ev);
        break;
    case 5:
        ev.type = 5;
        ev.f8 = e->fc;
        ev.fc = e->f10;
        l->cb(l, &ev);
        break;
    }
}
