/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvEncCfg {
    int a;
    int b;
    int c;
    int d;
};

struct NvEncDev {
    virtual void D0() = 0;
    virtual void D1() = 0;
    virtual void D2() = 0;
    virtual void D3() = 0;
    virtual void D4() = 0;
    virtual void D5() = 0;
    virtual void D6() = 0;
    virtual void D7() = 0;
    virtual void D8() = 0;
    virtual void D9() = 0;
    virtual void D10() = 0;
    virtual void D11() = 0;
    virtual void D12() = 0;
    virtual void D13() = 0;
    virtual void D14() = 0;
    virtual void D15() = 0;
    virtual int close() = 0;
    virtual int stop() = 0;
    virtual int f18() = 0;
    virtual void D19() = 0;
    virtual void D20() = 0;
    virtual int write(void *b) = 0;
};

struct NvEncBase {
    virtual void B0() = 0;
    virtual int release() = 0;
    virtual void B2() = 0;
    virtual void B3() = 0;
    virtual int open(int x, int y) = 0;
    virtual int start(void *cfg) = 0;
    virtual void B6() = 0;
    virtual int config(NvEncCfg *c) = 0;
    int x4;
};

struct NvEncObj : NvEncBase, NvEncDev {
};

struct NvEncA {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
    int x24;
    int x28;
};

struct NvEncB {
    int x0;
    int x4;
    int x8;
    int x12;
};

struct NvEncC {
    int x0;
};

struct NvEncD {
};

struct NvEncHdr {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
};

void nv_enc_a_init(NvEncA *a) __asm__("FUN_080e0300");
void nv_enc_b_init(NvEncB *b) __asm__("FUN_080e0340");
void nv_enc_c_init(NvEncC *c) __asm__("FUN_080e0380");
void nv_enc_d_init(NvEncD *d) __asm__("FUN_080e03c0");

struct NvEncSet {
    NvEncHdr h;
    NvEncA a;
    NvEncB b;
    NvEncC c;
    NvEncD d;
};

void nv_enc_set_init(NvEncSet *s) __asm__("FUN_080e0220");
void nv_enc_set_init(NvEncSet *s)
{
    s->h.x0 = 0;
    s->h.x4 = 0;
    s->h.x8 = 0;
    s->h.x12 = 2;
    s->h.x16 = 48000;
    s->h.x20 = 16;
    nv_enc_a_init(&s->a);
    nv_enc_b_init(&s->b);
    nv_enc_c_init(&s->c);
    nv_enc_d_init(&s->d);
}

void nv_enc_set_init2(NvEncSet *s) __asm__("FUN_080e0280");
void nv_enc_set_init2(NvEncSet *s)
{
    s->h.x0 = 0;
    s->h.x4 = 0;
    s->h.x8 = 0;
    s->h.x12 = 2;
    s->h.x16 = 48000;
    s->h.x20 = 16;
    nv_enc_a_init(&s->a);
    nv_enc_b_init(&s->b);
    nv_enc_c_init(&s->c);
    nv_enc_d_init(&s->d);
}

void nv_enc_a_init2(NvEncA *a) __asm__("FUN_080e02e0");
void nv_enc_a_init2(NvEncA *a)
{
    a->x0 = 0;
    a->x4 = 0;
    a->x8 = 0;
    a->x12 = 0;
    a->x16 = 0;
    a->x20 = 0;
    a->x24 = 0;
    a->x28 = 0;
}

void nv_enc_a_init(NvEncA *a)
{
    a->x0 = 0;
    a->x4 = 0;
    a->x8 = 0;
    a->x12 = 0;
    a->x16 = 0;
    a->x20 = 0;
    a->x24 = 0;
    a->x28 = 0;
}

void nv_enc_b_init2(NvEncB *b) __asm__("FUN_080e0320");
void nv_enc_b_init2(NvEncB *b)
{
    b->x0 = 0;
    b->x4 = 0;
    b->x8 = 0;
    b->x12 = 0;
}

void nv_enc_b_init(NvEncB *b)
{
    b->x0 = 0;
    b->x4 = 0;
    b->x8 = 0;
    b->x12 = 0;
}

