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
    virtual int Reset();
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

void gd_stop_thunk(gd_dec *d) __asm__("thunk_FUN_081e6a60");
void gd_start(gd_dec *d) __asm__("FUN_081e6a20");
void gd_stop(gd_dec *d) __asm__("FUN_081e6a60");

void gd_stop_thunk(gd_dec *d)
{
    gd_stop(d);
}

void gd_start(gd_dec *d)
{
    d->busy = 1;
    if (d->pic)
        d->pic->Start();
}

void gd_stop(gd_dec *d)
{
    if (d->pic)
        d->pic->Stop();
    d->sink->Stop();
    d->busy = 0;
}
