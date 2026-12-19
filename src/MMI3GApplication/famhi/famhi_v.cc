/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S08e27a64C1Ei=0x0807d454 _ZN9S08e27a64D1Ev=0x0807d524 _ZN9S08e27b00C1Ei=0x0807d454 _ZN9S08e27b00D1Ev=0x0807d524 _ZN9S08e27d1cC1Ei=0x0807d454 _ZN9S08e27d1cD1Ev=0x0807d524 _ZN9S08e28a34C1Ei=0x0807d454 _ZN9S08e28a34D1Ev=0x0807d524 _ZN9S08e28ad0C1Ei=0x0807d454 _ZN9S08e28ad0D1Ev=0x0807d524 _ZN9S08e28b6cC1Ei=0x0807d454 _ZN9S08e28b6cD1Ev=0x0807d524 _ZN9S08e28c08C1Ei=0x0807d454 _ZN9S08e28c08D1Ev=0x0807d524 _ZN9S08e2b10cC1Ei=0x0807d454 _ZN9S08e2b10cD1Ev=0x0807d524 _ZN9S08e2bfc4C1Ei=0x0807d454 _ZN9S08e2bfc4D1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct S08e27a64 {
    S08e27a64(int);
    ~S08e27a64();
    char d[24];
};
extern const CHBTraceInfo trace08e27a64 __asm__("d_09d10adc");
extern const char fmt08e27a64[] __asm__("s_09865298");
void g08e27a64(int) __asm__("FUN_08e3a9d8");
int h08e27a64(int) __asm__("FUN_081a9144");
int k08e27a64(int) __asm__("FUN_0809baa4");
int m08e27a64(int, const S08e27a64 &) __asm__("FUN_08e3b020");
int f08e27a64(char *self, int a) __asm__("FUN_08e27a64");
int f08e27a64(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e27a64);
    g08e27a64(a);
    int x = k08e27a64(h08e27a64(*(int *)(p + 20)) + 432);
    int r = m08e27a64(a, S08e27a64(x));
    if (!r)
        trace.info(fmt08e27a64);
    return r;
}

struct S08e27b00 {
    S08e27b00(int);
    ~S08e27b00();
    char d[24];
};
extern const CHBTraceInfo trace08e27b00 __asm__("d_09d10adc");
extern const char fmt08e27b00[] __asm__("s_098652d4");
void g08e27b00(int) __asm__("FUN_08e31074");
int h08e27b00(int) __asm__("FUN_081a9144");
int k08e27b00(int) __asm__("FUN_0809baa4");
int m08e27b00(int, const S08e27b00 &) __asm__("FUN_08e313d4");
int f08e27b00(char *self, int a) __asm__("FUN_08e27b00");
int f08e27b00(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e27b00);
    g08e27b00(a);
    int x = k08e27b00(h08e27b00(*(int *)(p + 20)) + 432);
    int r = m08e27b00(a, S08e27b00(x));
    if (!r)
        trace.info(fmt08e27b00);
    return r;
}

struct S08e27d1c {
    S08e27d1c(int);
    ~S08e27d1c();
    char d[24];
};
extern const CHBTraceInfo trace08e27d1c __asm__("d_09d10ab8");
extern const char fmt08e27d1c[] __asm__("s_098653c0");
void g08e27d1c(int) __asm__("FUN_08e3a9d8");
int h08e27d1c(int) __asm__("FUN_081a9204");
int k08e27d1c(int) __asm__("FUN_0809baa4");
int m08e27d1c(int, const S08e27d1c &) __asm__("FUN_08e3b020");
int f08e27d1c(char *self, int a) __asm__("FUN_08e27d1c");
int f08e27d1c(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e27d1c);
    g08e27d1c(a);
    int x = k08e27d1c(h08e27d1c(*(int *)(p + 20)) + 424);
    int r = m08e27d1c(a, S08e27d1c(x));
    if (!r)
        trace.info(fmt08e27d1c);
    return r;
}

struct S08e28a34 {
    S08e28a34(int);
    ~S08e28a34();
    char d[24];
};
extern const CHBTraceInfo trace08e28a34 __asm__("d_09d10b54");
extern const char fmt08e28a34[] __asm__("s_09865918");
void g08e28a34(int) __asm__("FUN_081b02d4");
int h08e28a34(int) __asm__("FUN_081a933c");
int k08e28a34(int) __asm__("FUN_0809baa4");
int m08e28a34(int, const S08e28a34 &) __asm__("FUN_081b04b4");
int f08e28a34(char *self, int a) __asm__("FUN_08e28a34");
int f08e28a34(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e28a34);
    g08e28a34(a);
    int x = k08e28a34(h08e28a34(*(int *)(p + 20)) + 572);
    int r = m08e28a34(a, S08e28a34(x));
    if (!r)
        trace.info(fmt08e28a34);
    return r;
}

