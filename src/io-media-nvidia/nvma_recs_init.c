/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_rec {
    int x0;
    float f4;
    float f8;
    float fc;
    unsigned char type;
    unsigned char on;
    char pad12[2];
    int x14;
    int x18;
    int x1c;
    int x20;
    int x24;
    int x28;
    int id;
    char pad30[8];
    int x38;
    char pad3c[0x98 - 0x3c];
    char data[0x198 - 0x98];
};

struct nvma_hdev {
    char pad0[0x414];
    unsigned char count;
    char pad415[3];
    struct nvma_rec recs[2];
};

struct nvma_rec_tmpl {
    unsigned char a;
    unsigned char b;
    const void *data;
};
extern const struct nvma_rec_tmpl nvma_rec_tmpls[2] __asm__("d_082c53a4");
extern const unsigned char nvma_rec_types[] __asm__("d_082c53b4");

void nvma_rec_update(struct nvma_rec *r) __asm__("FUN_08150b80");
int nvma_rec_probe(int cls, int *out) __asm__("FUN_0815d000");

static inline unsigned char rec_load(void *dst, const void *src)
{
    unsigned char ok = 0;
    if (__builtin_expect(src != 0, 0)) {
        memcpy(dst, src, 0x80);
        ok = 1;
    }
    return ok;
}
void nvma_recs_init(struct nvma_hdev *d) __asm__("FUN_08150340");
void nvma_recs_init(struct nvma_hdev *d)
{
    unsigned int i;
    unsigned int n = 2;
    d->count = 0;
    for (i = 0; i < n; i++) {
        struct nvma_rec *r = &d->recs[d->count];
        const struct nvma_rec_tmpl *t = &nvma_rec_tmpls[(unsigned char)i];
        unsigned int id = ((t->a & 15) << 4) | ((t->b & 1) << 3) | (i & 7);
        r->id = id;
        if ((id >> 4) > 3)
            continue;
        r->type = nvma_rec_types[id >> 4];
        r->on = 1;
        r->f4 = 1.0f;
        r->f8 = 1.0f;
        r->fc = 1.0f;
        if (r->type == 2) {
            int e;
            r->x14 = 1;
            r->x18 = 1;
            r->x1c = 2;
            r->x20 = 2;
            r->x38 = 0xc001;
            e = nvma_rec_probe(0xc001, &r->x24);
            r->x24 = 0;
            if (!e)
                continue;
        } else {
            if (rec_load(r->data, t->data))
                nvma_rec_update(r);
        }
        d->count++;
    }
}
