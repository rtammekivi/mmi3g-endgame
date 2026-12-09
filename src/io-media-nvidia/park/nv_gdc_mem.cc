/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct he_mem_req {
    int idx;
    unsigned used2;
    void *buf;
    int handle;
    unsigned used;
    void *buf2;
    int handle2;
    unsigned long used2x2;
    int pad[10];
};

struct he_mem {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int Alloc(int *handle, void **buf, unsigned *size);
    virtual int Free(int handle);
    virtual int Alloc2(int *handle, void **buf, unsigned *size);
    virtual int Free2(int handle);
    virtual int Submit(he_mem_req *req);
};

struct he_slot {
    void *buf;
    int handle;
    unsigned used;
    unsigned size;
    unsigned used2;
    void *buf2;
    int handle2;
    unsigned used2h;
    unsigned size2;
};

struct he_gdc {
    void *vt;
    int f4;
    int f8;
    he_slot slot[4];
    he_mem *mem;
};

int he_gdc_mem_flush4(he_gdc *g) __asm__("FUN_082552c0");
int he_gdc_mem_flush2(he_gdc *g) __asm__("FUN_08255360");
int he_gdc_mem_get(he_gdc *g, int n, int idx, unsigned char **out, unsigned char **out2) __asm__("FUN_08255400");

int he_gdc_mem_flush4(he_gdc *g)
{
    for (int i = 0; i < 4; i++) {
        he_slot *s = &g->slot[i];
        if (s->size && s->used2) {
            he_mem_req req;
            req.idx = i;
            req.used2 = s->used2;
            req.buf = s->buf;
            req.handle = s->handle;
            req.used = s->used;
            req.buf2 = s->buf2;
            req.handle2 = s->handle2;
            req.used2x2 = s->used2h * 2;
            g->mem->Submit(&req);
            g->mem->Free(s->handle);
            g->mem->Free2(s->handle2);
            s->size = 0;
        }
    }
    return 0;
}

int he_gdc_mem_flush2(he_gdc *g)
{
    for (int i = 0; i < 2; i++) {
        he_slot *s = &g->slot[i];
        if (s->size && s->used2) {
            he_mem_req req;
            req.idx = i;
            req.used2 = s->used2;
            req.buf = s->buf;
            req.handle = s->handle;
            req.used = s->used;
            req.buf2 = s->buf2;
            req.handle2 = s->handle2;
            req.used2x2 = s->used2h * 2;
            g->mem->Submit(&req);
            g->mem->Free(s->handle);
            g->mem->Free2(s->handle2);
            s->size = 0;
        }
    }
    return 0;
}

static inline int he_ok(int r)
{
    return r >= 0;
}

int he_gdc_mem_get(he_gdc *g, int n, int idx, unsigned char **out, unsigned char **out2)
{
    he_slot *s = &g->slot[idx];
    int r = 0;
    unsigned size = s->size;
    if (size) {
        if (s->used + n * 36 > size || s->used2h * 2 + 0x200 > s->size2) {
            if (idx > 1)
                he_gdc_mem_flush2(g);
            he_mem_req req;
            req.used2x2 = s->used2h * 2;
            req.used2 = s->used2;
            req.buf2 = s->buf2;
            req.handle = s->handle;
            req.used = s->used;
            req.idx = idx;
            req.buf = s->buf;
            req.handle2 = s->handle2;
            g->mem->Submit(&req);
            g->mem->Free(s->handle);
            size = 0;
            g->mem->Free2(s->handle2);
            s->size = 0;
        }
    }
    if (!size) {
        r = g->mem->Alloc(&s->handle, &s->buf, &s->size);
        s->used2 = size;
        s->used = size;
        if (he_ok(r)) {
            void *b;
            r = g->mem->Alloc2(&s->handle2, &b, &s->size2);
            s->buf2 = b;
            s->used2h = 0;
            if ((unsigned)r >> 31) {
                g->mem->Free(s->handle);
                s->size = 0;
                s->buf = 0;
            }
        }
    }
    if (he_ok(r)) {
        *out = (unsigned char *)s->buf + s->used;
        *out2 = (unsigned char *)s->buf2 + s->used2h * 2;
        return 0;
    }
    *out = 0;
    *out2 = 0;
    return 0x8000000a;
}
