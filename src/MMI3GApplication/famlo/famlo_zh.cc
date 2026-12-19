/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct K080a7ca8 {
    int a, b;
};
int find080a7ca8(char *l, const K080a7ca8 &k) __asm__("FUN_080a5d8c");
char *at080a7ca8(char *l, int i) __asm__("FUN_080a7660");
int f080a7ca8(char *p, K080a7ca8 k) __asm__("FUN_080a7ca8");
int f080a7ca8(char *p, K080a7ca8 k)
{
    int r = 0;
    int i = find080a7ca8(p + 236, k);
    if (i != -1)
        r = *(int *)(at080a7ca8(p + 236, i) + 8);
    return r;
}

struct K080a7cf0 {
    int a, b;
};
int find080a7cf0(char *l, const K080a7cf0 &k) __asm__("FUN_080a5c8c");
char *at080a7cf0(char *l, int i) __asm__("FUN_080a7674");
int f080a7cf0(char *p, K080a7cf0 k) __asm__("FUN_080a7cf0");
int f080a7cf0(char *p, K080a7cf0 k)
{
    int r = 0;
    int i = find080a7cf0(p + 268, k);
    if (i != -1)
        r = *(int *)(at080a7cf0(p + 268, i) + 8);
    return r;
}

struct K080ad560 {
    int a, b;
};
int find080ad560(char *l, const K080ad560 &k) __asm__("FUN_080ac7ec");
char *at080ad560(char *l, int i) __asm__("FUN_080ad320");
int f080ad560(char *p, K080ad560 k) __asm__("FUN_080ad560");
int f080ad560(char *p, K080ad560 k)
{
    int r = 0;
    int i = find080ad560(p + 324, k);
    if (i != -1)
        r = *(int *)(at080ad560(p + 324, i) + 8);
    return r;
}
