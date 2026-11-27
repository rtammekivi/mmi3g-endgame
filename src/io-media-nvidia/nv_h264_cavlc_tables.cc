/* asmtree-cflags: -gcc=q3.3 -O3 -fno-gcse -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 */
typedef unsigned int size_t;
extern "C" void *memset(void *s, int c, size_t n);

struct fz_vlc {
    unsigned char val;
    unsigned char len;
};

template <int N> struct fz_tab {
    fz_vlc e[N];
    fz_vlc &operator[](unsigned i) { return e[i]; }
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
};

struct fz_cparser {
    char pad0[68];
    fz_cctx ctx;

    void InitTables() __asm__("FUN_081d59c0");
    void SetX64(int v) __asm__("FUN_081d5a00");
    void SetMb(int idx, int ref, int type) __asm__("FUN_081d5a20");
    int Bits(const char *s);
    void BuildCoeffToken() __asm__("FUN_081d5b60");
    void BuildTotalZeros() __asm__("FUN_081d5ec0");
    void BuildRunBefore() __asm__("FUN_081d6020");
};

void fz_cparser::InitTables()
{
    BuildCoeffToken();
    BuildTotalZeros();
    BuildRunBefore();
}

void fz_cparser::SetX64(int v)
{
    int *q = &ctx.st.x24;
    *q = v;
}

void fz_cparser::SetMb(int idx, int ref, int type)
{
    fz_cctx *c = &ctx;
    c->cur_idx = idx;
    c->st.cur = &c->mbs[idx];
    if (c->x6c70) {
        if (*c->st.flags & 8) {
            if ((idx & 1) == 0) {
                if (c->st.mb->x44 >= 0)
                    ref = c->mbs[c->st.mb->x44].x12;
                else if (c->st.mb->x46 >= 0)
                    ref = c->mbs[c->st.mb->x46].x12;
                else
                    ref = 0;
                c->mbs[c->cur_idx].x12 = c->mbs[c->cur_idx + 1].x12 = ref;
            }
        } else {
            c->mbs[idx & ~1].x12 = c->mbs[idx | 1].x12 = ref;
        }
    }
    if (type == 25) {
        memset(c->st.cur->x24, 16, 16);
        memset(c->st.cur->x16, 16, 8);
    } else {
        memset(c->st.cur->x24, 0, 16);
        memset(c->st.cur->x16, 0, 8);
    }
}

int fz_cparser::Bits(const char *s)
{
    int v = 0;
    while (*s) {
        v = v * 2 | (*s & 1);
        s++;
    }
    return v;
}
