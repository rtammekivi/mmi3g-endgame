/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0868e11c;
int cnt0868e11c(L0868e11c *l) __asm__("FUN_0868da54");
void *at0868e11c(L0868e11c *l, int i) __asm__("FUN_0868e0f8");
char *obj0868e11c(void *p) __asm__("FUN_0868d898");
struct T0868e11c {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868e11c *l() { return (L0868e11c *)((char *)this + 16); }
    int a() __asm__("FUN_0868e11c");
};
int T0868e11c::a()
{
    if (m44 < cnt0868e11c(l()))
        return *(int *)(obj0868e11c(at0868e11c(l(), m44)) + 44);
    return 0;
}

struct L0868fc20;
int cnt0868fc20(L0868fc20 *l) __asm__("FUN_0868f558");
void *at0868fc20(L0868fc20 *l, int i) __asm__("FUN_0868fbfc");
char *obj0868fc20(void *p) __asm__("FUN_0868f39c");
struct T0868fc20 {
    int m0;
    unsigned char m4;
    char pad[11];
    char l_[28];
    int m44;
    L0868fc20 *l() { return (L0868fc20 *)((char *)this + 16); }
    int a() __asm__("FUN_0868fc20");
};
int T0868fc20::a()
{
    if (m44 < cnt0868fc20(l()))
        return *(int *)(obj0868fc20(at0868fc20(l(), m44)) + 44);
    return 0;
}
