/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L0869388c;
int cnt0869388c(L0869388c *l) __asm__("FUN_08692b28");
void *at0869388c(L0869388c *l, int i) __asm__("FUN_086936a0");
char *obj0869388c(void *p) __asm__("FUN_0869281c");
struct T0869388c {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L0869388c *l() { return (L0869388c *)((char *)this + 12); }
    int a(int i) __asm__("FUN_0869388c");
};
int T0869388c::a(int i)
{
    if (i == -1) {
        if (m80 >= 0 && m80 < cnt0869388c(l()))
            return *(unsigned char *)(obj0869388c(at0869388c(l(), m80)) + 12);
    } else if (i >= 0 && i < cnt0869388c(l()))
        return *(unsigned char *)(obj0869388c(at0869388c(l(), i)) + 12);
    return -1;
}

struct L08696664;
int cnt08696664(L08696664 *l) __asm__("FUN_08695900");
void *at08696664(L08696664 *l, int i) __asm__("FUN_08696478");
char *obj08696664(void *p) __asm__("FUN_086955f4");
struct T08696664 {
    int m0;
    char pad[8];
    char l_[52];
    char pad2[16];
    int m80;
    L08696664 *l() { return (L08696664 *)((char *)this + 12); }
    int a(int i) __asm__("FUN_08696664");
};
int T08696664::a(int i)
{
    if (i == -1) {
        if (m80 >= 0 && m80 < cnt08696664(l()))
            return *(unsigned char *)(obj08696664(at08696664(l(), m80)) + 12);
    } else if (i >= 0 && i < cnt08696664(l()))
        return *(unsigned char *)(obj08696664(at08696664(l(), i)) + 12);
    return -1;
}