void nv_enc_c_init2(NvEncC *c) __asm__("FUN_080e0360");
void nv_enc_c_init2(NvEncC *c)
{
    c->x0 = 0;
}

void nv_enc_c_init(NvEncC *c)
{
    c->x0 = 0;
}

void nv_enc_d_init2(NvEncD *d) __asm__("FUN_080e03a0");
void nv_enc_d_init2(NvEncD *d)
{
}

void nv_enc_d_init(NvEncD *d)
{
}

struct NvEnc {
    int x0;
    int x4;
    int fmt;
    NvEncObj *obj;
    NvEncCfg cfg;
    long long pos;
};

void nv_enc_init2(NvEnc *e) __asm__("FUN_080e03e0");
void nv_enc_init2(NvEnc *e)
{
    e->obj = 0;
    NvEncCfg *c = &e->cfg;
    c->a = 0;
    c->b = 0;
    c->c = 0;
    c->d = 0;
}

void nv_enc_init(NvEnc *e) __asm__("FUN_080e0400");
void nv_enc_init(NvEnc *e)
{
    e->obj = 0;
    NvEncCfg *c = &e->cfg;
    c->a = 0;
    c->b = 0;
    c->c = 0;
    c->d = 0;
}

void nv_enc_fini(NvEnc *e) __asm__("FUN_080e0420");
void nv_enc_fini(NvEnc *e)
{
    if (e->obj) {
        e->obj->release();
        e->obj = 0;
    }
}

void nv_enc_fini2(NvEnc *e) __asm__("FUN_080e0460");
void nv_enc_fini2(NvEnc *e)
{
    if (e->obj) {
        e->obj->release();
        e->obj = 0;
    }
}

int nv_enc_set(NvEnc *e, int a, int b) __asm__("FUN_080e04a0");
int nv_enc_set(NvEnc *e, int a, int b)
{
    e->x0 = a;
    e->x4 = b;
    return 0;
}

int nv_enc_close(NvEnc *e) __asm__("FUN_080e04c0");
int nv_enc_close(NvEnc *e)
{
    if (!e->obj)
        return 0;
    int r = e->obj->close();
    if (r)
        return r;
    e->obj->release();
    e->obj = 0;
    return 0;
}

int nv_enc_stop(NvEnc *e) __asm__("FUN_080e0520");
int nv_enc_stop(NvEnc *e)
{
    if (!e->obj)
        return 0;
    return e->obj->stop();
}

int nv_enc_f18(NvEnc *e) __asm__("FUN_080e0560");
int nv_enc_f18(NvEnc *e)
{
    if (!e->obj)
        return 0;
    return e->obj->f18();
}

int nv_enc_write(NvEnc *e, void *b) __asm__("FUN_080e05a0");
int nv_enc_write(NvEnc *e, void *b)
{
    if (!e->obj)
        return 0;
    return e->obj->write(b);
}

int nv_enc_config(NvEnc *e, NvEncCfg *c) __asm__("FUN_080e05e0");
int nv_enc_config(NvEnc *e, NvEncCfg *c)
{
    e->cfg = *c;
    if (!e->obj)
        return 0;
    return e->obj->config(c);
}

int nv_enc_open(NvEnc *e, int fmt) __asm__("FUN_080e0680");

int nv_enc_start(NvEnc *e, int *cfg) __asm__("FUN_080e0620");
int nv_enc_start(NvEnc *e, int *cfg)
{
    e->pos = 0;
    int r = nv_enc_open(e, *cfg);
    if (__builtin_expect(r < 0, 1))
        return r;
    return e->obj->start(cfg);
}

int nv_enc_create(int fmt, NvEncObj **o) __asm__("FUN_08113760");

int nv_enc_open(NvEnc *e, int fmt)
{
    if (e->obj) {
        if (fmt == e->fmt)
            goto ok;
        int r = e->obj->close();
        if (r)
            return r;
        e->obj->release();
        e->obj = 0;
    }
    {
        int r = nv_enc_create(fmt, &e->obj);
        if (r)
            return r;
        e->fmt = fmt;
        e->obj->config(&e->cfg);
        r = e->obj->open(e->x0, e->x4);
        if (r) {
            e->obj->release();
            e->obj = 0;
            return r;
        }
    }
ok:
    return 0;
}
