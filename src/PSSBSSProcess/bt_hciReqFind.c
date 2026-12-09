/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct bt_hciReq {
    struct dl dl;
    unsigned char type;
    char pad9[0x17];
    unsigned char addr[6];
    char pad26[2];
    unsigned char f28;
    char pad29[0x10];
    unsigned char f39;
};

int bt_memeq(const void *a, int na, const void *b, int nb) __asm__("FUN_081d5c4c");

struct dl *bt_hciReqFind(struct bt_hciReq *r, struct dl *list) __asm__("FUN_081ec3c4");

static int bt_hciReqMatch(struct bt_hciReq *a, struct bt_hciReq *b)
{
    register unsigned char ta __asm__ ("r1") = a->type;
    register unsigned char tb __asm__ ("r2") = b->type;
    unsigned char t = ta;
    unsigned char u = tb;

    if (t != u) {
        if (t != 38)
            goto no;
        if (u != 17)
            goto no;
    }
    switch (t) {
    case 17:
    case 38:
        return bt_memeq(a->addr, 6, b->addr, 6);
    case 26:
        if ((a->f39 & 2) && (b->f39 & 2) && a->f28 == b->f28)
            return 1;
        return 0;
    }
    return 1;
no:
    return 0;
}

struct dl *bt_hciReqFind(struct bt_hciReq *r, struct dl *list)
{
    struct dl *e;

    for (e = list->next; e != list; e = e->next)
        if (bt_hciReqMatch(r, (struct bt_hciReq *)e) != 0)
            return e;
    return 0;
}
