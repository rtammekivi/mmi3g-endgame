/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int s10865f358(char *, int *) __asm__("FUN_0865f2b8");
int *s20865f358(char *, int) __asm__("FUN_0865c7c8");
int f0865f358(char *self, int a) __asm__("FUN_0865f358");
int f0865f358(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1248;
    int i = s10865f358(s, &a);
    if (i != -1)
        return *s20865f358(s, i);
    return 0;
}

int s10866023c(char *, int *) __asm__("FUN_0865ff88");
int *s20866023c(char *, int) __asm__("FUN_0865d038");
int f0866023c(char *self, int a) __asm__("FUN_0866023c");
int f0866023c(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 748;
    int i = s10866023c(s, &a);
    if (i != -1)
        return *s20866023c(s, i);
    return 0;
}

int s10866110c(char *, int *) __asm__("FUN_086610c8");
int *s20866110c(char *, int) __asm__("FUN_0865d574");
int f0866110c(char *self, int a) __asm__("FUN_0866110c");
int f0866110c(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 416;
    int i = s10866110c(s, &a);
    if (i != -1)
        return *s20866110c(s, i);
    return 0;
}
