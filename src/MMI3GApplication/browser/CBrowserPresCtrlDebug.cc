/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int getValue(void *p) __asm__("FUN_0881f348");

extern const CHBTraceInfo traceInfo9cfc464 __asm__("d_09cfc464");
extern const char text9653950[] __asm__("s_09653950");
void call08815880(void *p) __asm__("FUN_0881d210");
extern const CHBTraceInfo traceInfo9cfc458 __asm__("d_09cfc458");
extern const char text9653970[] __asm__("s_09653970");
void call088158f8(void *p) __asm__("FUN_0881cf30");
extern const CHBTraceInfo traceInfo9cfc440 __asm__("d_09cfc440");
extern const char text96539b4[] __asm__("s_096539b4");
void call088159ac(void *p) __asm__("FUN_0881cac4");
extern const CHBTraceInfo traceInfo9cfc434 __asm__("d_09cfc434");
extern const char text96539cc[] __asm__("s_096539cc");
void call08815a24(void *p) __asm__("FUN_0881c950");
extern const CHBTraceInfo traceInfo9cfc3bc __asm__("d_09cfc3bc");
extern const char text9653b80[] __asm__("s_09653b80");
void call08815fd8(void *p) __asm__("FUN_0881db94");
extern const CHBTraceInfo traceInfo9cfc3a4 __asm__("d_09cfc3a4");
extern const char text9653bb4[] __asm__("s_09653bb4");
void call088160d0(void *p) __asm__("FUN_0881d7b8");
extern const CHBTraceInfo traceInfo9cfc398 __asm__("d_09cfc398");
extern const char text9653bd4[] __asm__("s_09653bd4");
void call08816148(void *p) __asm__("FUN_0881d6cc");
extern const CHBTraceInfo traceInfo9cfc380 __asm__("d_09cfc380");
extern const char text9653c14[] __asm__("s_09653c14");
void call08816240(void *p) __asm__("FUN_0881d380");

class CBrowserPresCtrl {
public:
    void f08815880() __asm__("FUN_08815880");
    void f088158f8() __asm__("FUN_088158f8");
    void f088159ac() __asm__("FUN_088159ac");
    void f08815a24() __asm__("FUN_08815a24");
    void f08815fd8() __asm__("FUN_08815fd8");
    void f088160d0() __asm__("FUN_088160d0");
    void f08816148() __asm__("FUN_08816148");
    void f08816240() __asm__("FUN_08816240");

private:
    char m_0[456];
    char m_1c8[1];
    char m_1c9[0x438 - 457];
    char m_438[1];
};

void CBrowserPresCtrl::f08815880()
{
    CHBTrace trace(&traceInfo9cfc464);
    if (trace.isEnabled(64))
        trace.debug(text9653950, getValue(m_438));
    call08815880(m_1c8);
}

void CBrowserPresCtrl::f088158f8()
{
    CHBTrace trace(&traceInfo9cfc458);
    if (trace.isEnabled(64))
        trace.debug(text9653970, getValue(m_438));
    call088158f8(m_1c8);
}

void CBrowserPresCtrl::f088159ac()
{
    CHBTrace trace(&traceInfo9cfc440);
    if (trace.isEnabled(64))
        trace.debug(text96539b4, getValue(m_438));
    call088159ac(m_1c8);
}

void CBrowserPresCtrl::f08815a24()
{
    CHBTrace trace(&traceInfo9cfc434);
    if (trace.isEnabled(64))
        trace.debug(text96539cc, getValue(m_438));
    call08815a24(m_1c8);
}

void CBrowserPresCtrl::f08815fd8()
{
    CHBTrace trace(&traceInfo9cfc3bc);
    if (trace.isEnabled(64))
        trace.debug(text9653b80, getValue(m_438));
    call08815fd8(m_1c8);
}

void CBrowserPresCtrl::f088160d0()
{
    CHBTrace trace(&traceInfo9cfc3a4);
    if (trace.isEnabled(64))
        trace.debug(text9653bb4, getValue(m_438));
    call088160d0(m_1c8);
}

void CBrowserPresCtrl::f08816148()
{
    CHBTrace trace(&traceInfo9cfc398);
    if (trace.isEnabled(64))
        trace.debug(text9653bd4, getValue(m_438));
    call08816148(m_1c8);
}

void CBrowserPresCtrl::f08816240()
{
    CHBTrace trace(&traceInfo9cfc380);
    if (trace.isEnabled(64))
        trace.debug(text9653c14, getValue(m_438));
    call08816240(m_1c8);
}
