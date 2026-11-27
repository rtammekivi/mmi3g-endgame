/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: calloc=0x08045510 free=0x08045e64 AoGetInterface=0x08045c84 */
void *calloc(unsigned n, unsigned sz);
void free(void *p);
void *AoGetInterface(void *aoi, const char *name, int version, int x);

extern const char s_reader[] __asm__("s_082a4af8");
extern const char s_maker[] __asm__("s_082a4b08");

struct mlp_filter {
    int pad0[5];
    void *aoi;
};

struct mlp_buf {
    int pad0[13];
    struct mlp_filter *filter;
};

struct mlp_chan {
    char pad0[12];
    unsigned flags;
    char pad1[0x470 - 16];
    struct mlp_filter *filter;
    int pad2;
    struct mlp_buf *buf;
};

struct mlp_reader {
    int (*mode)(void *a, unsigned n);
    int (*put)(void *a, void *b);
};

struct mlp_maker {
    int (*get)(void *a, void *b, int c);
};

struct mlp_item {
    int w[6];
};

struct mlp_pool;

struct mlp_ent {
    struct mlp_pool *pool;
    int size;
    int used;
    int pad;
    struct mlp_item *data;
};

struct mlp_pool {
    int count;
    int size;
    int idx;
    struct mlp_filter *filter;
    struct mlp_chan *ch;
    struct mlp_reader *reader;
    struct mlp_maker *maker;
    struct mlp_item *data;
    struct mlp_ent *ents;
};

int FUN_08095e00(struct mlp_pool *p, int x) __asm__("FUN_08095e00");

int FUN_08095b40(struct mlp_pool **out, struct mlp_chan *ch, int count, int size)
{
    struct mlp_pool *p;
    int i, k;

    if (!out || !ch || !ch->buf)
        return 22;
    if (count <= 0 || size <= 0)
        return 37;
    if (!(ch->flags & 16) || !ch->buf->filter)
        return 0xfa1;
    p = calloc(1, sizeof(*p));
    if (!p)
        return 12;
    p->count = count;
    p->size = size;
    p->idx = 0;
    p->ents = calloc(count, sizeof(struct mlp_ent));
    if (!p->ents) {
        free(p);
        return 12;
    }
    p->data = calloc(count * size, sizeof(struct mlp_item));
    if (!p->data) {
        free(p->ents);
        free(p);
        return 12;
    }
    for (i = 0, k = 0; i < count; i++, k += size) {
        p->ents[i].pool = p;
        p->ents[i].data = &p->data[k];
        p->ents[i].size = size;
        p->ents[i].used = 0;
    }
    p->filter = ch->buf->filter;
    p->ch = ch;
    p->reader = AoGetInterface(p->filter->aoi, s_reader, 100, 0);
    if (!p->reader) {
        free(p->ents);
        free(p->data);
        free(p);
        return 0xfba;
    }
    p->maker = AoGetInterface(p->ch->filter->aoi, s_maker, 100, 0);
    if (!p->maker) {
        free(p->ents);
        free(p->data);
        free(p);
        return 0xfbb;
    }
    *out = p;
    return 0;
}

int FUN_08095d20(struct mlp_pool *p)
{
    if (!p)
        return 22;
    free(p->ents);
    free(p->data);
    free(p);
    return 0;
}

int FUN_08095d80(struct mlp_pool *p, struct mlp_ent **e)
{
    if (!p || !p->ents || !p->data || !p->filter || !p->ch || !p->reader || !p->maker)
        return 22;
    p->ents[p->idx].size = p->size;
    p->ents[p->idx].used = 0;
    *e = &p->ents[p->idx];
    if (++p->idx >= p->count)
        p->idx = 0;
    return 0;
}

int FUN_08095e00(struct mlp_pool *p, int x)
{
    void *item;
    int r;

    if (!p || !p->ents || !p->data || !p->filter || !p->ch || !p->reader || !p->maker)
        return 22;
    r = p->maker->get(p->ch, &item, x);
    if (r)
        return r;
    return p->reader->put(p->filter, item);
}

int FUN_08095e80(struct mlp_pool *p, unsigned n)
{
    int r;

    if (!p || !p->ents || !p->data || !p->filter || !p->ch || !p->reader || !p->maker)
        return 22;
    if (n <= 1) {
        r = FUN_08095e00(p, 0);
        if (!r)
            r = p->reader->mode(p->filter, n);
    } else
        r = 22;
    return r;
}
