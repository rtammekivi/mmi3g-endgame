/* asmtree-cflags: -gcc=2.95 -O2 */
struct bd_region {
    int pad0;
    unsigned base;
    unsigned size;
};

struct bd_cap {
    int pad0;
    int max;
};

struct bd_ent {
    int val;
    int info;
};

struct bd_table {
    int pad0;
    unsigned count;
    struct bd_cap *cap;
    struct bd_region *regions[4];
    struct bd_ent *ents;
};

struct bd_flags {
    int pad0;
    int pad4;
    int v8;
    int flags;
};

#define BD_TYPE(i) ((i) < 0 ? ((unsigned)(i) >> 24) & 127 : (i) != 0)

int FUN_08096380(struct bd_table *t, int idx, int type, int val, short w)
{
    if (!t || !(type & 127))
        return 22;
    if (idx >= t->cap->max)
        return 41;
    switch (idx) {
    case -1:
        t->count = 0;
        idx = 0;
        break;
    case -2:
        if (t->count >= t->cap->max)
            return 41;
        idx = t->count;
        break;
    default:
        if (idx < 0)
            return 22;
    }
    t->ents[idx].val = val;
    t->ents[idx].info = ((type & 127) << 24) | 0x80000000 | (unsigned short)w;
    if (idx >= t->count)
        t->count++;
    return 0;
}

int FUN_08096420(struct bd_table *t, int idx, int *type, int *val, short *w)
{
    if (!t || !type)
        return 22;
    if (idx < 0 || idx >= t->count)
        return 41;
    *type = BD_TYPE(t->ents[idx].info);
    if (val)
        *val = t->ents[idx].val;
    if (w)
        *w = *(short *)&t->ents[idx].info;
    return 0;
}

int FUN_080964a0(struct bd_table *t, unsigned idx, struct bd_region **region, unsigned *val, unsigned *len)
{
    unsigned v, l;
    int i;

    if (!t)
        return 22;
    if (idx >= t->count)
        return 41;
    if (BD_TYPE(t->ents[idx].info) != 1)
        return 22;
    v = t->ents[idx].val;
    l = t->ents[idx].info;
    if (region) {
        for (i = 0; i < 4; i++) {
            struct bd_region *r = t->regions[i];
            if (r && r->base <= v && v + l <= r->base + r->size)
                *region = r;
        }
    }
    if (val)
        *val = v;
    if (len)
        *len = l;
    return 0;
}

int FUN_08096540(struct bd_table *t, unsigned idx, int *type)
{
    if (!t || !type)
        return 22;
    if (idx >= t->count)
        return 41;
    *type = BD_TYPE(t->ents[idx].info);
    return 0;
}

int FUN_080965a0(struct bd_flags *o, int *done)
{
    if (*done)
        return 0;
    *done = 1;
    return o->v8;
}

int FUN_080965e0(struct bd_flags *o)
{
    if (o->flags & 1)
        return 0xfa8;
    o->flags |= 1;
    return 0;
}

int FUN_08096620(struct bd_flags *o)
{
    if (!(o->flags & 1))
        return 0xfa9;
    o->flags &= ~3;
    return 0;
}

int FUN_08096660(struct bd_flags *o, int *done)
{
    if (*done)
        return 0;
    *done = 1;
    return o->flags;
}

int FUN_080966a0(struct bd_flags *o)
{
    if (o->flags & 1)
        return 0xfad;
    o->flags |= 1;
    return 0;
}

int FUN_080966e0(struct bd_flags *o)
{
    if (!(o->flags & 1))
        return 0xfaf;
    o->flags &= ~1;
    return 0;
}
