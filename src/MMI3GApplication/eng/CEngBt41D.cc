/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i08925398 __asm__("d_09d043cc");
extern long long gA08925398 __asm__("d_096d1818");
extern long long gB08925398 __asm__("d_096d1820");
void f1_08925398(char *, char *, char *) __asm__("FUN_08921e70");
void f2_08925398(int, unsigned, char *) __asm__("FUN_09082748");
void f3_08925398(int, char *) __asm__("FUN_090827ec");
void f4_08925398(int) __asm__("FUN_090827c4");
void f5_08925398(char *, long long *) __asm__("FUN_08953b5c");

void f08925398(char *self, long long *m) __asm__("FUN_08925398");
void f08925398(char *self, long long *m)
{
    CHBTrace t(&i08925398);
    switch (*m) {
    case 0x180003: {
        int x = *(int *)(self + 124 + 8);
        *(long long *)(self + 68) = ((long long)x << 32) + gA08925398;
        *(long long *)(self + 48) = *m;
        *(int *)(self + 56) = 2;
        f1_08925398(self + 8, self + 68, self + 48);
        f2_08925398(*(int *)(self + 124 + 8), 0x80000000, self + 100);
        f3_08925398(*(int *)(self + 124 + 8), self + 0x8c);
        break;
    }
    case 0x180004: {
        int x = *(int *)(self + 124 + 8);
        *(long long *)(self + 68) = ((long long)x << 32) + gB08925398;
        *(long long *)(self + 48) = *m;
        *(int *)(self + 56) = 2;
        f1_08925398(self + 8, self + 68, self + 48);
        f2_08925398(*(int *)(self + 124 + 8), 0x80000001, self + 100);
        f2_08925398(*(int *)(self + 124 + 8), 0x80000000, self + 100);
        f4_08925398(*(int *)(self + 124 + 8));
        break;
    }
    case 0x180005: {
        int x = *(int *)(self + 124 + 8);
        *(long long *)(self + 68) = ((long long)x << 32) + gB08925398;
        *(long long *)(self + 48) = *m;
        *(int *)(self + 56) = 2;
        f1_08925398(self + 8, self + 68, self + 48);
        f2_08925398(*(int *)(self + 124 + 8), 0x80000001, self + 100);
        f2_08925398(*(int *)(self + 124 + 8), 0x80000000, self + 100);
        f4_08925398(*(int *)(self + 124 + 8));
        break;
    }
    default:
        *(int *)(self + 64) = 2;
        f5_08925398(self, m);
        break;
    }
}