struct S08e28ad0 {
    S08e28ad0(int);
    ~S08e28ad0();
    char d[24];
};
extern const CHBTraceInfo trace08e28ad0 __asm__("d_09d10b48");
extern const char fmt08e28ad0[] __asm__("s_09865950");
void g08e28ad0(int) __asm__("FUN_081b02d4");
int h08e28ad0(int) __asm__("FUN_081a9354");
int k08e28ad0(int) __asm__("FUN_0809baa4");
int m08e28ad0(int, const S08e28ad0 &) __asm__("FUN_081b04b4");
int f08e28ad0(char *self, int a) __asm__("FUN_08e28ad0");
int f08e28ad0(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e28ad0);
    g08e28ad0(a);
    int x = k08e28ad0(h08e28ad0(*(int *)(p + 20)) + 500);
    int r = m08e28ad0(a, S08e28ad0(x));
    if (!r)
        trace.info(fmt08e28ad0);
    return r;
}

struct S08e28b6c {
    S08e28b6c(int);
    ~S08e28b6c();
    char d[24];
};
extern const CHBTraceInfo trace08e28b6c __asm__("d_09d10b3c");
extern const char fmt08e28b6c[] __asm__("s_09865990");
void g08e28b6c(int) __asm__("FUN_081b02d4");
int h08e28b6c(int) __asm__("FUN_081a936c");
int k08e28b6c(int) __asm__("FUN_0809baa4");
int m08e28b6c(int, const S08e28b6c &) __asm__("FUN_081b04b4");
int f08e28b6c(char *self, int a) __asm__("FUN_08e28b6c");
int f08e28b6c(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e28b6c);
    g08e28b6c(a);
    int x = k08e28b6c(h08e28b6c(*(int *)(p + 20)) + 432);
    int r = m08e28b6c(a, S08e28b6c(x));
    if (!r)
        trace.info(fmt08e28b6c);
    return r;
}

struct S08e28c08 {
    S08e28c08(int);
    ~S08e28c08();
    char d[24];
};
extern const CHBTraceInfo trace08e28c08 __asm__("d_09d10b30");
extern const char fmt08e28c08[] __asm__("s_098659d0");
void g08e28c08(int) __asm__("FUN_081b02d4");
int h08e28c08(int) __asm__("FUN_081a9384");
int k08e28c08(int) __asm__("FUN_0809baa4");
int m08e28c08(int, const S08e28c08 &) __asm__("FUN_081b04b4");
int f08e28c08(char *self, int a) __asm__("FUN_08e28c08");
int f08e28c08(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e28c08);
    g08e28c08(a);
    int x = k08e28c08(h08e28c08(*(int *)(p + 20)) + 432);
    int r = m08e28c08(a, S08e28c08(x));
    if (!r)
        trace.info(fmt08e28c08);
    return r;
}

struct S08e2b10c {
    S08e2b10c(int);
    ~S08e2b10c();
    char d[24];
};
extern const CHBTraceInfo trace08e2b10c __asm__("d_09d10ce0");
extern const char fmt08e2b10c[] __asm__("s_09866b40");
void g08e2b10c(int) __asm__("FUN_08e338c8");
int h08e2b10c(int) __asm__("FUN_081a90cc");
int k08e2b10c(int) __asm__("FUN_0809baa4");
int m08e2b10c(int, const S08e2b10c &) __asm__("FUN_08e33b7c");
int f08e2b10c(char *self, int a) __asm__("FUN_08e2b10c");
int f08e2b10c(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e2b10c);
    g08e2b10c(a);
    int x = k08e2b10c(h08e2b10c(*(int *)(p + 20)) + 424);
    int r = m08e2b10c(a, S08e2b10c(x));
    if (!r)
        trace.info(fmt08e2b10c);
    return r;
}

struct S08e2bfc4 {
    S08e2bfc4(int);
    ~S08e2bfc4();
    char d[24];
};
extern const CHBTraceInfo trace08e2bfc4 __asm__("d_09d10d10");
extern const char fmt08e2bfc4[] __asm__("s_09866ed8");
void g08e2bfc4(int) __asm__("FUN_081b02d4");
int h08e2bfc4(int) __asm__("FUN_081a960c");
int k08e2bfc4(int) __asm__("FUN_0809baa4");
int m08e2bfc4(int, const S08e2bfc4 &) __asm__("FUN_081b04b4");
int f08e2bfc4(char *self, int a) __asm__("FUN_08e2bfc4");
int f08e2bfc4(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e2bfc4);
    g08e2bfc4(a);
    int x = k08e2bfc4(h08e2bfc4(*(int *)(p + 20)) + 432);
    int r = m08e2bfc4(a, S08e2bfc4(x));
    if (!r)
        trace.info(fmt08e2bfc4);
    return r;
}
