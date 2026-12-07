/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

void operator delete(void *);

extern char vt08834070a[] __asm__("d_09660d9c");
extern char vt08834070b[] __asm__("d_09660e28");
extern char vt08834070c[] __asm__("d_09660ebc");
extern char vt08834070d[] __asm__("d_09660ed4");
extern char vt08834070e[] __asm__("d_09660f1c");
extern const CHBTraceInfo trace08834070 __asm__("d_09cfd304");
extern const char msg08834070[] __asm__("s_09661a04");
void g1_08834070(char *) __asm__("FUN_0804d504");
void g2_08834070(char *) __asm__("FUN_0895d250");
void g3_08834070(char *) __asm__("FUN_091a62d0");
void g4_08834070(char *) __asm__("FUN_080753b4");

void d08834154(char *self) __asm__("FUN_08834154");
void d08834070(char *self) __asm__("FUN_08834070");

void d08834154(char *self)
{
    char *e = self + 64;
    char *b = self + 20;
    char *a = self + 48;
    *(char **)self = vt08834070a;
    *(char **)b = vt08834070b;
    *(char **)(self + 36) = vt08834070c;
    *(char **)a = vt08834070d;
    *(char **)e = vt08834070e;
    {
        CHBTrace trace(&trace08834070);
        trace.info(msg08834070);
    }
    g1_08834070(self + 108);
    g2_08834070(a);
    g3_08834070(b);
    g4_08834070(self);
}

void d08834070(char *self)
{
    char *e = self + 64;
    char *b = self + 20;
    char *a = self + 48;
    *(char **)self = vt08834070a;
    *(char **)b = vt08834070b;
    *(char **)(self + 36) = vt08834070c;
    *(char **)a = vt08834070d;
    *(char **)e = vt08834070e;
    {
        CHBTrace trace(&trace08834070);
        trace.info(msg08834070);
    }
    g1_08834070(self + 108);
    g2_08834070(a);
    g3_08834070(b);
    g4_08834070(self);
    operator delete(self);
}
