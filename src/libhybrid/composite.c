#include "a2dg.h"

typedef struct HWGCompositeEntry {
    HWGDrawable *drawable;
    int z;
} HWGCompositeEntry;

typedef struct HWGComposite {
    HWGDrawable base;
    int unk40[13];
    HWGDrawable *mask;
    HWGCompositeEntry *entries;
    int count;
    int capacity;
} HWGComposite;

extern void hwgDrawableInit(void *d, void *src) __asm__("FUN_00016664");
extern void hwgDrawableDone(void *d) __asm__("FUN_000166e8");
extern int hwgDrawableValidate(HWGDrawable *d) __asm__("FUN_00017bfc");
extern void hwgDrawableRender(HWGDrawable *d, void *g) __asm__("FUN_00017dc4");
extern int hgHasError(void *ctx) __asm__("FUN_0001ce54");
extern int hgRefAdd(void *owner, void *obj) __asm__("FUN_0001dbd4");
extern int hgRefRemove(void *owner, void *obj) __asm__("FUN_0001dc18");
extern int hgRefRemoveAll(void *owner, void **objs, int n) __asm__("FUN_0001dae8");
extern int hgRefReplace(void *owner, void *old, void *obj) __asm__("FUN_0001db60");

static __inline__ int hwgHasFlag(unsigned f, unsigned m)
{
    return (f & m) != 0;
}

static __inline__ void hwgSetFlag(HWGDrawable *d, int f, int on)
{
    if (on)
        d->flags |= f;
    else
        d->flags &= ~f;
}

int HWGComposite_grow(HWGComposite *c)
{
    void *ctx = c->base.ctx;
    int n = c->capacity + 5;
    HWGCompositeEntry *e = hgRealloc(ctx, c->entries, n * sizeof(HWGCompositeEntry));
    int ok = 0;

    if (e != 0) {
        c->capacity = n;
        c->entries = e;
        ok = 1;
    }
    return ok;
}

void HWGComposite_insertAt(HWGComposite *c, int i)
{
    int j;

    for (j = c->count; j > i; j--) {
        c->entries[j].z = c->entries[j - 1].z;
        c->entries[j].drawable = c->entries[j - 1].drawable;
    }
    c->count++;
}

void HWGComposite_removeAt(HWGComposite *c, int i)
{
    for (; i < c->count; i++) {
        c->entries[i].z = c->entries[i + 1].z;
        c->entries[i].drawable = c->entries[i + 1].drawable;
    }
    c->count--;
}

int HWGComposite_contains(HWGComposite *c, HWGComposite *d)
{
    int i;

    if (c == d)
        return 1;
    for (i = 0; i < c->count; i++)
        if (hwgHasFlag(c->entries[i].drawable->flags, 1) && HWGComposite_contains((HWGComposite *)c->entries[i].drawable, d))
            return 1;
    return 0;
}

void HWGComposite_destroy(HWGComposite *c);

HWGComposite *HWGComposite_create(void **src, int w, int h)
{
    void *ctx = *src;
    HWGCompositeEntry *e;
    HWGComposite *c;

    if (w <= 0 || h <= 0) {
        hgError(ctx, 2, "Invalid Composite dimensions");
        return 0;
    }
    e = hgAllocChecked(ctx, 10 * sizeof(HWGCompositeEntry), 0, 0, 0);
    if (e == 0)
        return 0;
    c = hgAllocChecked(ctx, sizeof(HWGComposite), 0, 0, 0);
    if (c == 0) {
        hgFree(ctx, e);
        return 0;
    }
    if (!hgObjectCreate(c, 3, 6, (void (*)(void *))HWGComposite_destroy, ctx)) {
        hgFree(ctx, e);
        hgFree(ctx, c);
        return 0;
    }
    hwgDrawableInit(c, src);
    hwgSetFlag(&c->base, 1, 1);
    hwgSetFlag(&c->base, 8, 1);
    c->base.width = w;
    c->base.height = h;
    c->mask = 0;
    c->capacity = 10;
    c->count = 0;
    c->entries = e;
    return c;
}

void HWGComposite_destroy(HWGComposite *c)
{
    void *ctx = c->base.ctx;
    int i;
    HWGDrawable *m;

    hwgDrawableDone(c);
    if (c->entries != 0) {
        for (i = 0; i < c->count; i++)
            c->entries[i].drawable->refs--;
        hgFree(ctx, c->entries);
        c->entries = 0;
    }
    if ((m = c->mask) != 0) {
        m->refs--;
        c->mask = 0;
    }
    hgObjectDone(c);
    hgFree(ctx, c);
}

void HWGComposite_invalidate(HWGComposite *c)
{
    int i;

    c->base.flags |= 8;
    for (i = 0; i < c->count; i++)
        if (hwgHasFlag(c->entries[i].drawable->flags, 1))
            HWGComposite_invalidate((HWGComposite *)c->entries[i].drawable);
}

