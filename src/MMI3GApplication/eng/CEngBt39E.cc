/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0890d2ac __asm__("d_09d03b14");
extern const char msg00890d2ac[] __asm__("s_096c3dbc");
extern const char msg10890d2ac[] __asm__("s_096c3de4");
extern const char msg20890d2ac[] __asm__("s_096c3e10");
extern const char msg30890d2ac[] __asm__("s_096c3e2c");
extern const char msg40890d2ac[] __asm__("s_096c3e48");
extern const char msg50890d2ac[] __asm__("s_096c3e70");
extern const char msg60890d2ac[] __asm__("s_096c3e8c");
extern const char msg70890d2ac[] __asm__("s_096c3eb4");
extern const char msg80890d2ac[] __asm__("s_096c3edc");
extern const char msg90890d2ac[] __asm__("s_096c3ef8");
extern const char msg100890d2ac[] __asm__("s_096c3f14");
extern const char msg110890d2ac[] __asm__("s_096c3f34");
extern const char msg120890d2ac[] __asm__("s_096c3f60");
extern const char msg130890d2ac[] __asm__("s_096c3f80");
extern const char msg140890d2ac[] __asm__("s_096c3fa8");
extern const char msg150890d2ac[] __asm__("s_096c3fc8");
extern const char msg160890d2ac[] __asm__("s_096c3ff4");
extern const char msg170890d2ac[] __asm__("s_096c4020");
extern const char msg180890d2ac[] __asm__("s_096c4040");
extern const char msg190890d2ac[] __asm__("s_096c4064");
extern const char msg200890d2ac[] __asm__("s_096c4094");
extern const char msg210890d2ac[] __asm__("s_096c40c0");
extern const char msg220890d2ac[] __asm__("s_096c40e8");
extern const char msg230890d2ac[] __asm__("s_096c4114");
extern const char msg240890d2ac[] __asm__("s_096c4140");
extern const char msg270890d2ac[] __asm__("s_096c41dc");
extern const char msg310890d2ac[] __asm__("s_096c424c");
extern const char msgS0890d2ac[] __asm__("s_096c41ac");
extern const char msgW0890d2ac[] __asm__("s_096c42b0");

class CEng39F {
public:
    void f0890d2ac(const long long *a) __asm__("FUN_0890d2ac");

private:
    char m_0[0x74];
    unsigned m_74;
};

void CEng39F::f0890d2ac(const long long *a)
{
    CHBTrace trace(&trace0890d2ac);
    switch (*a) {
    case 0x100010:
        trace.info(msg00890d2ac);
        m_74 |= 0x1;
        break;
    case 0x100011:
        trace.info(msg10890d2ac);
        m_74 |= 0x2;
        break;
    case 0x100012:
        trace.info(msg20890d2ac);
        m_74 |= 0x4;
        break;
    case 0x100013:
        trace.info(msg30890d2ac);
        m_74 |= 0x8;
        break;
    case 0x100014:
        trace.info(msg40890d2ac);
        m_74 |= 0x10;
        break;
    case 0x100015:
        trace.info(msg50890d2ac);
        m_74 |= 0x20;
        break;
    case 0x100016:
        trace.info(msg60890d2ac);
        m_74 |= 0x40;
        break;
    case 0x100017:
        trace.info(msg70890d2ac);
        m_74 |= 0x80;
        break;
    case 0x100018:
        trace.info(msg80890d2ac);
        m_74 |= 0x100;
        break;
    case 0x100019:
        trace.info(msg90890d2ac);
        m_74 |= 0x200;
        break;
    case 0x10001a:
        trace.info(msg100890d2ac);
        m_74 |= 0x400;
        break;
    case 0x10001b:
        trace.info(msg110890d2ac);
        m_74 |= 0x800;
        break;
    case 0x10001c:
        trace.info(msg120890d2ac);
        m_74 |= 0x1000;
        break;
    case 0x10001d:
        trace.info(msg130890d2ac);
        m_74 |= 0x2000;
        break;
    case 0x10001e:
        trace.info(msg140890d2ac);
        m_74 |= 0x4000;
        break;
    case 0x10001f:
        trace.info(msg150890d2ac);
        m_74 |= 0x8000;
        break;
    case 0x100020:
        trace.info(msg160890d2ac);
        m_74 |= 0x10000;
        break;
    case 0x100021:
        trace.info(msg170890d2ac);
        m_74 |= 0x20000;
        break;
    case 0x100022:
        trace.info(msg180890d2ac);
        m_74 |= 0x40000;
        break;
    case 0x100023:
        trace.info(msg190890d2ac);
        m_74 |= 0x80000;
        break;
    case 0x100024:
        trace.info(msg200890d2ac);
        m_74 |= 0x100000;
        break;
    case 0x100025:
        trace.info(msg210890d2ac);
        m_74 |= 0x200000;
        break;
    case 0x100026:
        trace.info(msg220890d2ac);
        m_74 |= 0x400000;
        break;
    case 0x100027:
        trace.info(msg230890d2ac);
        m_74 |= 0x800000;
        break;
    case 0x100028:
        trace.info(msg240890d2ac, m_74, 0x1000000u);
        m_74 |= 0x1000000u;
        trace.info(msgS0890d2ac, m_74);
        break;
    case 0x10002b:
        trace.info(msg270890d2ac, m_74, 0x8000000u);
        m_74 |= 0x8000000u;
        trace.info(msgS0890d2ac, m_74);
        break;
    case 0x10002f:
        trace.info(msg310890d2ac, m_74, 0x80000000u);
        m_74 |= 0x80000000u;
        trace.info(msgS0890d2ac, m_74);
        break;
    default:
        trace.warning(msgW0890d2ac, *a);
        break;
    }
}
