/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0890cd78 __asm__("d_09d03ac0");
extern const char msg00890cd78[] __asm__("s_096c3a9c");
extern const char msg10890cd78[] __asm__("s_096c3acc");
extern const char msg20890cd78[] __asm__("s_096c3b00");
extern const char msg30890cd78[] __asm__("s_096c3b28");
extern const char msg40890cd78[] __asm__("s_096c3b5c");
extern const char msg50890cd78[] __asm__("s_096c3b84");
extern const char msg60890cd78[] __asm__("s_096c3bb8");
extern const char msg70890cd78[] __asm__("s_096c3bec");
extern const char msg80890cd78[] __asm__("s_096c3c14");
extern const char msg90890cd78[] __asm__("s_096c3c3c");
extern const char msg100890cd78[] __asm__("s_096c3c74");
extern const char msg110890cd78[] __asm__("s_096c3ca4");
extern const char msg120890cd78[] __asm__("s_096c3ccc");
extern const char msg130890cd78[] __asm__("s_096c3d00");
extern const char msg140890cd78[] __asm__("s_096c3d34");
extern const char msgW0890cd78[] __asm__("s_096c3d64");

class CEng39E {
public:
    void f0890cd78(const long long *a, const int *b) __asm__("FUN_0890cd78");

private:
    char m_0[0x82];
    unsigned short m_B;
    char m_pad84[2];
    unsigned short m_A;
};

void CEng39E::f0890cd78(const long long *a, const int *b)
{
    CHBTrace trace(&trace0890cd78);
    switch (*a) {
    case 0x100050:
        trace.info(msg00890cd78, *b);
        m_A |= 0x1;
        if (*b)
            m_B |= 0x1;
        else
            m_B &= ~0x1;
        break;
    case 0x100051:
        trace.info(msg10890cd78, *b);
        m_A |= 0x2;
        if (*b)
            m_B |= 0x2;
        else
            m_B &= ~0x2;
        break;
    case 0x100052:
        trace.info(msg20890cd78, *b);
        m_A |= 0x4;
        if (*b)
            m_B |= 0x4;
        else
            m_B &= ~0x4;
        break;
    case 0x100053:
        trace.info(msg30890cd78, *b);
        m_A |= 0x8;
        if (*b)
            m_B |= 0x8;
        else
            m_B &= ~0x8;
        break;
    case 0x100054:
        trace.info(msg40890cd78, *b);
        m_A |= 0x10;
        if (*b)
            m_B |= 0x10;
        else
            m_B &= ~0x10;
        break;
    case 0x100055:
        trace.info(msg50890cd78, *b);
        m_A |= 0x20;
        if (*b)
            m_B |= 0x20;
        else
            m_B &= ~0x20;
        break;
    case 0x100056:
        trace.info(msg60890cd78, *b);
        m_A |= 0x40;
        if (*b)
            m_B |= 0x40;
        else
            m_B &= ~0x40;
        break;
    case 0x100057:
        trace.info(msg70890cd78, *b);
        m_A |= 0x80;
        if (*b)
            m_B |= 0x80;
        else
            m_B &= ~0x80;
        break;
    case 0x100058:
        trace.info(msg80890cd78, *b);
        m_A |= 0x100;
        if (*b)
            m_B |= 0x100;
        else
            m_B &= ~0x100;
        break;
    case 0x100059:
        trace.info(msg90890cd78, *b);
        m_A |= 0x200;
        if (*b)
            m_B |= 0x200;
        else
            m_B &= ~0x200;
        break;
    case 0x10005a:
        trace.info(msg100890cd78, *b);
        m_A |= 0x400;
        if (*b)
            m_B |= 0x400;
        else
            m_B &= ~0x400;
        break;
    case 0x10005b:
        trace.info(msg110890cd78, *b);
        m_A |= 0x800;
        if (*b)
            m_B |= 0x800;
        else
            m_B &= ~0x800;
        break;
    case 0x10005c:
        trace.info(msg120890cd78, *b);
        m_A |= 0x1000;
        if (*b)
            m_B |= 0x1000;
        else
            m_B &= ~0x1000;
        break;
    case 0x10005d:
        trace.info(msg130890cd78, *b);
        m_A |= 0x2000;
        if (*b)
            m_B |= 0x2000;
        else
            m_B &= ~0x2000;
        break;
    case 0x10005e:
        trace.info(msg140890cd78, *b);
        m_A |= 0x4000;
        if (*b)
            m_B |= 0x4000;
        else
            m_B &= ~0x4000;
        break;
    default:
        trace.warning(msgW0890cd78, *a);
        break;
    }
    m_B &= 0x7fff;
}
