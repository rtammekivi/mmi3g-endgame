/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L08696cd4;
int cnt08696cd4(L08696cd4 *l) __asm__("FUN_08695900");
void *at08696cd4(L08696cd4 *l, int i) __asm__("FUN_08696478");
char *obj08696cd4(void *p) __asm__("FUN_086955f4");
int cnt208696cd4(char *l) __asm__("FUN_0869588c");
void *at208696cd4(char *l, int i) __asm__("FUN_086967d4");
char *obj208696cd4(void *p) __asm__("FUN_08695630");
struct T08696cd4 {
    int m0;
    signed char m4;
    char pad[7];
    L08696cd4 *l() { return (L08696cd4 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696cd4");
};
int T08696cd4::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696cd4(l())) {
        if (a < cnt208696cd4(obj08696cd4(at08696cd4(l(), b)) + 56))
            return *(short *)(obj208696cd4(at208696cd4(obj08696cd4(at08696cd4(l(), b)) + 56, a)) + 24);
    }
    return 65536;
}

struct L08696d7c;
int cnt08696d7c(L08696d7c *l) __asm__("FUN_08695900");
void *at08696d7c(L08696d7c *l, int i) __asm__("FUN_08696478");
char *obj08696d7c(void *p) __asm__("FUN_086955f4");
int cnt208696d7c(char *l) __asm__("FUN_0869588c");
void *at208696d7c(char *l, int i) __asm__("FUN_086967d4");
char *obj208696d7c(void *p) __asm__("FUN_08695630");
struct T08696d7c {
    int m0;
    signed char m4;
    char pad[7];
    L08696d7c *l() { return (L08696d7c *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696d7c");
};
int T08696d7c::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696d7c(l())) {
        if (a < cnt208696d7c(obj08696d7c(at08696d7c(l(), b)) + 56))
            return *(short *)(obj208696d7c(at208696d7c(obj08696d7c(at08696d7c(l(), b)) + 56, a)) + 20);
    }
    return 65536;
}

struct L08696ec8;
int cnt08696ec8(L08696ec8 *l) __asm__("FUN_08695900");
void *at08696ec8(L08696ec8 *l, int i) __asm__("FUN_08696478");
char *obj08696ec8(void *p) __asm__("FUN_086955f4");
int cnt208696ec8(char *l) __asm__("FUN_0869588c");
void *at208696ec8(char *l, int i) __asm__("FUN_086967d4");
char *obj208696ec8(void *p) __asm__("FUN_08695630");
struct T08696ec8 {
    int m0;
    signed char m4;
    char pad[7];
    L08696ec8 *l() { return (L08696ec8 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696ec8");
};
int T08696ec8::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696ec8(l())) {
        if (a < cnt208696ec8(obj08696ec8(at08696ec8(l(), b)) + 56))
            return *(short *)(obj208696ec8(at208696ec8(obj08696ec8(at08696ec8(l(), b)) + 56, a)) + 30);
    }
    return 65536;
}

struct L08696f70;
int cnt08696f70(L08696f70 *l) __asm__("FUN_08695900");
void *at08696f70(L08696f70 *l, int i) __asm__("FUN_08696478");
char *obj08696f70(void *p) __asm__("FUN_086955f4");
int cnt208696f70(char *l) __asm__("FUN_0869588c");
void *at208696f70(char *l, int i) __asm__("FUN_086967d4");
char *obj208696f70(void *p) __asm__("FUN_08695630");
struct T08696f70 {
    int m0;
    signed char m4;
    char pad[7];
    L08696f70 *l() { return (L08696f70 *)((char *)this + 12); }
    int get(int a, int b) __asm__("FUN_08696f70");
};
int T08696f70::get(int a, int b)
{
    if (a == -1)
        a = m4;
    if (b == -1)
        b = (signed char)*(int *)((char *)this + 80);
    if (b < cnt08696f70(l())) {
        if (a < cnt208696f70(obj08696f70(at08696f70(l(), b)) + 56))
            return *(short *)(obj208696f70(at208696f70(obj08696f70(at08696f70(l(), b)) + 56, a)) + 26);
    }
    return 65536;
}
