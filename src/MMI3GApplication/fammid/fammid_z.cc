/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L082c1d30 {
    int h;
    int e[1];
};
unsigned cnt082c1d30(L082c1d30 *l) __asm__("FUN_082c1d1c");
int f082c1d30(L082c1d30 *l, void *k, int (*cmp)(int *, void *), unsigned i) __asm__("FUN_082c1d30");
int f082c1d30(L082c1d30 *l, void *k, int (*cmp)(int *, void *), unsigned i)
{
    if (cmp) {
        unsigned j = i;
        int *p = &l->e[i];
        for (; j < cnt082c1d30(l); j++, p++)
            if (cmp(p, k))
                return j;
    }
    return -1;
}

struct L082c90c4 {
    int h;
    int e[1];
};
unsigned cnt082c90c4(L082c90c4 *l) __asm__("FUN_082c90b0");
int f082c90c4(L082c90c4 *l, void *k, int (*cmp)(int *, void *), unsigned i) __asm__("FUN_082c90c4");
int f082c90c4(L082c90c4 *l, void *k, int (*cmp)(int *, void *), unsigned i)
{
    if (cmp) {
        unsigned j = i;
        int *p = &l->e[i];
        for (; j < cnt082c90c4(l); j++, p++)
            if (cmp(p, k))
                return j;
    }
    return -1;
}

struct L082ee004 {
    int h;
    int e[1];
};
unsigned cnt082ee004(L082ee004 *l) __asm__("FUN_082edff0");
int f082ee004(L082ee004 *l, void *k, int (*cmp)(int *, void *), unsigned i) __asm__("FUN_082ee004");
int f082ee004(L082ee004 *l, void *k, int (*cmp)(int *, void *), unsigned i)
{
    if (cmp) {
        unsigned j = i;
        int *p = &l->e[i];
        for (; j < cnt082ee004(l); j++, p++)
            if (cmp(p, k))
                return j;
    }
    return -1;
}
