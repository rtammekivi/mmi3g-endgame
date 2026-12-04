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
void gc_intra8_modes(gc_ctx *c, int *out, char *flag, unsigned char *rem)
{
    gc_pa *a = &c->a;
    gc_pb *b = &c->b;
    int i;

    for (i = 0; i < 4; i++) {
        int na, ba, nb, bb, dcf, ma, mb, pred, mode;

        if (i & 1) {
            na = b->cur;
            ba = i - 1;
        } else {
            na = b->mb->left;
            ba = i + 1;
            if (a->mbaff) {
                na += b->mb->lnb[i];
                ba = 1;
                if (b->mb->lnb[i + 4] > 7)
                    ba = 3;
            }
        }
        if (i <= 1) {
            gc_pb *p = &c->b;
            bb = i + 2;
            nb = p->mb->top;
            if (a->mbaff) {
                nb += p->mb->dt;
                if (p->mb->dt == -1)
                    nb = p->cur - 1;
            }
        } else {
            nb = b->cur;
            bb = i - 2;
        }
        if (na < 0 || nb < 0 || (na >= 0 && gc_is_inter(b->mbs[na].type) && a->cip == 1)
            || (nb >= 0 && gc_is_inter(b->mbs[nb].type) && a->cip == 1))
            dcf = 1;
        else
            dcf = 0;
        if (dcf || b->mbs[na].type != 0)
            ma = 2;
        else if (b->flags[na].flags & 16)
            ma = b->blks[na].m4[ba];
        else if (a->mbaff && !b->mb->field && b->mbs[na].field && i == 2)
            ma = b->blks[na].m8[ba][3];
        else
            ma = b->blks[na].m8[ba][1];
        if (dcf == 1 || b->mbs[nb].type != 0)
            mb = 2;
        else if (b->flags[nb].flags & 16)
            mb = b->blks[nb].m4[bb];
        else
            mb = b->blks[nb].m8[bb][2];
        pred = ma > mb ? mb : ma;
        mode = pred;
        if (!flag[i]) {
            mode = rem[i];
            if (rem[i] >= pred)
                mode = rem[i] + 1;
        }
        b->blk->m4[i] = mode;
        if (mode == 2) {
            int av_a = gc_avail_a(c, i) != 0;
            int av_b = gc_avail_b(c, i) != 0;
            if (!(av_a && av_b)) {
                if (av_a)
                    mode = 10;
                else if (av_b)
                    mode = 11;
                else
                    mode = 9;
            }
        }
        if (gc_avail_c(c, i))
            mode |= 16;
        if (gc_avail_d(c, i))
            mode |= 32;
        out[i] = mode;
    }
}
