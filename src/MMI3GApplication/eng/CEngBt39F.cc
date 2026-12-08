/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0890c350 __asm__("d_09d03b08");
extern const char msg0890c350[] __asm__("s_096c3114");
extern const char msg00890c350[] __asm__("s_096c3140");
extern const char msg10890c350[] __asm__("s_096c316c");
extern const char msg20890c350[] __asm__("s_096c319c");
extern const char msg30890c350[] __asm__("s_096c31c0");
extern const char msg40890c350[] __asm__("s_096c31e4");
extern const char msg50890c350[] __asm__("s_096c3210");
extern const char msg60890c350[] __asm__("s_096c3234");
extern const char msg70890c350[] __asm__("s_096c3260");
extern const char msg80890c350[] __asm__("s_096c328c");
extern const char msg90890c350[] __asm__("s_096c32b0");
extern const char msg100890c350[] __asm__("s_096c32d4");
extern const char msg110890c350[] __asm__("s_096c32f8");
extern const char msg120890c350[] __asm__("s_096c332c");
extern const char msg130890c350[] __asm__("s_096c3350");
extern const char msg140890c350[] __asm__("s_096c337c");
extern const char msg150890c350[] __asm__("s_096c33a0");
extern const char msg160890c350[] __asm__("s_096c33d0");
extern const char msg170890c350[] __asm__("s_096c3404");
extern const char msg180890c350[] __asm__("s_096c342c");
extern const char msg190890c350[] __asm__("s_096c3454");
extern const char msg200890c350[] __asm__("s_096c3488");
extern const char msg210890c350[] __asm__("s_096c34b8");
extern const char msg220890c350[] __asm__("s_096c34e4");
extern const char msg230890c350[] __asm__("s_096c3514");
extern const char msg240890c350[] __asm__("s_096c3544");
extern const char msg270890c350[] __asm__("s_096c3648");
extern const char msg310890c350[] __asm__("s_096c36c0");
extern const char msgSet0890c350[] __asm__("s_096c35b4");
extern const char msgClr0890c350[] __asm__("s_096c35e4");
extern const char msgEnd0890c350[] __asm__("s_096c3618");
extern const char msgW0890c350[] __asm__("s_096c372c");

class CEng39G {
public:
    void f0890c350(const long long *a, const int *b) __asm__("FUN_0890c350");

private:
    char m_0[0x70];
    unsigned m_70;
    char m_74[4];
    unsigned m_78;
};

