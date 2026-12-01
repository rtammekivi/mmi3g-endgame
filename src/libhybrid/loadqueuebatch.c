#include <string.h>
#include "a2dg.h"

typedef struct HGResource {
    void *ctx;
    int unk04;
    int refs;
} HGResource;

typedef struct HWGLoadQueueEntry {
    unsigned state;
    HGResource *object;
    char *name;
    HGError *error;
} HWGLoadQueueEntry;

typedef struct HWGLoadQueueFlags {
    unsigned done : 1;
    unsigned failed : 1;
} HWGLoadQueueFlags;

typedef struct HWGLoadQueueBatch {
    void *ctx;
    int unk04;
    int refs;
    void *cond;
    int count;
    int current;
    HWGLoadQueueFlags flags;
    struct HWGLoadQueueBatch *next;
    volatile HWGLoadQueueEntry *entries;
} HWGLoadQueueBatch;

extern int hgCondLock(void *c);
extern int hgCondUnlock(void *c);
extern int hgCondWaitLocked(void *c);
extern void *hgSysMalloc(int size);
extern void hgSysFree(void *p);
extern char *hgjStringUTFDefault(HGJString *s);
extern void hgjStringRelease(HGJString *s);

void *hwgObjectContext(void *obj);

void HWGLoadQueueBatch_destroy(HWGLoadQueueBatch *l);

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

HWGLoadQueueBatch *HWGLoadQueueBatch_create(void *ctx, void *cond, int count)
{
    int size = sizeof(HWGLoadQueueBatch) + count * sizeof(HWGLoadQueueEntry);
    HWGLoadQueueBatch *l = hgAlloc(ctx, size, 0, 0, 0);

    if (l == 0)
        return 0;
    l->entries = (volatile HWGLoadQueueEntry *)(l + 1);
    l->next = 0;
    l->cond = cond;
    l->count = count;
    l->current = 0;
    *(unsigned *)&l->flags = 0;
    memset((void *)l->entries, 0, count * 16);
    if (!hgObjectCreate(l, 3, 10, (void (*)(void *))HWGLoadQueueBatch_destroy, ctx)) {
        hgFree(ctx, l);
        return 0;
    }
    l->refs = 0;
    return l;
}

void HWGLoadQueueBatch_destroy(HWGLoadQueueBatch *l)
{
    l->refs--;
    hgObjectDone(l);
    hgFree(hwgObjectContext(l), l);
}

int HWGLoadQueueBatch_report(HWGLoadQueueBatch *l, unsigned i)
{
    if (l->entries[i].state <= 2)
        return 0;
    if (l->entries[i].state == 3)
        hgOutOfMemory(hwgObjectContext(l));
    else
        hgErrorReport(l->entries[i].error, hwgObjectContext(l));
    return 1;
}

void HWGLoadQueueBatch_waitAll(HWGLoadQueueBatch *l);

void HWGLoadQueueBatch_acquireAllBitmaps(HWGLoadQueueBatch *l)
{
    int i;

    HWGLoadQueueBatch_waitAll(l);
    if (l->flags.failed) {
        for (i = 0; i < l->count; i++)
            if (HWGLoadQueueBatch_report(l, i))
                break;
    } else {
        for (i = 0; i < l->count; i++)
            l->entries[i].state = 2;
    }
}

static __inline__ int HWGLoadQueueBatch_finished(HWGLoadQueueBatch *l, int i)
{
    return l->entries[i].state != 0;
}

void HWGLoadQueueBatch_acquireBitmap(HWGLoadQueueBatch *l, int i)
{
    if (i < 0 || i >= l->count) {
        hgError(hwgObjectContext(l), 5, "");
        return;
    }
    hgCondLock(l->cond);
    while (!HWGLoadQueueBatch_finished(l, i))
        hgCondWaitLocked(l->cond);
    if (!HWGLoadQueueBatch_report(l, i))
        l->entries[i].state = 2;
    hgCondUnlock(l->cond);
}

