/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace0890c9d0 __asm__("d_09d03af0");
extern const char msg00890c9d0[] __asm__("s_096c3780");
extern const char msg10890c9d0[] __asm__("s_096c37a8");
extern const char msg20890c9d0[] __asm__("s_096c37d0");
extern const char msg30890c9d0[] __asm__("s_096c37fc");
extern const char msg40890c9d0[] __asm__("s_096c3830");
extern const char msg50890c9d0[] __asm__("s_096c3860");
extern const char msg60890c9d0[] __asm__("s_096c388c");
extern const char msgW0890c9d0[] __asm__("s_096c38c0");

class CEng39C {
public:
    void f0890c9d0(const long long *a, const int *b) __asm__("FUN_0890c9d0");

private:
    char m_0[124];
    unsigned char m_B;
    char m_pad125[1];
    unsigned char m_A;
};

void CEng39C::f0890c9d0(const long long *a, const int *b)
{
    CHBTrace trace(&trace0890c9d0);
    switch (*a) {
    case 0x100030:
        trace.info(msg00890c9d0, *b);
        m_A |= 0x1;
        if (*b)
            m_B |= 0x1;
        else
            m_B &= ~0x1;
        break;
    case 0x100031:
        trace.info(msg10890c9d0, *b);
        m_A |= 0x2;
        if (*b)
            m_B |= 0x2;
        else
            m_B &= ~0x2;
        break;
    case 0x100032:
        trace.info(msg20890c9d0, *b);
        m_A |= 0x4;
        if (*b)
            m_B |= 0x4;
        else
            m_B &= ~0x4;
        break;
    case 0x100033:
        trace.info(msg30890c9d0, *b);
        m_A |= 0x8;
        if (*b)
            m_B |= 0x8;
        else
            m_B &= ~0x8;
        break;
    case 0x100034:
        trace.info(msg40890c9d0, *b);
        m_A |= 0x10;
        if (*b)
            m_B |= 0x10;
        else
            m_B &= ~0x10;
        break;
    case 0x100035:
        trace.info(msg50890c9d0, *b);
        m_A |= 0x20;
        if (*b)
            m_B |= 0x20;
        else
            m_B &= ~0x20;
        break;
    case 0x100036:
        trace.info(msg60890c9d0, *b);
        m_A |= 0x40;
        if (*b)
            m_B |= 0x40;
        else
            m_B &= ~0x40;
        break;
    default:
        trace.warning(msgW0890c9d0, *a);
        break;
    }
    m_B &= 0x7f;
}

extern const CHBTraceInfo trace0890cba8 __asm__("d_09d03ad8");
extern const char msg00890cba8[] __asm__("s_096c3918");
extern const char msg10890cba8[] __asm__("s_096c3954");
extern const char msg20890cba8[] __asm__("s_096c3990");
extern const char msg30890cba8[] __asm__("s_096c39bc");
extern const char msg40890cba8[] __asm__("s_096c39f4");
extern const char msg60890cba8[] __asm__("s_096c3a20");
extern const char msgW0890cba8[] __asm__("s_096c3a48");

class CEng39D {
public:
    void f0890cba8(const long long *a, const int *b) __asm__("FUN_0890cba8");

private:
    char m_0[127];
    unsigned char m_B;
    char m_pad128[1];
    unsigned char m_A;
};

void CEng39D::f0890cba8(const long long *a, const int *b)
{
    CHBTrace trace(&trace0890cba8);
    switch (*a) {
    case 0x100040:
        trace.info(msg00890cba8, *b);
        m_A |= 0x1;
        if (*b)
            m_B |= 0x1;
        else
            m_B &= ~0x1;
        break;
    case 0x100041:
        trace.info(msg10890cba8, *b);
        m_A |= 0x2;
        if (*b)
            m_B |= 0x2;
        else
            m_B &= ~0x2;
        break;
    case 0x100042:
        trace.info(msg20890cba8, *b);
        m_A |= 0x4;
        if (*b)
            m_B |= 0x4;
        else
            m_B &= ~0x4;
        break;
    case 0x100043:
        trace.info(msg30890cba8, *b);
        m_A |= 0x8;
        if (*b)
            m_B |= 0x8;
        else
            m_B &= ~0x8;
        break;
    case 0x100044:
        trace.info(msg40890cba8, *b);
        m_A |= 0x10;
        if (*b)
            m_B |= 0x10;
        else
            m_B &= ~0x10;
        break;
    case 0x100046:
        trace.info(msg60890cba8, *b);
        m_A |= 0x40;
        if (*b)
            m_B |= 0x40;
        else
            m_B &= ~0x40;
        break;
    default:
        trace.warning(msgW0890cba8, *a);
        break;
    }
    m_B &= 0x5f;
}
