/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo t09092cc0 __asm__("d_09d7e6b0");
extern const char file09092cc0[] __asm__("d_09991830");
extern const char msg09092cc0[] __asm__("d_0999293c");
extern const char on09092cc0[] __asm__("d_09992930");
extern const char off09092cc0[] __asm__("d_09992934");

struct P09092cc0 {
    int m_0;
};
struct M09092cc0 {
    void send() __asm__("FUN_0909294c");
    short m_id;
    short m_code;
    const P09092cc0 *m_p;
    char m_8[56];
};
struct C09092cc0 {
    const char *name() __asm__("FUN_086fcfd8");
    short id() __asm__("FUN_086fcf76");
    void f(const P09092cc0 *p, int flag) __asm__("FUN_09092cc0");
};

void C09092cc0::f(const P09092cc0 *p, int flag)
{
    CHBTrace trace(&t09092cc0);
    if (!p)
        hbAssertFailed(200, file09092cc0);
    int value = p->m_0;
    trace.info(msg09092cc0, name(), value, flag ? on09092cc0 : off09092cc0);
    M09092cc0 m;
    m.m_p = p;
    m.m_code = flag ? 0x9000 : 0x9001;
    m.m_id = id();
    m.send();
}
