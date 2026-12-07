/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void operator delete(void *);

extern char v0_08839618[] __asm__("d_09662d38");
extern char v1_08839618[] __asm__("d_09662e60");
extern char v2_08839618[] __asm__("d_09662e78");
extern char v3_08839618[] __asm__("d_09662ea8");
extern char v4_08839618[] __asm__("d_09662ec0");
extern char v5_08839618[] __asm__("d_09662fc4");
extern char v6_08839618[] __asm__("d_09662fdc");
extern char v7_08839618[] __asm__("d_09663084");
extern char v8_08839618[] __asm__("d_0966309c");
extern char v9_08839618[] __asm__("d_096630e8");
extern char va_08839618[] __asm__("d_09663100");
extern char vb_08839618[] __asm__("d_09663128");
extern char vc_08839618[] __asm__("d_09663140");
extern const CHBTraceInfo trace08839618 __asm__("d_09cfd718");
extern const char msg08839618[] __asm__("s_09664070");
void g1_08839618(char *) __asm__("FUN_08839524");
void g2_08839618(char *) __asm__("FUN_08077774");
void g3_08839618(char *) __asm__("FUN_0804d4b0");
void g4_08839618(char *) __asm__("FUN_085bd820");
void g5_08839618(char *) __asm__("FUN_0804d504");
void g6_08839618(char *) __asm__("FUN_080753b4");
void g7_08839618(char *) __asm__("FUN_091d0e3c");
void g8_08839618(char *) __asm__("FUN_091cc768");
void g9_08839618(char *) __asm__("FUN_0919e0fc");
void ga_08839618(char *) __asm__("FUN_091228f4");
void gb_08839618(char *) __asm__("FUN_091b516c");
void gc_08839618(char *) __asm__("FUN_09141854");

void d08839618(char *self) __asm__("FUN_08839618");
void d08839618(char *self)
{
    char *s5 = self + 72;
    char *s7 = self + 84;
    char *s8 = self + 112;
    *(char **)self = v0_08839618;
    *(char **)(self + 16) = v1_08839618;
    char *t1 = self + 28;
    *(char **)t1 = v2_08839618;
    char *sb = self + 0x8c;
    *(char **)(self + 44) = v3_08839618;
    char *t2 = self + 56;
    char *sc = self + 0xa8;
    *(char **)t2 = v4_08839618;
    *(char **)s5 = v5_08839618;
    s5 += 28;
    *(char **)s7 = v6_08839618;
    *(char **)s5 = v7_08839618;
    *(char **)s8 = v8_08839618;
    register int k __asm__("r0") = 0x80;
    *(char **)(self + k) = v9_08839618;
    k += 28;
    *(char **)sb = va_08839618;
    *(char **)(self + k) = vb_08839618;
    *(char **)sc = vc_08839618;
    {
        CHBTrace trace(&trace08839618);
        trace.info(msg08839618);
        char *p = *(char **)(self + 0x308);
        if (p)
            (*(void (**)(char *))(*(char **)p + 4))(p);
    }
    g1_08839618(self + 0x2e8);
    void (*f)(char *) = g2_08839618;
    f(self + 0x2e4);
    g3_08839618(self + 0x2d4);
    g4_08839618(self + 0x17c);
    g5_08839618(self + 0x168);
    f(self + 0x140);
    g6_08839618(sc);
    g7_08839618(sb);
    g8_08839618(s8);
    g9_08839618(s7);
    ga_08839618(t2);
    gb_08839618(t1);
    gc_08839618(self);
    operator delete(self);
}