int HWGComposite_addDrawable(HWGComposite *c, HWGDrawable *d, int z)
{
    void *ctx = c->base.ctx;
    int found = 0;
    int i;
    int j;

    if (d == 0) {
        hgError(ctx, 1, 0);
        return 0;
    }
    if (c->base.context != d->context) {
        hgError(ctx, 2, "Objects belong to different contexts");
        return 0;
    }
    if ((d->flags & 1) && HWGComposite_contains((HWGComposite *)d, c)) {
        hgError(ctx, 2, "Adding drawable would create cyclic reference");
        return 0;
    }
    for (i = 0; i < c->count; i++) {
        if (c->entries[i].drawable == d) {
            found = 1;
            if (c->entries[i].z != z) {
                j = 0;
                HWGComposite_removeAt(c, i);
                for (; j < c->count && c->entries[j].z < z; j++)
                    ;
                HWGComposite_insertAt(c, j);
                c->entries[j].drawable = d;
                c->entries[j].z = z;
            }
            break;
        }
    }
    if (!found) {
        if (c->count == c->capacity && !HWGComposite_grow(c)) {
            hgError(ctx, 3, 0);
            return 0;
        }
        if (!hgRefAdd(c, d))
            return 0;
        for (i = 0; i < c->count && c->entries[i].z < z; i++)
            ;
        HWGComposite_insertAt(c, i);
        c->entries[i].drawable = d;
        c->entries[i].z = z;
        d->refs++;
        if (d->flags & 1)
            HWGComposite_invalidate((HWGComposite *)d);
    }
    c->base.flags |= 8;
    return !found;
}

int HWGComposite_removeDrawable(HWGComposite *c, HWGDrawable *d)
{
    void *ctx = c->base.ctx;
    int r = 0;
    int i;

    if (d == 0) {
        hgError(ctx, 1, 0);
        return 0;
    }
    for (i = 0; i < c->count; i++) {
        if (c->entries[i].drawable == d) {
            if (!hgRefRemove(c, d))
                return 0;
            HWGComposite_removeAt(c, i);
            d->refs--;
            r = 1;
            break;
        }
    }
    c->base.flags |= 8;
    return r;
}

void HWGComposite_clearDrawables(HWGComposite *c)
{
    void *ctx = c->base.ctx;
    void **p;
    int i;
    int ok;

    if (c->count == 0)
        return;
    p = hgTempAlloc(ctx, c->count * sizeof(void *));
    for (i = 0; i < c->count; i++)
        p[i] = c->entries[i].drawable;
    ok = hgRefRemoveAll(c, p, c->count);
    hgTempFree(ctx, p);
    if (!ok) {
        hgOutOfMemory(ctx);
        return;
    }
    for (i = 0; i < c->count; i++)
        c->entries[i].drawable->refs--;
    c->count = 0;
    c->base.flags |= 8;
}

int HWGComposite_getNumDrawables(HWGComposite *c)
{
    return c->count;
}

void HWGComposite_getDrawableHandles(HWGComposite *c, HGJArray *a)
{
    void *ctx = c->base.ctx;
    int *p;
    int i;

    if (a == 0) {
        hgError(ctx, 1, 0);
        return;
    }
    p = hgjArrayIntsRW2(a, 0, c->count);
    for (i = 0; i < c->count; i++)
        p[i] = (int)c->entries[i].drawable;
    hgjArrayRelease(a);
}

void HWGComposite_setMask(HWGComposite *c, HWGDrawable *m)
{
    void *ctx = c->base.ctx;

    if (m != 0 && c->base.context != m->context) {
        hgError(ctx, 2, "Objects belong to different contexts");
        return;
    }
    if (!hgRefReplace(c, c->mask, m)) {
        hgOutOfMemory(ctx);
        return;
    }
    if (c->mask != 0)
        c->mask->refs--;
    if (m != 0)
        m->refs++;
    c->mask = m;
    c->base.flags |= 0x100;
}

void HWGComposite_render(HWGComposite *c, void *g)
{
    int i;

    for (i = c->count - 1; i >= 0; i--)
        hwgDrawableRender(c->entries[i].drawable, g);
}

static __inline__ int hwgDrawableTransformed(HWGDrawable *d)
{
    return d->scaleX != 1.0f || d->scaleY != 1.0f || d->rotation != 0.0f;
}

int HWGComposite_validate(HWGComposite *c)
{
    int changed = hwgHasFlag(c->base.flags, 8);
    int i;

    for (i = c->count - 1; i >= 0; i--) {
        changed |= hwgDrawableValidate(c->entries[i].drawable);
        if (hgHasError(c->base.ctx))
            return 0;
    }
    if (c->mask != 0) {
        if (hwgDrawableValidate(c->mask))
            c->base.flags |= 0x100;
        if (hgHasError(c->base.ctx))
            return 0;
    }
    hwgSetFlag(&c->base, 0x800, hwgHasFlag(c->base.flags, 0x10) || hwgDrawableTransformed(&c->base));
    hwgSetFlag(&c->base, 8, 0);
    return changed;
}