static __inline__ void HGResource_release(HGResource *r)
{
    void *ctx = r->ctx;

    if (r->refs != 0)
        hgError(ctx, 6, "Resource still referenced");
    else
        hgObjectAbort(r);
}

void HWGLoadQueueBatch_release(HWGLoadQueueBatch *l)
{
    int i;

    for (i = 0; i < l->count; i++) {
        volatile HWGLoadQueueEntry *e = &l->entries[i];
        HGResource *r;
        void *p;

        if ((p = e->name) != 0) {
            hgSysFree(p);
            e->name = 0;
        }
        if (e->object != 0 && e->state == 2)
            e->object = 0;
        else if ((r = e->object) != 0) {
            HGResource_release(r);
            e->object = 0;
        }
        if ((p = e->error) != 0) {
            hgSysFree(p);
            e->error = 0;
        }
    }
}

void HWGLoadQueueBatch_waitAll(HWGLoadQueueBatch *l)
{
    hgCondLock(l->cond);
    while (!l->flags.done)
        hgCondWaitLocked(l->cond);
    hgCondUnlock(l->cond);
}

void HWGLoadQueueBatch_setDone(HWGLoadQueueBatch *l)
{
    l->flags.done = 1;
}

int HWGLoadQueueBatch_isAllCompleted(HWGLoadQueueBatch *l)
{
    return l->flags.done;
}

int HWGLoadQueueBatch_isCompleted(HWGLoadQueueBatch *l, int i)
{
    if (i < 0 || i >= l->count) {
        hgError(hwgObjectContext(l), 5, "");
        return 0;
    }
    return l->entries[i].state != 0;
}

void HWGLoadQueueBatch_complete(HWGLoadQueueBatch *l, int i, HGError *err)
{
    HGError *e;
    HWGLoadQueueFlags f = l->flags;

    if (err->code != 0)
        f.failed = 1;
    l->flags = f;
    hgSysFree(l->entries[i].name);
    l->entries[i].name = 0;
    switch (err->code) {
    case 3:
        l->entries[i].state = 3;
        break;
    case 0:
        l->entries[i].state = 1;
        break;
    default:
        e = hgSysMalloc(sizeof(HGError));
        if (e == 0) {
            l->entries[i].state = 3;
            break;
        }
        l->entries[i].state = 4;
        l->entries[i].error = e;
        *e = *err;
        break;
    }
}

HWGLoadQueueBatch *HWGLoadQueueBatch_last(HWGLoadQueueBatch *l)
{
    if (l != 0 && l->next != 0)
        do
            l = l->next;
        while (l != 0 && l->next != 0);
    return l;
}

void HWGLoadQueueBatch_append(HWGLoadQueueBatch **head, HWGLoadQueueBatch *l)
{
    HWGLoadQueueBatch *t = HWGLoadQueueBatch_last(*head);

    if (t == 0)
        *head = l;
    else
        t->next = l;
}

int HWGLoadQueueBatch_remove(HWGLoadQueueBatch **head, HWGLoadQueueBatch *l)
{
    HWGLoadQueueBatch *p;
    HWGLoadQueueBatch *q;

    if (*head == 0 || l == 0)
        return 0;
    if (*head == l) {
        *head = l->next;
        l->next = 0;
        return 1;
    }
    p = *head;
    q = p->next;
    while (q != 0 && q != l) {
        p = q;
        q = q->next;
    }
    if (q == 0 || q != l)
        return 0;
    p->next = q->next;
    q->next = 0;
    return 1;
}

void HWGLoadQueueBatch_push(HWGLoadQueueBatch *l, HGResource *object, HGJString *s)
{
    char *str = hgjStringUTFDefault(s);
    int n = strlen(str) + 1;

    l->entries[l->current].name = hgSysMalloc(n);
    strncpy(l->entries[l->current].name, str, n);
    hgjStringRelease(s);
    l->entries[l->current].object = object;
    l->current++;
}

void *hwgObjectContext(void *obj)
{
    return *(void **)obj;
}
