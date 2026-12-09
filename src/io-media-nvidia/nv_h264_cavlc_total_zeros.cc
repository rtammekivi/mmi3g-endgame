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

    void set_tz(int j, unsigned k, int v, int l)
    {
        tz[j][k].val = v;
        tz[j][k].len = l;
    }
    void set_tzc(int j, unsigned k, int v, int l)
    {
        tzc[j][k].val = v;
        tzc[j][k].len = l;
    }
};

extern const char *const fz_tz_codes[16][15] __asm__("d_08377e50");
extern const char *const fz_tzc_codes[4][3] __asm__("d_08378210");

struct fz_cparser {
    char pad0[68];
    fz_cctx ctx;

    void BuildTotalZeros() __asm__("FUN_081d5ec0");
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

void fz_cparser::BuildTotalZeros()
{
    int i, j;
    memset(ctx.tz, 0, sizeof(ctx.tz));
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 15; j++) {
            unsigned code = fz_bits(fz_tz_codes[i][j]);
            int len = strlen(fz_tz_codes[i][j]);
            int one = 1;
            if (len) {
                unsigned k = code << (9 - len), end = k + (one << (9 - len));
                unsigned q = k;
                if (k < end) {
                    do {
                        ctx.set_tz(j, q, i, len);
                        q++;
                    } while (q < end);
                    k = q;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            unsigned code = fz_bits(fz_tzc_codes[i][j]);
            int len = strlen(fz_tzc_codes[i][j]);
            int one = 1;
            if (len) {
                unsigned k = code << (3 - len), end = k + (one << (3 - len));
                unsigned q = k;
                if (k < end) {
                    do {
                        ctx.set_tzc(j, q, i, len);
                        q++;
                    } while (q < end);
                    k = q;
                }
            }
        }
    }
}
