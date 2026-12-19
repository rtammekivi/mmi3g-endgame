/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L08693e4c;
int cnt08693e4c(L08693e4c *l) __asm__("FUN_08692b28");
void *at08693e4c(L08693e4c *l, int i) __asm__("FUN_086936a0");
char *obj08693e4c(void *p) __asm__("FUN_0869281c");
int cnt208693e4c(char *l) __asm__("FUN_08692ab4");
void *at208693e4c(char *l, int i) __asm__("FUN_086939fc");
char *obj208693e4c(void *p) __asm__("FUN_08692858");
struct T08693e4c {
    int m0;
    signed char m4;
    char pad[7];
    L08693e4c *l() { return (L08693e4c *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08693e4c");
};
int T08693e4c::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08693e4c(l())) {
        if (a < cnt208693e4c(obj08693e4c(at08693e4c(l(), b)) + 56))
            return *(int *)(obj208693e4c(at208693e4c(obj08693e4c(at08693e4c(l(), b)) + 56, a)) + 44);
    }
    return 255;
}

struct L08693ef0;
int cnt08693ef0(L08693ef0 *l) __asm__("FUN_08692b28");
void *at08693ef0(L08693ef0 *l, int i) __asm__("FUN_086936a0");
char *obj08693ef0(void *p) __asm__("FUN_0869281c");
int cnt208693ef0(char *l) __asm__("FUN_08692ab4");
void *at208693ef0(char *l, int i) __asm__("FUN_086939fc");
char *obj208693ef0(void *p) __asm__("FUN_08692858");
struct T08693ef0 {
    int m0;
    signed char m4;
    char pad[7];
    L08693ef0 *l() { return (L08693ef0 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08693ef0");
};
int T08693ef0::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08693ef0(l())) {
        if (a < cnt208693ef0(obj08693ef0(at08693ef0(l(), b)) + 56))
            return *(int *)(obj208693ef0(at208693ef0(obj08693ef0(at08693ef0(l(), b)) + 56, a)) + 28);
    }
    return 65536;
}

struct L08693f98;
int cnt08693f98(L08693f98 *l) __asm__("FUN_08692b28");
void *at08693f98(L08693f98 *l, int i) __asm__("FUN_086936a0");
char *obj08693f98(void *p) __asm__("FUN_0869281c");
int cnt208693f98(char *l) __asm__("FUN_08692ab4");
void *at208693f98(char *l, int i) __asm__("FUN_086939fc");
char *obj208693f98(void *p) __asm__("FUN_08692858");
struct T08693f98 {
    int m0;
    signed char m4;
    char pad[7];
    L08693f98 *l() { return (L08693f98 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08693f98");
};
int T08693f98::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08693f98(l())) {
        if (a < cnt208693f98(obj08693f98(at08693f98(l(), b)) + 56))
            return *(int *)(obj208693f98(at208693f98(obj08693f98(at08693f98(l(), b)) + 56, a)) + 20);
    }
    return 65536;
}

struct L08694040;
int cnt08694040(L08694040 *l) __asm__("FUN_08692b28");
void *at08694040(L08694040 *l, int i) __asm__("FUN_086936a0");
char *obj08694040(void *p) __asm__("FUN_0869281c");
int cnt208694040(char *l) __asm__("FUN_08692ab4");
void *at208694040(char *l, int i) __asm__("FUN_086939fc");
char *obj208694040(void *p) __asm__("FUN_08692858");
struct T08694040 {
    int m0;
    signed char m4;
    char pad[7];
    L08694040 *l() { return (L08694040 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08694040");
};
int T08694040::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08694040(l())) {
        if (a < cnt208694040(obj08694040(at08694040(l(), b)) + 56))
            return *(int *)(obj208694040(at208694040(obj08694040(at08694040(l(), b)) + 56, a)) + 48);
    }
    return 255;
}

struct L086940e4;
int cnt086940e4(L086940e4 *l) __asm__("FUN_08692b28");
void *at086940e4(L086940e4 *l, int i) __asm__("FUN_086936a0");
char *obj086940e4(void *p) __asm__("FUN_0869281c");
int cnt2086940e4(char *l) __asm__("FUN_08692ab4");
void *at2086940e4(char *l, int i) __asm__("FUN_086939fc");
char *obj2086940e4(void *p) __asm__("FUN_08692858");
struct T086940e4 {
    int m0;
    signed char m4;
    char pad[7];
    L086940e4 *l() { return (L086940e4 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_086940e4");
};
int T086940e4::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt086940e4(l())) {
        if (a < cnt2086940e4(obj086940e4(at086940e4(l(), b)) + 56))
            return *(int *)(obj2086940e4(at2086940e4(obj086940e4(at086940e4(l(), b)) + 56, a)) + 40);
    }
    return 65536;
}

struct L0869418c;
int cnt0869418c(L0869418c *l) __asm__("FUN_08692b28");
void *at0869418c(L0869418c *l, int i) __asm__("FUN_086936a0");
char *obj0869418c(void *p) __asm__("FUN_0869281c");
int cnt20869418c(char *l) __asm__("FUN_08692ab4");
void *at20869418c(char *l, int i) __asm__("FUN_086939fc");
char *obj20869418c(void *p) __asm__("FUN_08692858");
struct T0869418c {
    int m0;
    signed char m4;
    char pad[7];
    L0869418c *l() { return (L0869418c *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_0869418c");
};
int T0869418c::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt0869418c(l())) {
        if (a < cnt20869418c(obj0869418c(at0869418c(l(), b)) + 56))
            return *(int *)(obj20869418c(at20869418c(obj0869418c(at0869418c(l(), b)) + 56, a)) + 32);
    }
    return 65536;
}

struct L08696c30;
int cnt08696c30(L08696c30 *l) __asm__("FUN_08695900");
void *at08696c30(L08696c30 *l, int i) __asm__("FUN_08696478");
char *obj08696c30(void *p) __asm__("FUN_086955f4");
int cnt208696c30(char *l) __asm__("FUN_0869588c");
void *at208696c30(char *l, int i) __asm__("FUN_086967d4");
char *obj208696c30(void *p) __asm__("FUN_08695630");
struct T08696c30 {
    int m0;
    signed char m4;
    char pad[7];
    L08696c30 *l() { return (L08696c30 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696c30");
};
int T08696c30::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696c30(l())) {
        if (a < cnt208696c30(obj08696c30(at08696c30(l(), b)) + 56))
            return *(int *)(obj208696c30(at208696c30(obj08696c30(at08696c30(l(), b)) + 56, a)) + 32);
    }
    return 255;
}

struct L08696e24;
int cnt08696e24(L08696e24 *l) __asm__("FUN_08695900");
void *at08696e24(L08696e24 *l, int i) __asm__("FUN_08696478");
char *obj08696e24(void *p) __asm__("FUN_086955f4");
int cnt208696e24(char *l) __asm__("FUN_0869588c");
void *at208696e24(char *l, int i) __asm__("FUN_086967d4");
char *obj208696e24(void *p) __asm__("FUN_08695630");
struct T08696e24 {
    int m0;
    signed char m4;
    char pad[7];
    L08696e24 *l() { return (L08696e24 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696e24");
};
int T08696e24::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696e24(l())) {
        if (a < cnt208696e24(obj08696e24(at08696e24(l(), b)) + 56))
            return *(int *)(obj208696e24(at208696e24(obj08696e24(at08696e24(l(), b)) + 56, a)) + 36);
    }
    return 255;
}
