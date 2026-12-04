/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_mbf {
    unsigned short flags;
    char pad[8];
};

struct gi_mbi {
    short x0;
    short slice;
    short type;
    char x6[44 - 6];
    short left;
    short top;
    char pad48[0x1c4 - 48];
};

struct gi_blk {
    char pad0[0xc40];
    unsigned char m4[16];
    unsigned char m8[4];
    char pad[0xf64 - 0xc54];
};

struct gi_pa {
    char pad0[28];
    int w;
    int h;
    int x220;
    int x224;
    int x228;
    int x22c;
    int x230;
    int x234;
    int x238;
};

struct gi_pb {
    int x23c;
    int cur;
    gi_mbf *flags;
    gi_mbf *flag;
    gi_mbi *mbs;
    gi_mbi *mb;
    gi_blk *blks;
    gi_blk *blk;
};

struct gi_ctx {
    char pad0[0x1fc];
    gi_pa a;
    gi_pb b;
};

extern const int gi_a_blk[16] __asm__("d_08379764");
extern const int gi_b_blk[16] __asm__("d_083797a4");
extern const int gi_a_in[16] __asm__("d_083797e4");
extern const int gi_b_in[16] __asm__("d_08379824");
extern const int gi_a8_in[4] __asm__("d_08379864");
extern const int gi_b8_in[4] __asm__("d_08379874");

int gi_is_inter(int t) __asm__("FUN_0824da40");
int gi_avail_a(gi_ctx *c, int blk) __asm__("FUN_081e14a0");
int gi_avail_b(gi_ctx *c, int blk) __asm__("FUN_081e1580");
int gi_avail_c(gi_ctx *c, int blk) __asm__("FUN_081e1620");

void gi_intra4x4_modes(gi_ctx *c, int *modes, char *prev, unsigned char *rem) __asm__("FUN_081e0a00");

#define GI_NB(n, f) \
    do { \
        n = c->b.mbs[c->b.cur].f; \
        if (n >= 0 && (!(c->b.flags[n].flags & 1) || c->b.mbs[n].slice != c->a.x238)) \
            n = -1; \
    } while (0)

static inline bool gi_na(gi_ctx *c, int i)
{
    return !gi_avail_a(c, i);
}

static inline bool gi_nb(gi_ctx *c, int i)
{
    return !gi_avail_b(c, i);
}

void gi_intra4x4_modes(gi_ctx *c, int *modes, char *prev, unsigned char *rem)
{
    for (int i = 0; i < 16; i++) {
        int na, nb, forced, ma, mb, pred, mode;
        int i8 = i >> 2;
        if (gi_a_in[i])
            na = c->b.cur;
        else
            GI_NB(na, left);
        if (gi_b_in[i])
            nb = c->b.cur;
        else
            GI_NB(nb, top);
        if (na < 0 || nb < 0 || (na >= 0 && gi_is_inter(c->b.mbs[na].type) && c->a.x228 == 1)
            || (nb >= 0 && gi_is_inter(c->b.mbs[nb].type) && c->a.x228 == 1))
            forced = 1;
        else
            forced = 0;
        if (forced == 1 || c->b.mbs[na].type != 0)
            ma = 2;
        else if (!(c->b.flags[na].flags & 0x10))
            ma = c->b.blks[na].m4[gi_a_blk[i]];
        else {
            int n;
            if (gi_a8_in[i8])
                n = c->b.cur;
            else
                GI_NB(n, left);
            ma = c->b.blks[n].m8[gi_a_blk[i] >> 2];
        }
        if (forced == 1 || c->b.mbs[nb].type != 0)
            mb = 2;
        else if (!(c->b.flags[nb].flags & 0x10))
            mb = c->b.blks[nb].m4[gi_b_blk[i]];
        else {
            int n;
            if (gi_b8_in[i8])
                n = c->b.cur;
            else
                GI_NB(n, top);
            mb = c->b.blks[n].m8[gi_b_blk[i] >> 2];
        }
        pred = mb < ma ? mb : ma;
        if (prev[i])
            mode = pred;
        else if (rem[i] < pred)
            mode = rem[i];
        else
            mode = rem[i] + 1;
        c->b.blk->m4[i] = mode;
        int m = mode;
        if (m == 2) {
            int l = !gi_na(c, i);
            int t = gi_nb(c, i) == 0;
            if (l && t)
                m = 2;
            else if (l)
                m = 10;
            else if (t)
                m = 11;
            else
                m = 9;
        } else if (m == 3 || m == 7) {
            if (!gi_avail_c(c, i))
                m = m == 3 ? 12 : 13;
        }
        modes[i] = m;
    }
}
