/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087a8d84 __asm__("d_09cf97ec");
extern const char s087a8d84[] __asm__("s_09604aa0");

struct Cls087a8d84 {
    void f(void *a) __asm__("FUN_087a8d84");
    void g12() __asm__("FUN_087a6030");
    void g16(void *a) __asm__("FUN_087a60d0");
    void g20(void *a) __asm__("FUN_087a5d2c");
    void g44(void *a) __asm__("FUN_087a6c48");
    void g24(void *a) __asm__("FUN_087a7584");
    void g28(void *a) __asm__("FUN_087a82f0");
    void g36(void *a) __asm__("FUN_087a81a8");
    void g32(void *a) __asm__("FUN_087a8020");
    void g40(void *a) __asm__("FUN_087a5de8");
    void g48(void *a) __asm__("FUN_087a5f40");
    void g52(void *a) __asm__("FUN_087a8bac");
    void g60(void *a) __asm__("FUN_087a67cc");
    void g64(void *a) __asm__("FUN_087a5c58");

    char m_pad0[12];
    void *m_12;
    void *m_16;
    void *m_20;
    void *m_24;
    void *m_28;
    void *m_32;
    void *m_36;
    void *m_40;
    void *m_44;
    void *m_48;
    void *m_52;
    void *m_56;
    void *m_60;
    void *m_64;
};

void Cls087a8d84::f(void *a)
{
    CHBTrace trace(&trace087a8d84);
    int found = 0;
    if (a) {
        if (m_12 == a) {
            g12();
            found = 1;
        }
        if (a == m_16) {
            g16(a);
            found = 1;
        }
        if (m_20 == a) {
            g20(a);
            found = 1;
        }
        if (m_44 == a) {
            g44(a);
            found = 1;
        }
        if (m_24 == a) {
            g24(a);
            found = 1;
        }
        if (m_28 == a) {
            g28(a);
            found = 1;
        }
        if (m_36 == a) {
            g36(a);
            found = 1;
        }
        if (m_32 == a) {
            g32(a);
            found = 1;
        }
        if (m_40 == a) {
            g40(a);
            found = 1;
        }
        if (m_48 == a) {
            g48(a);
            found = 1;
        }
        if (m_52 == a || m_56 == a) {
            g52(a);
            found = 1;
        }
        if (m_60 == a) {
            g60(a);
            found = 1;
        }
        if (m_64 == a) {
            g64(a);
            found = 1;
        }
    }
    if (!found)
        trace.warning(s087a8d84);
}
