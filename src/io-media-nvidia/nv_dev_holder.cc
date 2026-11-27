/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct nv_dev {
    virtual void v0();
    virtual int release();
    virtual void v2();
    virtual void v3();
    virtual int open(int a, int b, int c);
    virtual int busy();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int bind(void *p);
    virtual int f11();
    virtual int f12();
    virtual int f13();
    virtual int f14();
};

struct nv_dev_holder {
    int a;
    int b;
    int c;
    int type;
    nv_dev *dev;
    char cb[4];
};

int nv_dev_create(int type, nv_dev **out) __asm__("FUN_0810e140");

int nv_dev_holder_f11(nv_dev_holder *h) __asm__("FUN_080deb20");
int nv_dev_holder_f11(nv_dev_holder *h)
{
    if (h->dev)
        return h->dev->f11();
    return 0;
}

int nv_dev_holder_f12(nv_dev_holder *h) __asm__("FUN_080deb60");
int nv_dev_holder_f12(nv_dev_holder *h)
{
    if (h->dev)
        return h->dev->f12();
    return 0;
}

int nv_dev_holder_f13(nv_dev_holder *h) __asm__("FUN_080deba0");
int nv_dev_holder_f13(nv_dev_holder *h)
{
    if (h->dev)
        return h->dev->f13();
    return 0;
}

int nv_dev_holder_f14(nv_dev_holder *h) __asm__("FUN_080debe0");
int nv_dev_holder_f14(nv_dev_holder *h)
{
    if (h->dev)
        return h->dev->f14();
    return 0;
}

int nv_dev_holder_set_type(nv_dev_holder *h, int type) __asm__("FUN_080dec20");
int nv_dev_holder_set_type(nv_dev_holder *h, int type)
{
    int r;
    if (h->dev) {
        if (type == h->type)
            goto ok;
        r = h->dev->busy();
        if (r)
            return r;
        h->dev->release();
        h->dev = 0;
    }
    r = nv_dev_create(type, &h->dev);
    if (r)
        return r;
    h->type = type;
    r = h->dev->open(h->a, h->b, h->c);
    if (r) {
        h->dev->release();
        h->dev = 0;
        return r;
    }
    {
        nv_dev *d = h->dev;
        d->bind(h->cb);
    }
ok:
    return 0;
}

void nv_dev_holder_trace_tcf(void) __asm__("FUN_080dece0");
void nv_dev_holder_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_dev_holder_mutex_tcf(void) __asm__("FUN_080ded20");
void nv_dev_holder_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}
