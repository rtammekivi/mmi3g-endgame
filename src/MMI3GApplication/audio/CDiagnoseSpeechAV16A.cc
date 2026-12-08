/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti086030f8 __asm__("d_09ce2fa4");
extern const char sa086030f8[] __asm__("s_095a0b94");
extern const char sb086030f8[] __asm__("s_095a0bd8");
extern const char sc086030f8[] __asm__("s_095a0c10");
extern const char sd086030f8[] __asm__("s_095a0c5c");
extern const char se086030f8[] __asm__("s_095a0c90");
void a089eb700(char *self, int p) __asm__("FUN_089eb700");
void b089ead44(char *self) __asm__("FUN_089ead44");
void c089eae48(char *self, int q) __asm__("FUN_089eae48");
int d089eb8a4(char *self) __asm__("FUN_089eb8a4");
void f086030f8(char *self, int p, int q) __asm__("FUN_086030f8");

void f086030f8(char *self, int p, int q)
{
    CHBTrace trace(&ti086030f8);
    trace.info(sa086030f8, p);
    a089eb700(self, p);
    trace.info(sb086030f8);
    b089ead44(self);
    if (q == 0)
        trace.info(sc086030f8);
    else {
        trace.info(sd086030f8);
        c089eae48(self, q);
    }
    trace.info(se086030f8);
    d089eb8a4(self);
}

extern const CHBTraceInfo ti086034b8 __asm__("d_09ce2f38");
extern const char sa086034b8[] __asm__("s_095a0fc4");
extern const char sb086034b8[] __asm__("s_095a0fe0");
extern const char sc086034b8[] __asm__("s_095a1048");
extern const char sd086034b8[] __asm__("s_095a108c");
int a089eb664(char *self, const char *s) __asm__("FUN_089eb664");
int b089eb9f4(char *self, int h, int z) __asm__("FUN_089eb9f4");
int c0804ad68(int h) __asm__("FUN_0804ad68");
int f086034b8(char *self) __asm__("FUN_086034b8");

int f086034b8(char *self)
{
    CHBTrace trace(&ti086034b8);
    int h = a089eb664(self, sa086034b8);
    if (h == 0)
        trace.error(sb086034b8);
    else {
        if (b089eb9f4(self, h, 0) == 0)
            trace.error(sc086034b8);
        if (c0804ad68(h))
            trace.error(sd086034b8);
    }
    return 1;
}

extern const char sa08603618[] __asm__("s_095a1250");
extern const char sb08603618[] __asm__("s_095a1264");
extern const char sc08603618[] __asm__("s_095a126c");
extern const char sd08603618[] __asm__("s_095a12b8");
extern const char se08603618[] __asm__("s_095a12fc");
int g0897a8a0() __asm__("FUN_0897a8a0");
int h08048c60(int h, const char *s, int v) __asm__("FUN_08048c60");
int f08603618(char *self) __asm__("FUN_08603618");

int f08603618(char *self)
{
    CHBTrace trace(&ti086034b8);
    int h = a089eb664(self, sa08603618);
    if (h == 0 || h08048c60(h, sb08603618, g0897a8a0()) != 0)
        trace.error(sc08603618);
    else {
        if (b089eb9f4(self, h, 0) == 0)
            trace.error(sd08603618);
        if (c0804ad68(h))
            trace.error(se08603618);
    }
    return 1;
}
