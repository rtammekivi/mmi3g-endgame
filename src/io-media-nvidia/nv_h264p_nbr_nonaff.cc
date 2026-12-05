/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fy_mbd {
    char pad0[44];
    short addr_a;
    short addr_b;
    short addr_c;
    short addr_d;
};

struct fy_ctx {
    char pad0[80];
    fy_mbd *mbd;
    char pad1[0x6c70 - 84];
    int mbaff;
    char pad2[0x6c84 - 0x6c74];
    int mb;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_blk_nbr(fy_parser *p, int blk, int *a, int *b, int *c, int *d, int e, int *f, int *g) __asm__("FUN_081d35c0");
void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3b40");

void fy_nonaff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3a60");

void fy_nonaff_nbr(fy_parser *const p, int xn, int yn, int maxw, int *mb, int *x, int *y)
{
    int m = maxw - 1;
    int k = 37;
    int addr;

    if (yn <= m) {
        if (xn < 0) {
            if (yn < 0)
                addr = ((fy_mbd **)p)[k]->addr_d;
            else
                addr = ((fy_mbd **)p)[k]->addr_a;
        } else if (xn <= m) {
            if (yn < 0)
                addr = ((fy_mbd **)p)[k]->addr_b;
            else
                addr = p->ctx.mb;
        } else if (yn < 0) {
            addr = ((fy_mbd **)p)[k]->addr_c;
        } else
            addr = -1;
    } else
        addr = -1;
    *mb = addr;
    *x = (xn + maxw) % maxw;
    *y = (yn + maxw) % maxw;
}
