/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_mbf {
    unsigned short flags;
    char pad[8];
};

struct gc_mbi {
    char x0[4];
    short type;
    signed char field;
    char x7[5];
    signed char dt;
    char x13[44 - 13];
    short left;
    short top;
    char x48[4];
    unsigned char *lnb;
    char pad56[0x1c4 - 56];
};

struct gc_blk {
    char x0[0xc40];
    unsigned char m8[4][4];
    unsigned char m4[16];
    char pad[0xf64 - 0xc60];
};

struct gc_pa {
    char pad0[44];
    int cip;
    char pad48[8];
    int mbaff;
};

struct gc_pb {
    int x23c;
    int cur;
    gc_mbf *flags;
    gc_mbf *flag;
    gc_mbi *mbs;
    gc_mbi *mb;
    gc_blk *blks;
    gc_blk *blk;
};

struct gc_ctx {
    char pad0[0x1fc];
    gc_pa a;
    char pad238[0x23c - 0x1fc - sizeof(gc_pa)];
    gc_pb b;
};

int gc_is_inter(int t) __asm__("FUN_0824da40");
int gc_avail_a(gc_ctx *c, int i) __asm__("FUN_081e1ae0");
int gc_avail_b(gc_ctx *c, int i) __asm__("FUN_081e1ba0");
int gc_avail_c(gc_ctx *c, int i) __asm__("FUN_081e1c40");
int gc_avail_d(gc_ctx *c, int i) __asm__("FUN_081e1e20");

void gc_intra8_modes(gc_ctx *c, int *out, char *flag, unsigned char *rem) __asm__("FUN_081e1720");
static inline bool gc_na(gc_ctx *c, int i)
{
    return !gc_avail_a(c, i);
}

static inline bool gc_nb(gc_ctx *c, int i)
{
    return !gc_avail_b(c, i);
}

void gc_intra8_modes(gc_ctx *c, int *out, char *flag, unsigned char *rem)
{
    for (int i = 0; i < 4; i++) {
        int na, ba, nb, bb, dcf, ma, mb, pred, mode;

        if (i & 1) {
            na = c->b.cur;
            ba = i - 1;
        } else {
            ba = i + 1;
            na = c->b.mb->left;
            if (c->a.mbaff) {
                na += c->b.mb->lnb[i];
                ba = 1;
                if (c->b.mb->lnb[i + 4] > 7)
                    ba = 3;
            }
        }
        if (i <= 1) {
            bb = i + 2;
            nb = c->b.mb->top;
            if (c->a.mbaff) {
                nb += c->b.mb->dt;
                if (c->b.mb->dt == -1)
                    nb = c->b.cur - 1;
            }
        } else {
            nb = c->b.cur;
            bb = i - 2;
        }
        if (na < 0 || nb < 0 || (na >= 0 && gc_is_inter(c->b.mbs[na].type) && c->a.cip == 1)
            || (nb >= 0 && gc_is_inter(c->b.mbs[nb].type) && c->a.cip == 1))
            dcf = 1;
        else
            dcf = 0;
        if (dcf || c->b.mbs[na].type != 0)
            ma = 2;
        else if (c->b.flags[na].flags & 16)
            ma = c->b.blks[na].m4[ba];
        else if (c->a.mbaff && !c->b.mb->field && c->b.mbs[na].field && i == 2)
            ma = c->b.blks[na].m8[ba][3];
        else
            ma = c->b.blks[na].m8[ba][1];
        if (dcf == 1 || c->b.mbs[nb].type != 0)
            mb = 2;
        else if (c->b.flags[nb].flags & 16)
            mb = c->b.blks[nb].m4[bb];
        else
            mb = c->b.blks[nb].m8[bb][2];
        pred = ma > mb ? mb : ma;
        if (flag[i])
            mode = pred;
        else if (rem[i] < pred)
            mode = rem[i];
        else
            mode = rem[i] + 1;
        c->b.blk->m4[i] = mode;
        int m = mode;
        if (m == 2) {
            int l = !gc_na(c, i);
            int t = gc_nb(c, i) == 0;
            if (l && t)
                m = 2;
            else if (l)
                m = 10;
            else if (t)
                m = 11;
            else
                m = 9;
        }
        if (gc_avail_c(c, i))
            m |= 16;
        if (gc_avail_d(c, i))
            m |= 32;
        out[i] = m;
    }
}
