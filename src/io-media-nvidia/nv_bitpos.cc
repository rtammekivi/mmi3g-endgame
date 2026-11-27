/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fn_bitpos {
    void *vt;
    unsigned bits;
    int pad[5];
    char *end;
    char *cur;
    int pad2[2];
    long long base;
    long long total;
};

long long fn_bitpos_get(fn_bitpos *p) __asm__("FUN_08182bc0");
long long fn_bitpos_get(fn_bitpos *p)
{
    return (long long)(p->end - p->cur) + (p->total - p->base) - (p->bits >> 3);
}
