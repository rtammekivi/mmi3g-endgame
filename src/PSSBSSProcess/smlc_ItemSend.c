/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_meta {
    char pad00[0x38];
    unsigned short n;
};

struct smlc_data {
    char pad00[0x0c];
    void *ptr;
    unsigned short len;
    char pad12[0x1c - 0x12];
    struct smlc_meta *meta;
    char pad20[0x28 - 0x20];
    unsigned char flags;
};

struct smlc_item {
    char pad00[0x14];
    unsigned char kind;
    unsigned char flags;
    char pad16[0x1c - 0x16];
    union {
        struct smlc_data d;
        struct {
            char pad1c[0x28 - 0x1c];
            struct smlc_data *a;
            char pad2c[0x30 - 0x2c];
            struct smlc_data *b;
        } p;
    } u;
};

int smlc_ItemSize(void *wbx, struct smlc_item *item) __asm__("FUN_080c73cc");
int smlc_ItemEncode(void *wbx, struct smlc_item *item) __asm__("FUN_080c7360");

int smlc_ItemSend(struct smlc_item *item, int flush) __asm__("FUN_080d94b4");

static int smlc_ItemSplit(struct smlc_item *item, int size)
{
    unsigned short room;
    struct smlc_data *d;

    if (smlc.flags & 0x8000 || smlc.used + 41 >= smlc.max)
        return 31;

    room = smlc.max - smlc.used - 41;
    switch (item->kind) {
    case 22:
    case 24:
        d = item->u.p.a;
        break;
    case 35:
        d = item->u.p.b;
        break;
    case 12:
        d = &item->u.d;
        break;
    default:
        return 31;
    }
    if ((item->flags & 16) == 0 && (d->meta == 0 || d->meta->n == 0))
        return 31;
    if (room <= size - d->len + 1)
        return 31;
    room = d->len - size + room - 1;
    if ((item->flags & 16) == 0) {
        item->flags |= 16;
        smlc.user = d->ptr;
        smlc.userLen = d->len;
        smlc.userSent = 0;
    }
    d->flags |= 64;
    d->len = room;
    smlc.userSent += room;
    if (smlc_ItemSend(item, 0) == 0)
        return 31;
    smlc.hdr++;
    return 2;
}

int smlc_ItemSend(struct smlc_item *item, int flush)
{
    int size;

    if (smlc.hdr <= 10)
        return 30;
    if (smlc.max != 0) {
        size = smlc_ItemSize(smlc.wbx, item);
        if (flush == 0 && smlc.used + size > smlc.max - 41)
            return smlc_ItemSplit(item, size);
        smlc.used += size;
    }
    if (item->kind != 7 && item->kind != 16 && item->kind != 15 && item->kind != 17 && item->kind != 35)
        smlc.flags |= 16;
    if (smlc_ItemEncode(smlc.wbx, item) != 0)
        return 0;
    smlc.flags |= 128;
    return 2;
}
