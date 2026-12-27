/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hd_slice {
    char pad[0x220];
    char sa[64];
    char sb[64];
    char pad2a0[0xcf4 - 0x2a0];
    unsigned flags;
    char padcf8[0xf38 - 0xcf8];
    int w;
    int h;
};

struct hd_hdr {
    unsigned char fl;
    unsigned char type;
    unsigned char a;
    unsigned char b;
    short w;
    short h;
};

struct hd_ring {
    int base;
    int id;
    int wr;
    int avail;
    int cnt;
    int f20;
    int f24;
    int pos;
    int size;
};

struct hd_cmd {
    virtual void v0();
    virtual void v1();
    virtual void pic(hd_slice *s, int n);
    virtual void v3();
    virtual void v4();
    virtual void seq(char *a, char *b, int n);
};

struct CNvH264PredVP1 {
    char pad0[12];
    hd_ring ring[4];
    short *m156;
    unsigned char *m160;
    hd_slice *m164;
    void *m168;
    void *m172;
    int m176;
    int m180;
    int m184;
    char pad188[0x25c - 188];
    int hist[5];
    hd_cmd *m270;
    int get(int f, int a, int idx, unsigned char **p, int *n) __asm__("FUN_082515e0");
    void dec_i() __asm__("FUN_08250400");
};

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
    ((hd_hdr *)c)->type = 1;
    ((hd_hdr *)c)->a = 0;
    ((hd_hdr *)c)->b = 0;
    ((hd_hdr *)c)->w = m164->w;
    ((hd_hdr *)c)->h = m164->h;
    if (m184) {
        if (m164->flags & 1) {
            c[0] |= 32;
            if (hist[1] && hist[2])
                c[0] |= 64;
        } else if (hist[0] && hist[1]) {
            c[0] |= 64;
        }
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
    c = p;
    *c++ = fl | 2;
    *c++ = 1;
    *c++ = 0;
    *c++ = 0;
    *(short *)c = m164->w;
    c += 2;
    *(short *)c = m164->h;
    ring[3].cnt++;
    ring[3].wr += 8;
    ring[3].pos += 0x80;
    char *q = m164->sa;
    m270->seq(q, q + 64, n);
}
