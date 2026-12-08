/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdf48c");
extern const char s08513fbc[] __asm__("s_095489f8");
void g08513fbc(char *, int *) __asm__("FUN_0851789c");
void f08513fbc(char *self, int *a) __asm__("FUN_08513fbc");
void f08513fbc(char *self, int *a)
{
    CHBTrace t(&ti);
    t.info(s08513fbc, *a + 17);
    g08513fbc(self + 0x144, a);
}
extern const char s08513f44[] __asm__("s_095489dc");
void g08513f44(char *, int *, unsigned char, char *) __asm__("FUN_085177b8");
void f08513f44(char *self, int *a) __asm__("FUN_08513f44");
void f08513f44(char *self, int *a)
{
    CHBTrace t(&ti);
    t.info(s08513f44, *a + 17);
    g08513f44(self + 0x144, a, *(unsigned char *)(self + 0xf8), self + 0x10c);
}
extern const char s08514334[] __asm__("s_09548af8");
void g08514334(char *, int *, unsigned char *) __asm__("FUN_08516c98");
void f08514334(char *self, int *a, unsigned char *b) __asm__("FUN_08514334");
void f08514334(char *self, int *a, unsigned char *b)
{
    CHBTrace t(&ti);
    t.info(s08514334, *a + 17, *b);
    g08514334(self + 0x144, a, b);
}
extern const char s085143ac[] __asm__("s_09548b1c");
void g085143ac(char *, int *, unsigned char *) __asm__("FUN_08516c08");
void f085143ac(char *self, int *a, unsigned char *b) __asm__("FUN_085143ac");
void f085143ac(char *self, int *a, unsigned char *b)
{
    CHBTrace t(&ti);
    t.info(s085143ac, *a + 17, *b);
    g085143ac(self + 0x144, a, b);
}
extern const char s08514dac[] __asm__("s_09548f04");
void g08514dac(char *, unsigned char, char) __asm__("FUN_085167a4");
void f08514dac(char *self, unsigned char *a, char *b) __asm__("FUN_08514dac");
void f08514dac(char *self, unsigned char *a, char *b)
{
    CHBTrace t(&ti);
    t.info(s08514dac, *a, *b);
    g08514dac(self + 0x144, *a, *b);
}

extern const char s08514d38[] __asm__("s_09548ef0");
void f08514d38(char *self, int *a) __asm__("FUN_08514d38");
void f08514d38(char *self, int *a)
{
    CHBTrace t(&ti);
    t.info(s08514d38, *a + 17);
    char *o = self + 0x88;
    char *vt = *(char **)o + 64;
    int k = 1;
    (*(void (**)(char *, int *))(vt + 32))(o, &k);
}