void CEng39G::f0890c350(const long long *a, const int *b)
{
    CHBTrace trace(&trace0890c350);
    trace.info(msg0890c350, m_70);
    switch (*a) {
    case 0x100010:
        trace.info(msg00890c350, *b);
        m_78 |= 0x1u;
        if (*b)
            m_70 |= 0x1u;
        else
            m_70 &= ~0x1u;
        break;
    case 0x100011:
        trace.info(msg10890c350, *b);
        m_78 |= 0x2u;
        if (*b)
            m_70 |= 0x2u;
        else
            m_70 &= ~0x2u;
        break;
    case 0x100012:
        trace.info(msg20890c350, *b);
        m_78 |= 0x4u;
        if (*b)
            m_70 |= 0x4u;
        else
            m_70 &= ~0x4u;
        break;
    case 0x100013:
        trace.info(msg30890c350, *b);
        m_78 |= 0x8u;
        if (*b)
            m_70 |= 0x8u;
        else
            m_70 &= ~0x8u;
        break;
    case 0x100014:
        trace.info(msg40890c350, *b);
        m_78 |= 0x10u;
        if (*b)
            m_70 |= 0x10u;
        else
            m_70 &= ~0x10u;
        break;
    case 0x100015:
        trace.info(msg50890c350, *b);
        m_78 |= 0x20u;
        if (*b)
            m_70 |= 0x20u;
        else
            m_70 &= ~0x20u;
        break;
    case 0x100016:
        trace.info(msg60890c350, *b);
        m_78 |= 0x40u;
        if (*b)
            m_70 |= 0x40u;
        else
            m_70 &= ~0x40u;
        break;
    case 0x100017:
        trace.info(msg70890c350, *b);
        m_78 |= 0x80u;
        if (*b)
            m_70 |= 0x80u;
        else
            m_70 &= ~0x80u;
        break;
    case 0x100018:
        trace.info(msg80890c350, *b);
        m_78 |= 0x100u;
        if (*b)
            m_70 |= 0x100u;
        else
            m_70 &= ~0x100u;
        break;
    case 0x100019:
        trace.info(msg90890c350, *b);
        m_78 |= 0x200u;
        if (*b)
            m_70 |= 0x200u;
        else
            m_70 &= ~0x200u;
        break;
    case 0x10001a:
        trace.info(msg100890c350, *b);
        m_78 |= 0x400u;
        if (*b)
            m_70 |= 0x400u;
        else
            m_70 &= ~0x400u;
        break;
    case 0x10001b:
        trace.info(msg110890c350, *b);
        m_78 |= 0x800u;
        if (*b)
            m_70 |= 0x800u;
        else
            m_70 &= ~0x800u;
        break;
    case 0x10001c:
        trace.info(msg120890c350, *b);
        m_78 |= 0x1000u;
        if (*b)
            m_70 |= 0x1000u;
        else
            m_70 &= ~0x1000u;
        break;
    case 0x10001d:
        trace.info(msg130890c350, *b);
        m_78 |= 0x2000u;
        if (*b)
            m_70 |= 0x2000u;
        else
            m_70 &= ~0x2000u;
        break;
    case 0x10001e:
        trace.info(msg140890c350, *b);
        m_78 |= 0x4000u;
        if (*b)
            m_70 |= 0x4000u;
        else
            m_70 &= ~0x4000u;
        break;
    case 0x10001f:
        trace.info(msg150890c350, *b);
        m_78 |= 0x8000u;
        if (*b)
            m_70 |= 0x8000u;
        else
            m_70 &= ~0x8000u;
        break;
    case 0x100020:
        trace.info(msg160890c350, *b);
        m_78 |= 0x10000u;
        if (*b)
            m_70 |= 0x10000u;
        else
            m_70 &= ~0x10000u;
        break;
    case 0x100021:
        trace.info(msg170890c350, *b);
        m_78 |= 0x20000u;
        if (*b)
            m_70 |= 0x20000u;
        else
            m_70 &= ~0x20000u;
        break;
    case 0x100022:
        trace.info(msg180890c350, *b);
        m_78 |= 0x40000u;
        if (*b)
            m_70 |= 0x40000u;
        else
            m_70 &= ~0x40000u;
        break;
    case 0x100023:
        trace.info(msg190890c350, *b);
        m_78 |= 0x80000u;
        if (*b)
            m_70 |= 0x80000u;
        else
            m_70 &= ~0x80000u;
        break;
    case 0x100024:
        trace.info(msg200890c350, *b);
        m_78 |= 0x100000u;
        if (*b)
            m_70 |= 0x100000u;
        else
            m_70 &= ~0x100000u;
        break;
    case 0x100025:
        trace.info(msg210890c350, *b);
        m_78 |= 0x200000u;
        if (*b)
            m_70 |= 0x200000u;
        else
            m_70 &= ~0x200000u;
        break;
    case 0x100026:
        trace.info(msg220890c350, *b);
        m_78 |= 0x400000u;
        if (*b)
            m_70 |= 0x400000u;
        else
            m_70 &= ~0x400000u;
        break;
    case 0x100027:
        trace.info(msg230890c350, *b);
        m_78 |= 0x800000u;
        if (*b)
            m_70 |= 0x800000u;
        else
            m_70 &= ~0x800000u;
        break;
    case 0x100028:
        trace.info(msg240890c350, *b, m_78, 0x1000000u);
        m_78 |= 0x1000000u;
        if (*b) {
            trace.info(msgSet0890c350, m_70);
            m_70 |= 0x1000000u;
            trace.info(msgSet0890c350, m_70);
        } else {
            trace.info(msgClr0890c350, m_70);
            m_70 &= ~0x1000000u;
            trace.info(msgClr0890c350, m_70);
        }
        trace.info(msgEnd0890c350, m_78);
        break;
    case 0x10002b:
        trace.info(msg270890c350, *b, m_78, 0x8000000u);
        m_78 |= 0x8000000u;
        if (*b) {
            trace.info(msgSet0890c350, m_70);
            m_70 |= 0x8000000u;
            trace.info(msgSet0890c350, m_70);
        } else {
            trace.info(msgClr0890c350, m_70);
            m_70 &= ~0x8000000u;
            trace.info(msgClr0890c350, m_70);
        }
        trace.info(msgEnd0890c350, m_78);
        break;
    case 0x10002f:
        trace.info(msg310890c350, *b, m_78, 0x8000000u);
        m_78 |= 0x80000000u;
        if (*b) {
            trace.info(msgSet0890c350, m_70);
            m_70 |= 0x80000000u;
            trace.info(msgSet0890c350, m_70);
        } else {
            trace.info(msgClr0890c350, (m_70 &= 0x7fffffffu));
            trace.info(msgClr0890c350, m_70);
        }
        trace.info(msgEnd0890c350, m_78);
        break;
    default:
        trace.warning(msgW0890c350, *a);
        break;
    }
    m_70 &= 0x89ffffffu;
}
