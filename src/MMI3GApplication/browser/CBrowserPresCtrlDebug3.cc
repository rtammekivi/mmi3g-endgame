/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int getValue(void *p) __asm__("FUN_0881f348");

extern const CHBTraceInfo traceInfo9cfc5a8 __asm__("d_09cfc5a8");
extern const char text9652e60[] __asm__("s_09652e60");
void call08813848(void *p, int a) __asm__("FUN_08811938");
extern const CHBTraceInfo traceInfo9cfc59c __asm__("d_09cfc59c");
extern const char text9652e74[] __asm__("s_09652e74");
void call088138d4(void *p, int a) __asm__("FUN_08811a08");
extern const CHBTraceInfo traceInfo9cfc56c __asm__("d_09cfc56c");
extern const char text9652eb8[] __asm__("s_09652eb8");
void call08813b7c(void *p, int a, int b) __asm__("FUN_08811744");
extern const CHBTraceInfo traceInfo9cfc560 __asm__("d_09cfc560");
extern const char text9652eb8[] __asm__("s_09652eb8");
void call08813c08(void *p, int a, int b) __asm__("FUN_08811778");

class CBrowserPresCtrl {
public:
    void f08813848() __asm__("FUN_08813848");
    void f088138d4() __asm__("FUN_088138d4");
    void f08813b7c() __asm__("FUN_08813b7c");
    void f08813c08() __asm__("FUN_08813c08");

private:
    char m_0[204];
    char m_cc[1];
    char m_cd[0x29c - 205];
    int m_29c;
    char m_2a0[0x438 - 0x2a0];
    char m_438[1];
};

void CBrowserPresCtrl::f08813848()
{
    CHBTrace trace(&traceInfo9cfc5a8);
    if (trace.isEnabled(64))
        trace.debug(text9652e60, getValue(m_438));
    call08813848(m_cc, m_29c);
}

void CBrowserPresCtrl::f088138d4()
{
    CHBTrace trace(&traceInfo9cfc59c);
    if (trace.isEnabled(64))
        trace.debug(text9652e74, getValue(m_438));
    call088138d4(m_cc, m_29c);
}

void CBrowserPresCtrl::f08813b7c()
{
    CHBTrace trace(&traceInfo9cfc56c);
    if (trace.isEnabled(64))
        trace.debug(text9652eb8, getValue(m_438));
    call08813b7c(m_cc, m_29c, 1);
}

void CBrowserPresCtrl::f08813c08()
{
    CHBTrace trace(&traceInfo9cfc560);
    if (trace.isEnabled(64))
        trace.debug(text9652eb8, getValue(m_438));
    call08813c08(m_cc, m_29c, 1);
}
