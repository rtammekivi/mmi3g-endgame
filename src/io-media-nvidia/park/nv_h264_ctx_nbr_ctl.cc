/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_mbf {
    unsigned short flags;
    char pad[8];
};

struct gc_mbi {
    char x0[6];
    signed char intra;
    char x7[5];
    signed char dt;
    char x13;
    signed char dtr;
    char x15[44 - 15];
    short left;
    short top;
    short topr;
    short topl;
    unsigned char *x52;
    char pad56[0x1c4 - 56];
};

struct gc_pa {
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

struct gc_pb {
    int x23c;
    int cur;
    gc_mbf *flags;
    gc_mbf *flag;
    gc_mbi *mbs;
    gc_mbi *mb;
};

struct gc_ctx {
    char pad0[0x1fc];
    gc_pa a;
    gc_pb b;
};

int gc_ctx_ctop_avail(gc_ctx *c, int blk) __asm__("FUN_081e1ba0");
int gc_ctx_ctopl_avail(gc_ctx *c, int blk) __asm__("FUN_081e1c40");

int gc_ctx_ctopl_avail(gc_ctx *c, int blk)
{
    int n;

    if (blk == 3)
        return 1;
    if (__builtin_expect(blk == 1, 0))
        return gc_ctx_ctop_avail(c, 1);
    if (__builtin_expect(blk == 2, 0)) {
        gc_pb *b = &c->b;
        gc_mbi *mb = b->mb;
        n = mb->left;
        if (n < 0)
            return 0;
        gc_pa *a = &c->a;
        if (a->x228 != 1)
            goto yes;
        if (a->x234 == 0)
            goto test;
        if (!(b->flags[mb->x52[blk] + n].flags & 0x100))
            return 0;
        if (mb->intra || !b->mbs[n].intra)
            goto yes;
        n++;
        goto test;
    }
    if (c->a.x234) {
        gc_pb *b = &c->b;
        gc_mbi *mb = b->mb;
        if (mb->intra) {
            if (b->cur & 1)
                n = mb->topl + 1;
            else {
                n = mb->topl;
                if (n < 0 || !b->mbs[n].intra)
                    n = c->b.mb->topl + 1;
            }
        } else {
            if (b->cur & 1) {
                n = mb->left;
                if (n >= 0 && b->mbs[n].intra)
                    n = n + 1;
                else
                    n = c->b.mb->left;
            } else
                n = mb->topl + 1;
        }
    } else
        n = c->b.mb->topl;
    if (n < 0)
        return 0;
    if (c->a.x228 != 1)
        goto yes;
test:
    if (c->b.flags[n].flags & 0x100)
        goto yes;
    return 0;
yes:
    return 1;
}
