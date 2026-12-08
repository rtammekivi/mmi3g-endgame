/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0890d8a8 __asm__("d_09d03acc");
extern const char msg00890d8a8[] __asm__("s_096c45d4");
extern const char msg10890d8a8[] __asm__("s_096c4600");
extern const char msg20890d8a8[] __asm__("s_096c4630");
extern const char msg30890d8a8[] __asm__("s_096c4654");
extern const char msg40890d8a8[] __asm__("s_096c4680");
extern const char msg50890d8a8[] __asm__("s_096c46a4");
extern const char msg60890d8a8[] __asm__("s_096c46d0");
extern const char msg70890d8a8[] __asm__("s_096c46fc");
extern const char msg80890d8a8[] __asm__("s_096c4720");
extern const char msg90890d8a8[] __asm__("s_096c4744");
extern const char msg100890d8a8[] __asm__("s_096c4778");
extern const char msg110890d8a8[] __asm__("s_096c47a4");
extern const char msg120890d8a8[] __asm__("s_096c47c8");
extern const char msg130890d8a8[] __asm__("s_096c47f8");
extern const char msg140890d8a8[] __asm__("s_096c4824");
extern const char msgW0890d8a8[] __asm__("s_096c4850");

class CEng39B {
public:
    void f0890d8a8(const long long *a) __asm__("FUN_0890d8a8");

private:
    char m_0[0x84];
    unsigned short m_84;
};

void CEng39B::f0890d8a8(const long long *a)
{
    CHBTrace trace(&trace0890d8a8);
    switch (*a) {
    case 0x100050:
        trace.info(msg00890d8a8);
        m_84 |= 0x1;
        break;
    case 0x100051:
        trace.info(msg10890d8a8);
        m_84 |= 0x2;
        break;
    case 0x100052:
        trace.info(msg20890d8a8);
        m_84 |= 0x4;
        break;
    case 0x100053:
        trace.info(msg30890d8a8);
        m_84 |= 0x8;
        break;
    case 0x100054:
        trace.info(msg40890d8a8);
        m_84 |= 0x10;
        break;
    case 0x100055:
        trace.info(msg50890d8a8);
        m_84 |= 0x20;
        break;
    case 0x100056:
        trace.info(msg60890d8a8);
        m_84 |= 0x40;
        break;
    case 0x100057:
        trace.info(msg70890d8a8);
        m_84 |= 0x80;
        break;
    case 0x100058:
        trace.info(msg80890d8a8);
        m_84 |= 0x100;
        break;
    case 0x100059:
        trace.info(msg90890d8a8);
        m_84 |= 0x200;
        break;
    case 0x10005a:
        trace.info(msg100890d8a8);
        m_84 |= 0x400;
        break;
    case 0x10005b:
        trace.info(msg110890d8a8);
        m_84 |= 0x800;
        break;
    case 0x10005c:
        trace.info(msg120890d8a8);
        m_84 |= 0x1000;
        break;
    case 0x10005d:
        trace.info(msg130890d8a8);
        m_84 |= 0x2000;
        break;
    case 0x10005e:
        trace.info(msg140890d8a8);
        m_84 |= 0x4000;
        break;
    default:
        trace.warning(msgW0890d8a8, *a);
        break;
    }
}
