/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9BrowserIdC1Eii=0x08084d62 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9cfc4dc __asm__("d_09cfc4dc");
extern const CHBTraceInfo traceInfo9cfc4d0 __asm__("d_09cfc4d0");
extern const CHBTraceInfo traceInfo9cfc4c4 __asm__("d_09cfc4c4");
extern const CHBTraceInfo traceInfo9cfc2e4 __asm__("d_09cfc2e4");
extern const CHBTraceInfo traceInfo9cfc47c __asm__("d_09cfc47c");
extern const char text965307c[] __asm__("s_0965307c");
extern const char text9654100[] __asm__("s_09654100");
extern const char text9654120[] __asm__("s_09654120");
extern const char text9652998[] __asm__("s_09652998");
extern const char text96529a0[] __asm__("s_096529a0");
extern const char text96541e4[] __asm__("s_096541e4");
extern const char text9653148[] __asm__("s_09653148");

void callSub(void *sub, int n) __asm__("FUN_0881e4e0");

struct CBrowserPresCtrlFlag {
    int m_0[10];
    int m_28;
};

struct BrowserId {
    BrowserId(int a, int b);
    int m_0[4];
};

class CBrowserPresCtrl {
public:
    BrowserId f08814a98() __asm__("FUN_08814a98");
    void f08814460() __asm__("FUN_08814460");
    void f088144b4() __asm__("FUN_088144b4");
    void f08814508() __asm__("FUN_08814508");
    void f08816fb0(const int &a) __asm__("FUN_08816fb0");
    void f08817014(const CHBString &s) __asm__("FUN_08817014");
    void f088172e4(const int &v) __asm__("FUN_088172e4");
    void f08814918() __asm__("FUN_08814918");
    void f08814998() __asm__("FUN_08814998");
    void f08814a18() __asm__("FUN_08814a18");

private:
    char m_0[456];
    char m_1c8[1];
    char m_1c9[0x2a0 - 457];
    int m_2a0;
    char m_2a4[0x4bc - 0x2a4];
    CBrowserPresCtrlFlag m_4bc;
};

void CBrowserPresCtrl::f08814460()
{
    CHBTrace trace(&traceInfo9cfc4dc);
    callSub(m_1c8, 4);
}

void CBrowserPresCtrl::f088144b4()
{
    CHBTrace trace(&traceInfo9cfc4d0);
    callSub(m_1c8, 5);
}

void CBrowserPresCtrl::f08814508()
{
    CHBTrace trace(&traceInfo9cfc4c4);
    trace.error(text965307c);
    callSub(m_1c8, 6);
}

void CBrowserPresCtrl::f08816fb0(const int &a)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    m_2a0 = a;
    trace.info(text9654100, a);
}

void CBrowserPresCtrl::f08817014(const CHBString &s)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    if (trace.isEnabled(64))
        trace.debug(text9654120, s.c_str());
}

void CBrowserPresCtrl::f088172e4(const int &v)
{
    CHBTrace trace(&traceInfo9cfc2e4);
    trace.info(text96541e4, v ? text9652998 : text96529a0);
}

void CBrowserPresCtrl::f08814918()
{
    CHBTrace trace(&traceInfo9cfc47c);
    m_4bc.m_28 = 1;
    if (trace.isEnabled(64))
        trace.debug(text9653148, m_4bc.m_28 ? text9652998 : text96529a0);
}

void CBrowserPresCtrl::f08814998()
{
    CHBTrace trace(&traceInfo9cfc47c);
    m_4bc.m_28 = 0;
    if (trace.isEnabled(64))
        trace.debug(text9653148, m_4bc.m_28 ? text9652998 : text96529a0);
}

void CBrowserPresCtrl::f08814a18()
{
    CHBTrace trace(&traceInfo9cfc47c);
    m_4bc.m_28 = 0;
    if (trace.isEnabled(64))
        trace.debug(text9653148, m_4bc.m_28 ? text9652998 : text96529a0);
}

BrowserId CBrowserPresCtrl::f08814a98()
{
    return BrowserId(1, 0);
}
