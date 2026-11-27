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
    int tp;

    if (!t)
        return 22;
    tp = type & 127;
    if (!tp)
        return 22;
    type = tp;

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
    t->ents[idx].info = (type << 24) | 0x80000000 | (unsigned short)w;
    if (idx >= t->count)
        t->count++;
    return 0;
}
