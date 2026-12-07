/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842a2d8 __asm__("d_09cdbecc");
extern const char s0_0842a2d8[] __asm__("s_09511ca8");
extern const char s1_0842a2d8[] __asm__("s_09511ccc");
extern const char s2_0842a2d8[] __asm__("s_09511cd4");
extern const char s3_0842a2d8[] __asm__("s_09511d00");
extern const char s4_0842a2d8[] __asm__("s_09511d08");
extern const char s5_0842a2d8[] __asm__("s_09511d0c");
extern const char s6_0842a2d8[] __asm__("s_09511d14");
extern const char s7_0842a2d8[] __asm__("s_09511d18");
extern const char s8_0842a2d8[] __asm__("s_09511d1c");
extern const char s9_0842a2d8[] __asm__("s_09511d24");
extern const char s10_0842a2d8[] __asm__("s_09511d2c");
extern const char s11_0842a2d8[] __asm__("s_09511d38");
int *at0842a2d8(char *, int) __asm__("FUN_0807193c");
void g0842a2d8(int) __asm__("FUN_08434de4");
void f0842a2d8(char *self) __asm__("FUN_0842a2d8");

void f0842a2d8(char *self)
{
    CHBTrace t(&ti0842a2d8);
    t.info(s0_0842a2d8);
    t.info(s2_0842a2d8, s4_0842a2d8, s6_0842a2d8, s1_0842a2d8, s3_0842a2d8, s5_0842a2d8, s7_0842a2d8, s8_0842a2d8, s9_0842a2d8, s10_0842a2d8, s11_0842a2d8);
    char *l = self + 68;
    int i = 0;
    while (i < *(int *)l) {
        int *e = at0842a2d8(l, i++);
        g0842a2d8(*e);
    }
}

void rs0842ac5c(char *, int, int *) __asm__("FUN_080774b0");
char *at0842ac5c(char *, int) __asm__("FUN_08429eac");
char *g0842ac5c(char *) __asm__("FUN_08429838");
int h0842ac5c(char *, unsigned char) __asm__("FUN_08434470");
void ap0842ac5c(char *, char **) __asm__("FUN_0805f580");
void f0842ac5c(char *self, unsigned char *key, char *out) __asm__("FUN_0842ac5c");

void f0842ac5c(char *self, unsigned char *key, char *out)
{
    char *x = 0;
    int z = 0;
    rs0842ac5c(out, 0, &z);
    char *l = self + 28;
    for (int i = 0; i < *(int *)(self + 28); i++) {
        x = g0842ac5c(at0842ac5c(l, i));
        if (x && h0842ac5c(x, *key)) {
            char *y = x;
            ap0842ac5c(out, &y);
        }
    }
}
struct L0842acf4 {
    int count;
    int cap;
    int *d;
    int dflt;
};
extern const CHBTraceInfo ti0842acf4 __asm__("d_09cdbed8");
extern const char fmt0842acf4[] __asm__("s_09511e48");
int h0842acf4(char *) __asm__("FUN_08429758");
void ctor0842acf4(L0842acf4 *) __asm__("FUN_08429bd8");
void dtor0842acf4(L0842acf4 *) __asm__("FUN_0805f374");
void flt0842acf4(char *, unsigned char *, L0842acf4 *) __asm__("FUN_0842ac5c");
int *at0842acf4(L0842acf4 *, int) __asm__("FUN_0805f3e4");
void g0842acf4(int, unsigned char, char *) __asm__("FUN_08433a90");
void f0842acf4(char *self, unsigned char c, char *p) __asm__("FUN_0842acf4");

void f0842acf4(char *self, unsigned char c, char *p)
{
    CHBTrace t(&ti0842acf4);
    t.info(fmt0842acf4, c, h0842acf4(p), *(unsigned char *)(p + 4), *(unsigned char *)(p + 5));
    L0842acf4 l;
    ctor0842acf4(&l);
    flt0842acf4(self, &c, &l);
    for (int i = 0; i < l.count;)
        g0842acf4(*at0842acf4(&l, i++), c, p);
    dtor0842acf4(&l);
}
