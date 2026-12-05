/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_pps {
    char pad0[0x14];
    int map_type;
    char pad18[0x80 - 0x18];
    int nmap;
    int *ids;
    int x88;
    int x8c;
    char pad90[0xa8 - 0x90];
    int xa8;
    char padac[0xb4 - 0xac];
    char scal[476 - 0xb4];
};

struct gd_slice {
    char pad0[0x14];
    int field;
    int bottom;
    char pad1c[3100 - 0x1c];
};

struct gd_sps {
    char pad0[0x584];
    int mbaff;
};

struct gd_info {
    int a;
    int b;
    void *c;
};

struct gd_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual int SetSlice(gd_info *i);
    virtual void f8();
    virtual int SetPic(gd_slice *s, int w);
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual int Index();
};

struct gd_ops {
    virtual void Start(gd_sink *s, gd_sps *sps, gd_pps *pps, gd_slice *sl);
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int Reset();
    virtual void f5();
    virtual void f6();
    virtual void Range(void *a, void *b);
    virtual int Mode(int mbaff, int field, int bottom);
};

struct gd_frame {
    unsigned char *y;
    unsigned char *cr;
    unsigned char *cb;
};

struct gd_st {
    void *pic;
    int used0;
    int used1;
    int busy(int m)
    {
        return (used0 | used1) & m;
    }
};

struct gd_member {
};

struct gd_dec {
    void *vt;
    int x4;
    gd_sink *sink;
    gd_member m;
    char pad0d[0x380 - 13];
    char scal[0x544 - 0x380];
    gd_ops *ops;
    char pad548[0x18e8 - 0x548];
    gd_sps *sps;
    gd_pps *pps;
    gd_slice *sl;
    int w;
    int w16;
    int w8;
    int h;
    int wh;
    int hc;
    int mbaff;
    int ph;
    int ph16;
    int ph8;
    int pwh;
    int mb;
    gd_frame frames[16];
    char pad19e4[0x19ec - 0x19e4];
    int lstride;
    int cstride;
    gd_frame cur;
    int ls;
    int cs;
    int flush;
    char pad1a0c[0x1c2c - 0x1a0c];
    int busy;
    unsigned char *y;
    int ystride;
    int structure;
    gd_st st;
    char pad1c48[0x1c5c - 0x1c48];
    void *b0;
    void *b1;
    int x1c64;
    void *b2;
};

void gd_dec_slice(gd_dec *d, gd_pps *pps, gd_slice *slice, void *b0, void *b1, void *b2) __asm__("FUN_081e6360");
void gd_set_pic(gd_member *m, int a, int field, int bottom, void *b0, void *b1, void *b2) __asm__("FUN_081e0780");
void gd_pps_lists(void *dst, void *src) __asm__("FUN_08259640");
int gd_msleep(int ms) __asm__("FUN_0824ba40");

void gd_dec_slice(gd_dec *d, gd_pps *pps, gd_slice *slice, void *b0, void *b1, void *b2)
{
    gd_info info;
    info.a = pps->x88;
    info.b = pps->x8c;
    info.c = b0;
    d->sink->SetSlice(&info);
    if (d->busy != 0)
        return;
    if (d->pps->ids != 0)
        delete[] d->pps->ids;
    *d->pps = *pps;
    if (d->pps->map_type == 6) {
        d->pps->ids = new int[d->pps->nmap + 1];
        for (int i = 0; i <= d->pps->nmap; i++)
            d->pps->ids[i] = pps->ids[i];
    } else {
        d->pps->ids = 0;
    }
    *d->sl = *slice;
    d->mbaff = d->sps->mbaff && !d->sl->field;
    int h = d->hc / (d->sl->field + 1);
    int h16 = h << 4;
    int h8 = h << 3;
    d->ph = h;
    d->ph16 = h16;
    d->ph8 = h8;
    d->pwh = d->w * h;
    int ws = d->w << 4;
    d->sink->SetPic(d->sl, ws);
    int idx = d->sink->Index();
    while (d->st.busy(1 << idx))
        gd_msleep(1);
    d->b0 = info.c;
    d->b2 = b2;
    d->b1 = b1;
    int ls = d->lstride;
    if (d->sl->field)
        ls += ls;
    d->ls = ls;
    int cs = d->cstride;
    if (d->sl->field)
        cs += cs;
    d->cs = cs;
    d->ops->Reset();
    d->ystride = d->lstride;
    unsigned char *y = d->frames[idx].y;
    d->y = y;
    int st = d->sl->field != 0;
    d->structure = st;
    if (d->sl->bottom) {
        d->structure = st + st;
        d->cur.y = y + (d->ls >> 1);
        d->cur.cr = d->frames[idx].cr + (d->cs >> 1);
        d->cur.cb = d->frames[idx].cb + (d->cs >> 1);
    } else {
        d->cur.y = y;
        d->cur.cr = d->frames[idx].cr;
        d->cur.cb = d->frames[idx].cb;
    }
    if (d->mbaff)
        d->structure = 3;
    d->ops->Mode(d->mbaff != 0, d->sl->field != 0, d->sl->bottom != 0);
    if (d->flush) {
        d->ops->Start(d->sink, d->sps, d->pps, d->sl);
        d->ops->Range(d->y, d->y + d->ph16 * d->ls);
    }
    gd_set_pic(&d->m, d->pps->xa8, d->sl->field, d->sl->bottom, info.c, b1, b2);
    gd_pps_lists(d->scal, d->pps->scal);
}
