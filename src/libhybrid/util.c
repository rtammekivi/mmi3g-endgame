#include <string.h>
#include "a2dg.h"

typedef struct HGJobEntry {
    unsigned state;
    int unk04;
    int unk08;
    HGError *error;
} HGJobEntry;

typedef struct HGJobList {
    void *ctx;
    int unk04;
    int refs;
    void *owner;
    int count;
    int unk14;
    int unk18;
    int unk1c;
    volatile HGJobEntry *entries;
} HGJobList;

extern void *hwgObjectContext(void *obj) __asm__("FUN_000144f4");

void HGJobList_destroy(HGJobList *l);

float hgByteToUnit(unsigned char b)
{
    unsigned x = b | ((b << 24) | (b << 16) | (b << 8));
    unsigned v = x;
    int n = 0;
    int e;
    unsigned m;
    HGFloat u;
    float f;

    if (v <= 0xffff)
        n = 16;
    else
        v >>= 16;
    if (v <= 0xff)
        n += 8;
    else
        v >>= 8;
    if (v <= 15)
        n += 4;
    else
        v >>= 4;
    if (v <= 3)
        n += 2;
    else
        v >>= 2;
    n += 2 >> v;
    e = 126 - n;
    x <<= n;
    m = x + 0x100;
    if (m < x) {
        e++;
        m = (m >> 1) | 0x80000000;
    }
    m >>= 8;
    if (b == 0)
        return 0.0f;
    u.i = (e << 23) | (m & 0x7fffff);
    f = u.f;
    return f;
}

HGJobList *HGJobList_create(void *ctx, void *owner, int count)
{
    int size = sizeof(HGJobList) + count * sizeof(HGJobEntry);
    HGJobList *l = hgAlloc(ctx, size, 0, 0, 0);

    if (l == 0)
        return 0;
    l->entries = (volatile HGJobEntry *)(l + 1);
    l->unk1c = 0;
    l->owner = owner;
    l->count = count;
    l->unk14 = 0;
    l->unk18 = 0;
    memset((void *)l->entries, 0, count * 16);
    if (!hgObjectCreate(l, 3, 10, (void (*)(void *))HGJobList_destroy, ctx)) {
        hgFree(ctx, l);
        return 0;
    }
    l->refs = 0;
    return l;
}

void HGJobList_destroy(HGJobList *l)
{
    l->refs--;
    hgObjectDone(l);
    hgFree(hwgObjectContext(l), l);
}

int HGJobList_report(HGJobList *l, unsigned i)
{
    if (l->entries[i].state <= 2)
        return 0;
    if (l->entries[i].state == 3)
        hgOutOfMemory(hwgObjectContext(l));
    else
        hgErrorReport(l->entries[i].error, hwgObjectContext(l));
    return 1;
}
