/* asmtree-cflags: -gcc=q3.3 -O2 -frename-registers -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 strlen=0x08045d20 */
typedef unsigned int size_t;
extern "C" void *memset(void *s, int c, size_t n);
extern "C" size_t strlen(const char *s);

struct fz_vlc {
    unsigned char val;
    unsigned char len;
};


struct fz_cmb {
    char pad0[44];
    short x44;
    short x46;
};

struct fz_cmbx {
    char pad0[12];
    int x12;
    unsigned char x16[8];
    unsigned char x24[16];
    char pad1[112 - 40];
};

struct fz_cstate {
    void *sink;
    int pend0;
    short *flags;
    int pend1;
    fz_cmb *mb;
    int pend2;
    int x18;
    int x1c;
    int x20;
    int x24;
    fz_cmbx *cur;
};

struct fz_cctx {
    char pad0[64];
    fz_cstate st;
    fz_vlc rb[7][8];
    fz_vlc tz[15][512];
    fz_vlc tzc[3][8];
    fz_vlc ct0a[512];
    fz_vlc ct0b[512];
    fz_vlc ct1a[256];
    fz_vlc ct1b[256];
    fz_vlc ct2a[128];
    fz_vlc ct2b[64];
    fz_vlc ctca[64];
    fz_vlc ctcb[8];
    char pad1[0x4ef8 - 0x4b1c];
    fz_cmbx *mbs;
    char pad2[0x6c70 - 0x4ef8 - 4];
    int x6c70;
    char pad3[0x6c84 - 0x6c70 - 4];
    int cur_idx;

#define FZ_SET1(t) \
    void set_##t(unsigned k, int v, int l) \
    { \
        t[k].val = v; \
        t[k].len = l; \
    }
#define FZ_SET2(t) \
    void set_##t(int j, unsigned k, int v, int l) \
    { \
        t[j][k].val = v; \
        t[j][k].len = l; \
    }
    FZ_SET1(ct0a)
    FZ_SET1(ct0b)
    FZ_SET1(ct1a)
    FZ_SET1(ct1b)
    FZ_SET1(ct2a)
    FZ_SET1(ct2b)
    FZ_SET1(ctca)
    FZ_SET1(ctcb)
    FZ_SET2(tz)
    FZ_SET2(tzc)
    FZ_SET2(rb)
};

extern const char *const fz_ct_codes[68][3] __asm__("d_08377ad0");
extern const char *const fz_ctc_codes[20] __asm__("d_08377e00");
extern const char *const fz_tz_codes[16][15] __asm__("d_08377e50");
extern const char *const fz_tzc_codes[4][3] __asm__("d_08378210");
extern const char *const fz_rb_codes[7][7] __asm__("d_08378240");

struct fz_cparser {
    char pad0[68];
    fz_cctx ctx;

    void BuildCoeffToken() __asm__("FUN_081d5b60");
    void BuildTotalZeros() __asm__("FUN_081d5ec0");
    void BuildRunBefore() __asm__("FUN_081d6020");
};

static inline int fz_bits(const char *s)
{
    int v = 0;
    while (*s) {
        v = v * 2 | (*s & 1);
        s++;
    }
    return v;
}

void fz_cparser::BuildCoeffToken()
{
    memset(ctx.ct0a, 0, sizeof(ctx.ct0a));
    memset(ctx.ct0b, 0, sizeof(ctx.ct0b));
    memset(ctx.ct1a, 0, sizeof(ctx.ct1a));
    memset(ctx.ct1b, 0, sizeof(ctx.ct1b));
    memset(ctx.ct2a, 0, sizeof(ctx.ct2a));
    memset(ctx.ct2b, 0, sizeof(ctx.ct2b));
    memset(ctx.ctca, 0, sizeof(ctx.ctca));
    memset(ctx.ctcb, 0, sizeof(ctx.ctcb));
    for (int i = 0; i < 68; i++) {
        unsigned code = fz_bits(fz_ct_codes[i][0]);
        int len = strlen(fz_ct_codes[i][0]);
        if (len) {
            if (len <= 9) {
                unsigned k = code << (9 - len), end = k + (1 << (9 - len));
                for (; k < end; k++)
                    ctx.set_ct0a(k, i, len);
            } else {
                unsigned k = code << (16 - len), end = k + (1 << (16 - len));
                for (; k < end; k++)
                    ctx.set_ct0b(k, i, len);
            }
        }
        code = fz_bits(fz_ct_codes[i][1]);
        len = strlen(fz_ct_codes[i][1]);
        if (len) {
            if (len <= 8) {
                unsigned k = code << (8 - len), end = k + (1 << (8 - len));
                for (; k < end; k++)
                    ctx.set_ct1a(k, i, len);
            } else {
                unsigned k = code << (14 - len), end = k + (1 << (14 - len));
                for (; k < end; k++)
                    ctx.set_ct1b(k, i, len);
            }
        }
        code = fz_bits(fz_ct_codes[i][2]);
        len = strlen(fz_ct_codes[i][2]);
        if (len) {
            if (len <= 7) {
                unsigned k = code << (7 - len), end = k + (1 << (7 - len));
                for (; k < end; k++)
                    ctx.set_ct2a(k, i, len);
            } else {
                unsigned k = code << (10 - len), end = k + (1 << (10 - len));
                for (; k < end; k++)
                    ctx.set_ct2b(k, i, len);
            }
        }
    }
    const char *const *p = fz_ctc_codes;
    for (int i = 0; i < 20; i++, p++) {
        unsigned code = fz_bits(*p);
        int len = strlen(*p);
        if (len) {
            if (len <= 6) {
                unsigned k = code << (6 - len), end = k + (1 << (6 - len));
                for (; k < end; k++)
                    ctx.set_ctca(k, i, len);
            } else {
                unsigned k = code << (8 - len), end = k + (1 << (8 - len));
                for (; k < end; k++)
                    ctx.set_ctcb(k, i, len);
            }
        }
    }
}

void fz_cparser::BuildTotalZeros()
{
    memset(ctx.tz, 0, sizeof(ctx.tz));
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 15; j++) {
            unsigned code = fz_bits(fz_tz_codes[i][j]);
            int len = strlen(fz_tz_codes[i][j]);
            if (len) {
                unsigned k = code << (9 - len), end = k + (1 << (9 - len));
                for (; k < end; k++)
                    ctx.set_tz(j, k, i, len);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            unsigned code = fz_bits(fz_tzc_codes[i][j]);
            int len = strlen(fz_tzc_codes[i][j]);
            if (len) {
                unsigned k = code << (3 - len), end = k + (1 << (3 - len));
                for (; k < end; k++)
                    ctx.set_tzc(j, k, i, len);
            }
        }
    }
}

void fz_cparser::BuildRunBefore()
{
    memset(ctx.rb, 0, sizeof(ctx.rb));
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            unsigned code = fz_bits(fz_rb_codes[i][j]);
            int len = strlen(fz_rb_codes[i][j]);
            if (len) {
                unsigned k = code << (3 - len), end = k + (1 << (3 - len));
                for (; k < end; k++)
                    ctx.set_rb(j, k, i, len);
            }
        }
    }
}
