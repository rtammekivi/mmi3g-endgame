/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct df_job {
    int x0;
    int pic;
    int structure;
    int y0;
    int y1;
    int w;
    int h;
    int stride;
    unsigned char *base;
    int zero;
    int coff;
    int voff;
    int handle;
    unsigned int bytes;
    unsigned char *buf;
};

struct df_queue {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int Begin();
    virtual int Get(int *handle, unsigned char **buf, unsigned int *size);
    virtual int v12();
    virtual int Put(df_job *j);
    virtual int End(int pic);
};

struct df_out {
    virtual int v0();
    virtual int Done(int pic, int structure);
};

struct df_sig {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int Signal(int which);
};

struct df_sub {
    df_queue *q;
    df_out *out;
    df_sig *sig;
    int x12;
    int mbw;
    int sig0;
    int sig1;
    int field;
    unsigned int stride;
    unsigned int cstride;
    int sw;
    int filter;
};

struct df_dblk {
    void *vt;
    char pad4[64 - 4];
    df_sub sub;
    char pad112[0xb4 - 112];
    unsigned char l[72];
    unsigned char c[64];
    unsigned char ml[96];
    unsigned char mc[104];
};

void df_bs_mb(df_dblk *d, int mb) __asm__("FUN_081e9ca0");
void df_bs_mbaff(df_dblk *d, int mb) __asm__("FUN_081eb1a0");
void df_filter_mb(df_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, void *l, void *c)
    __asm__("FUN_081ecee0");
void df_filter_mbaff(df_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, void *l, void *c)
    __asm__("FUN_081ed680");

void df_frame(df_dblk *d, int pic, int sig0, int sig1, int field, int structure, int mbw, unsigned int mbh,
              unsigned int stride, unsigned char *base) __asm__("FUN_081e9140");
void df_frame(df_dblk *d, int pic, int sig0, int sig1, int field, int structure, int mbw, unsigned int mbh,
              unsigned int stride, unsigned char *base)
{
    __asm__ ("" : "+r" (d));
    df_sub *s = &d->sub;
    int mb = 0;
    s->field = field;
    s->mbw = mbw;
    s->sig0 = sig0;
    s->sig1 = sig1;
    if (s->sw) {
        unsigned int p[3];
        { __typeof__(s->stride) *pbv0_ = &(s->stride); *pbv0_ = stride; }
        s->cstride = stride >> 1;
        if (structure == 1 || structure == 2) {
            s->stride = stride * 2;
            s->cstride = (stride >> 1) * 2;
        }
        p[0] = (unsigned int)base;
        p[1] = s->stride * (mbh << 4);
        p[1] += p[0];
        p[2] = s->cstride * ((mbh << 4) >> 1);
        p[2] += p[1];
        if (structure == 2) {
            p[0] += s->stride >> 1;
            p[2] += s->cstride >> 1;
            p[1] += s->cstride >> 1;
        }
        if (structure == 3) {
            for (unsigned int r = 0; r < mbh >> 1; r++) {
                unsigned char *y = (unsigned char *)p[0];
                unsigned char *u = (unsigned char *)p[2];
                unsigned char *v = (unsigned char *)p[1];
                for (int x = 0; x < s->mbw; x++) {
                    void *l = d->ml;
                    void *c = d->mc;
                    df_bs_mbaff(d, mb++);
                    if (s->filter)
                        { df_filter_mbaff(d, y, u, v, l, c); }
                    df_bs_mbaff(d, mb++);
                    unsigned char *y2, *u2, *v2;
                    if (((unsigned char *)l)[4] & 32) {
                        *(volatile __typeof__(y2) *)&y2 = y + s->stride;
                        u2 = u + s->cstride;
                        v2 = v + s->cstride;
                    } else {
                        y2 = y + (s->stride << 4);
                        u2 = u + (s->cstride << 3);
                        v2 = v + (s->cstride << 3);
                    }
                    if (s->filter)
                        { df_filter_mbaff(d, y2, u2, v2, l, c); }
                    y += 16;
                    u += 8;
                    v += 8;
                }
                p[2] += s->cstride << 4;
                p[0] += s->stride << 5;
                p[1] += s->cstride << 4;
            }
        } else {
            for (unsigned int r = 0; r < mbh; r++) {
                unsigned char *y = (unsigned char *)p[0];
                unsigned char *u = (unsigned char *)p[2];
                unsigned char *v = (unsigned char *)p[1];
                for (int x = 0; x < s->mbw; x++) {
                    void *l = d->l;
                    void *c = d->c;
                    df_bs_mb(d, mb++);
                    if (s->filter)
                        { df_filter_mb(d, y, u, v, l, c); }
                    y += 16;
                    u += 8;
                    v += 8;
                }
                p[0] += s->stride << 4;
                p[2] += s->cstride << 3;
                p[1] += s->cstride << 3;
            }
        }
        s->out->Done(pic, structure);
    } else {
        df_job j;
        int handle;
        unsigned char *buf;
        unsigned int size;
        int step;
        s->q->Begin();
        j.x0 = mb;
        j.pic = pic;
        j.structure = structure;
        j.base = base;
        step = 16;
        j.w = mbw << 4;
        j.stride = stride;
        j.h = mbh << 4;
        if (structure == 1 || structure == 2) {
            step = 32;
            j.h = (mbh << 4) * 2;
        }
        j.zero = 0;
        j.coff = stride * j.h;
        j.voff = j.coff + (stride >> 1) * (j.h >> 1);
        unsigned int row = 0;
        unsigned int end;
        if (structure == 3) {
            unsigned int per = mbw * 200;
            for (; row < mbh; row = end) {
                s->q->Get(&handle, &buf, &size);
                j.handle = handle;
                unsigned int n = size / per;
                if (n > 2)
                    { n &= ~1; }
                end = row + n;
                j.buf = buf;
                if (end > mbh)
                    { end = mbh; }
                j.y0 = row * step;
                j.y1 = end * step;
                unsigned int k = mbw * n;
                j.bytes = k * 200;
                unsigned char *lp = buf;
                unsigned char *cp = buf + k * 96;
                for (unsigned int i = 0; i < k; i++) {
                    df_bs_mbaff(d, mb++);
                    memcpy(lp, d->ml, 96);
                    lp += 96;
                    memcpy(cp, d->mc, 104);
                    cp += 104;
                }
                s->q->Put(&j);
            }
        } else {
            unsigned int per = mbw * 136;
            for (; row < mbh; row = end) {
                s->q->Get(&handle, &buf, &size);
                j.handle = handle;
                end = row + size / per;
                j.buf = buf;
                if (end > mbh)
                    { end = mbh; }
                j.y0 = row * step;
                j.y1 = end * step;
                unsigned int k = mbw * (size / per);
                j.bytes = k * 136;
                unsigned char *lp = buf;
                unsigned char *cp = buf + k * 72;
                for (unsigned int i = 0; i < k; i++) {
                    df_bs_mb(d, mb++);
                    memcpy(lp, d->l, 72);
                    lp += 72;
                    memcpy(cp, d->c, 64);
                    cp += 64;
                }
                s->q->Put(&j);
            }
        }
        s->q->End(pic);
    }
    if (s->sig0) {
        s->sig->Signal(0);
        s->sig0 = 0;
    }
    if (s->sig1) {
        s->sig->Signal(1);
        s->sig1 = 0;
    }
}
