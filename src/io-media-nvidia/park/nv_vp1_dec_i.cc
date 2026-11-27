/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 __udivsi3_i4=0x0804548c */
void hd_sleep(int n) __asm__("FUN_0824ba40");

struct hd_buf_desc {
    int f0;
    int flags;
    int pitch;
    int height;
    int f16;
};

struct hd_out {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int alloc(hd_buf_desc *d);
};

struct hd_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int handle();
};

struct hd_fmt {
    char pad[20];
    int field;
    int bottom;
};

struct hd_dims {
    int w;
    int frame;
    int h;
};

struct hd_ctx {
    char pad[0x578];
    int mbs;
    hd_dims d;
};

struct hd_slice {
    char pad[0x220];
    char sa[64];
    char sb[64];
    char pad2a0[0xcbc - 0x2a0];
    char ref[52];
    unsigned busy;
    unsigned flags;
    char padcf8[0xecc - 0xcf8];
    unsigned type;
    char paded0[0xf38 - 0xed0];
    short w;
    short pad3a;
    short h;
};

struct hd_hdr {
    unsigned char fl, type, a, b;
    short w, h;
};

struct hd_ring {
    int base, id, wr, avail, cnt, f20, f24, pos, size;
};

struct hd_cmd {
    virtual void v0();
    virtual void v1();
    virtual void pic(hd_slice *s, int n);
    virtual void v3();
    virtual void v4();
    virtual void seq(char *a, char *b, int n);
};

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct CNvH264PredVP1 : ddsp_i {
    virtual void key2();
    unsigned m4, m8;
    hd_ring ring[4];
    short *m156;
    unsigned char *m160;
    hd_slice *m164;
    void *m168;
    hd_out *m172;
    int m176, m180, m184;
    char pad188[0x25c - 188];
    int hist[5];
    hd_cmd *m270;

    ~CNvH264PredVP1();
    int v2();
    int open(hd_src *src, hd_ctx *ctx, int x, hd_fmt *fmt);
    void decode(int x, short *a, unsigned char *b, hd_slice *s);
    int get(int f, int a, int idx, unsigned char **p, int *n) __asm__("FUN_082515e0");
    void dec_i() __asm__("FUN_08250400");
    void dec_p() __asm__("FUN_08250600");
    void dec_b() __asm__("FUN_08250b80");
    void dec_b2() __asm__("FUN_08250fe0");
    void dec_x() __asm__("FUN_082517a0");
};

CNvH264PredVP1::~CNvH264PredVP1()
{
    delete (char *)m270;
    delete (char *)m168;
}

int CNvH264PredVP1::v2()
{
    return 0;
}

int CNvH264PredVP1::open(hd_src *src, hd_ctx *ctx, int x, hd_fmt *fmt)
{
    unsigned n = (ctx->d.w + 1) * (2 - ctx->d.frame);
    hd_buf_desc b;
    b.f0 = src->handle();
    int fl = fmt->field != 0;
    if (fmt->bottom)
        fl |= 2;
    if (ctx->d.h && !fmt->field)
        fl |= 4;
    b.flags = fl;
    b.pitch = (ctx->mbs << 4) + 16;
    b.height = (n / (unsigned)(fmt->field + 1)) << 4;
    b.f16 = 0;
    return m172->alloc(&b);
}

void CNvH264PredVP1::decode(int x, short *a, unsigned char *b, hd_slice *s)
{
    int ref = 1;
    m156 = a;
    m160 = b;
    m164 = s;
    switch (s->type) {
    case 0:
        dec_i();
        break;
    case 1:
        dec_p();
        break;
    case 2:
        if (!(*m156 & 16))
            dec_b();
        else
            dec_b2();
        break;
    case 3:
        if ((m4 & m164->busy) || (m8 & m164->busy)) {
            do
                hd_sleep(1);
            while ((m4 & m164->busy) || (m8 & m164->busy));
        }
        ref = 0;
        dec_x();
        break;
    }
    hist[2] = hist[1];
    hist[1] = hist[0];
    hist[0] = ref;
    hist[4] = hist[3];
    hist[3] = m160[6] != 0;
}

static inline int hd_failed(int r)
{
    return r < 0;
}

void CNvH264PredVP1::dec_i()
{
    unsigned char *p;
    int n;
    if (hd_failed(get(m184 ? ((m164->flags ^ 1) & 1) : 0, 1, 2, &p, &n)))
        return;
    unsigned char *c = p;
    c[0] = 0;
    if (hist[0])
        c[0] = 8;
    c[2] = 0;
    c[1] = 1;
    c[3] = 0;
    *(short *)(c + 4) = m164->w;
    *(short *)(c + 6) = m164->h;
    if (m184) {
        if (m164->flags & 1) {
            c[0] |= 32;
            if (hist[1] && hist[2])
                c[0] |= 64;
        } else if (hist[0] && hist[1])
            c[0] |= 64;
        if (m160[6])
            c[0] |= 16;
        if (hist[4])
            c[0] |= 0x80;
    }
    unsigned char fl = c[0];
    ring[2].cnt++;
    ring[2].wr += 8;
    ring[2].pos += 0x100;
    m270->pic(m164, n);
    if (hd_failed(get(m184 ? ((m164->flags ^ 1) & 1) : 0, 1, 3, &p, &n)))
        return;
    unsigned char *d = p;
    *d++ = fl | 2;
    *d++ = 1;
    *d++ = 0;
    *d++ = 0;
    *(short *)d = m164->w;
    d += 2;
    *(short *)d = m164->h;
    ring[3].cnt++;
    ring[3].wr += 8;
    ring[3].pos += 0x80;
    char *q = m164->sa;
    m270->seq(q, q + 64, n);
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV14CNvH264PredVP1, d_082bf9ac\n\t"
        ".global FUN_08250160\n\t"
        ".global FUN_082501a0\n\t"
        ".global FUN_082501e0\n\t"
        ".global FUN_08250240\n\t"
        ".global FUN_082502e0\n\t"
        ".set FUN_08250160, _ZN14CNvH264PredVP1D2Ev\n\t"
        ".set FUN_082501a0, _ZN14CNvH264PredVP1D1Ev\n\t"
        ".set FUN_082501e0, _ZN14CNvH264PredVP1D0Ev\n\t"
        ".set FUN_08250240, _ZN14CNvH264PredVP14openEP6hd_srcP6hd_ctxiP6hd_fmt\n\t"
        ".set FUN_082502e0, _ZN14CNvH264PredVP16decodeEiPsPhP8hd_slice");
