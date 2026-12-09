/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct na_mb {
    char pad0[4];
    short type;
    char field;
    char pad7[20 - 7];
    unsigned char *tbl;
    unsigned char *sub[4];
    char pad40[4];
    short left;
    short top;
    char pad48[0x1c4 - 48];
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

void na_nbr_a(na_ctx *c, const int x, int y, int part, int *omb, int *oblk, int *osub) __asm__("FUN_081e4540");

void na_nbr_b(na_ctx *c, const int x, int y, int part, int *omb, int *oblk, int *osub) __asm__("FUN_081e4760");
void na_nbr_b(na_ctx *c, const int x, int y, int part, int *omb, int *oblk, int *osub)
{
    na_slice *s = &c->s;
    __asm__ volatile ("" : : "r" (c));
    na_mb *cur = s->cur;
    int n;
    int blk = 0;
    unsigned a = cur->tbl[x + 20];
    int sub = 0;
    int b = cur->tbl[x + 24];
    if (cur->type == 35 || cur->type == 36 || cur->type == 86) {
        a += cur->sub[x][y + 8];
        b += cur->sub[x][y + 12];
        __asm__ volatile ("" : : "r" (x));
    }
    if (b == 0) {
        n = cur->top;
        if (c->mbaff) {
            int ci = s->idx;
            if (s->mbs[ci].field) {
                if (ci & 1)
                    n++;
                else if (n >= 0 && !s->mbs[n].field)
                    n++;
            } else if (ci & 1)
                n = ci - 1;
            else
                n++;
        }
        if (n >= 0) {
            na_mb *m = &c->s.mbs[n];
            __asm__ ("" : "+r" (m));
            blk = m->tbl[(a >> 2) + 16];
            if (m->type == -2 || m->type == 64 || m->tbl[0] == 4)
                sub = m->sub[blk][(((a >> 2) & 1) | 2) + 4];
        }
    } else {
        n = s->idx;
        blk = s->mbs[n].tbl[((b - 4) & ~3) + (a >> 2) + 4];
        if (cur->type == -2 || cur->type == 64 || cur->tbl[0] == 4)
            sub = s->mbs[n].sub[blk][(((a >> 2) & 1) | (((b - 4) & 4) >> 1)) + 4];
    }
    *omb = n;
    *oblk = blk;
    *osub = sub;
}
