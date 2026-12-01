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
    short x50;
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

int gc_ctx_mb16_left_avail(gc_ctx *c, int blk) __asm__("FUN_081e2300");

int gc_ctx_mb16_left_avail(gc_ctx *c, int blk)
{
    gc_pb *b = &c->b;
    int n = b->mb->left;
    if (n < 0)
        return 0;
    gc_pa *a = &c->a;
    if (a->x228 == 1) {
        if (a->x234) {
            int m = n;
            if (b->mb->intra) {
                if (b->cur & 1) {
                    if (b->mbs[n].intra)
                        m = n + 1;
                    else if (blk > 3)
                        m = n + 1;
                } else if (!b->mbs[n].intra) {
                    if (blk > 3)
                        m = n + 1;
                }
            } else {
                if (b->cur & 1) {
                    if (!b->mbs[n].intra)
                        m = n + 1;
                    else if (blk & 1)
                        m = n + 1;
                } else if (b->mbs[n].intra) {
                    if (blk & 1)
                        m = n + 1;
                }
            }
            if (!(c->b.flags[m].flags & 0x100))
                return 0;
        } else {
            if (!(b->flags[n].flags & 0x100))
                return 0;
        }
    }
    return 1;
}
