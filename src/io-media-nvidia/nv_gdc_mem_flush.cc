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

int he_gdc_mem_flush4(he_gdc *g)
{
    for (int i = 0; i < 4; i++) {
        he_slot *s = &g->slot[i];
        if (s->size && s->used2) {
            he_mem_req req;
            req.buf = s->buf;
            req.buf2 = s->buf2;
            req.idx = i;
            req.used2 = s->used2;
            req.handle = s->handle;
            req.used = s->used;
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
            req.buf = s->buf;
            req.buf2 = s->buf2;
            req.idx = i;
            req.used2 = s->used2;
            req.handle = s->handle;
            req.used = s->used;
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
