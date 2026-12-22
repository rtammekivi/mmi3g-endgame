/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char v0_08834c10[] __asm__("d_09660d9c");
extern char v1_08834c10[] __asm__("d_09660e28");
extern char v2_08834c10[] __asm__("d_09660ebc");
extern char v3_08834c10[] __asm__("d_09660ed4");
extern char v4_08834c10[] __asm__("d_09660f1c");
extern const char name_08834c10[] __asm__("s_09661d44");
extern const char msg_08834c10[] __asm__("s_09661d64");
extern const CHBTraceInfo trace08834c10 __asm__("d_09cfd310");
void a_08834c10(int) __asm__("FUN_08075388");
void b_08834c10(int, const char *) __asm__("FUN_091a6264");
void c_08834c10(int, const char *) __asm__("FUN_0895d1e4");
void FUN_08834c10(int) __asm__("FUN_08073e7c");
void e_08834c10(int, int, int *) __asm__("FUN_0814b1e0");

void f08834c10(int self, int arg) __asm__("FUN_08834c10");
void f08834c10(int self, int arg)
{
    a_08834c10(self);
    b_08834c10(self + 20, name_08834c10);
    c_08834c10(self + 48, name_08834c10);
    *(char **)self = v0_08834c10;
    *(char **)(self + 20) = v1_08834c10;
    *(char **)(self + 36) = v2_08834c10;
    *(char **)(self + 48) = v3_08834c10;
    int *p = (int *)(self + 64);
    p[3] = arg;
    *(char **)p = v4_08834c10;
    int list = self + 108;
    p[4] = 0;
    FUN_08834c10(list);
    *(int *)(self + 124 + 12) = 0;
    *(int *)(self + 124 + 16) = 0;
    CHBTrace t(&trace08834c10);
    t.info(msg_08834c10);
    p[6] = 0;
    p[7] = 0;
    p[9] = 0;
    p[8] = 0;
    p[10] = 0;
    int z = 0;
    e_08834c10(list, 0, &z);
}
