/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-force-mem */
struct na_mb {
    char pad0[4];
    short type;
    char field;
    char pad7[20 - 7];
    unsigned char *tbl;
    unsigned char *sub[4];
    char pad40[4];
    short left;
    char pad46[0x1c4 - 46];
};

struct na_slice {
    int pad0;
    int idx;
    char pad8[8];
    na_mb *mbs;
    na_mb *cur;
};

struct na_ctx {
    char pad0[0x234];
    int mbaff;
    int pad238;
    na_slice s;
};

void na_nbr_a(na_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub) __asm__("FUN_081e4540");
void na_nbr_a(na_ctx *c, int x, int y, int part, int *omb, int *oblk, int *osub)
{
    na_slice *s = &c->s;
    __asm__ volatile ("" : : "r" (c));
    na_mb *cur = s->cur;
    int n;
    int blk = 0;
    int sub = 0;
    int a = cur->tbl[x + 20];
    __asm__ ("" : "+r" (a));
    int b = cur->tbl[x + 24];
    if (cur->type == 35 || cur->type == 36 || cur->type == 86) {
        a += cur->sub[x][y + 8];
        b += cur->sub[x][y + 12];
    }
    if (a == 0) {
        int nb = b;
        n = cur->left;
        if (c->mbaff && n >= 0) {
            int ci = s->idx;
            char fa = s->mbs[ci].field;
            char fb = s->mbs[n].field;
            if (fa == fb)
                n += ci & 1;
            else if (fa) {
                nb = b * 2 + (ci & 1);
                if (b > 7) {
                    nb -= 16;
                    n++;
                }
            } else
                nb = (b >> 1) + ((ci & 1) << 3);
        }
        if (n >= 0) {
            na_mb *m = &c->s.mbs[n];
            blk = m->tbl[(nb & 12) + 7];
            if (m->tbl[0] == 4 || m->type == -2 || m->type == 64)
                sub = c->s.mbs[n].sub[blk][(((nb & 4) >> 1) | 1) + 4];
        }
    } else {
        n = s->idx;
        blk = s->mbs[n].tbl[(b >> 2 << 2) + ((a - 4) >> 2) + 4];
        if (__builtin_expect(cur->tbl[0] == 4 || cur->type == 64 || cur->type == -2, 0))
            sub = c->s.mbs[n].sub[blk][((((a - 4) >> 2) & 1) | ((b & 4) >> 1)) + 4];
    }
    *omb = n;
    *oblk = blk;
    *osub = sub;
}
