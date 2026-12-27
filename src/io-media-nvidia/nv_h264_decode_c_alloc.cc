/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_pic {
    void Start() __asm__("FUN_081e8fc0");
    int Stop() __asm__("FUN_081e8fe0");
};

struct gd_alloc {
    virtual int Alloc(int w, int h, unsigned char **base, unsigned *stride);
    virtual int Free(unsigned char *p);
};

struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual int Stop();
};

struct gd_ops {
    virtual void f0();
    virtual void f1();
    virtual int SetSize(int w, int h);
    virtual void f3();
    virtual int SetStride(unsigned stride, unsigned cstride);
};

struct gd_frame {
    unsigned char *y;
    unsigned char *cr;
    unsigned char *cb;
};

struct gd_dec {
    void *vt;
    gd_alloc *alloc;
    gd_sink *sink;
    char pad0c[0x544 - 12];
    gd_ops *ops;
    char pad548[0x1924 - 0x548];
    gd_frame frames[16];
    int w;
    int h;
    unsigned stride;
    unsigned cstride;
    char pad19f4[0x1c2c - 0x19f4];
    int busy;
    char pad1c30[0x1c3c - 0x1c30];
    gd_pic *pic;
};

int gd_alloc_pics(gd_dec *d, int w, int h) __asm__("FUN_081e6ac0");
void gd_reset_refs(gd_dec *d) __asm__("FUN_081e6bc0");

int gd_alloc_pics(gd_dec *d, int w, int h)
{
    if (d->w != w || d->h != h) {
        gd_reset_refs(d);
        int w16 = w << 4;
        int h16 = h << 4;
        for (int i = 0; i < 16; i++) {
            unsigned stride;
            unsigned char *base;
            if ((unsigned)d->alloc->Alloc(w16, h16, &base, &stride) >> 31)
                return 0;
            d->stride = stride;
            d->cstride = stride >> 1;
            gd_frame *f = &d->frames[i];
            f->y = base;
            f->cb = base + h16 * stride;
            f->cr = f->cb + ((unsigned)h16 >> 1) * (stride >> 1);
        }
        d->ops->SetStride(d->stride, d->cstride);
        d->w = w;
        d->h = h;
        d->ops->SetSize(w, h);
    }
    return 1;
}
