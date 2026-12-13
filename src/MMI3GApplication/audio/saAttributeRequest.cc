/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo t0908a1d8 __asm__("d_09d7e640");
extern const char file0908a1d8[] __asm__("d_0998f4a8");
extern const char msgSent0908a1d8[] __asm__("d_0998f4d4");
extern const char msgKept0908a1d8[] __asm__("d_0998f4e0");

struct C0908a1d8;
struct T0908a1d8 {
    void request(unsigned attr, void *listener) __asm__("FUN_09125868");
    char m_0[120];
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
};
struct C0908a1d8 {
    void update(unsigned attr, bool valid) __asm__("FUN_086fd020");
    int add(unsigned attr, int n) __asm__("FUN_086fd088");
    const char *name() __asm__("FUN_086fcfd8");
    const char *attrName(unsigned attr) __asm__("FUN_086fd0ec");
    void f(unsigned attr) __asm__("FUN_0908a1d8");
    char m_0[0x94];
    char m_listener[180 - 0x94];
    T0908a1d8 *m_stub;
};

void C0908a1d8::f(unsigned attr)
{
    CHBTrace trace(&t0908a1d8);
    if (!m_stub)
        hbAssertFailed(179, file0908a1d8);
    switch (attr) {
    case 0xc0000000:
        update(0xc0000000, m_stub->m_120 == 2);
        break;
    case 0xc0000001:
        update(0xc0000001, m_stub->m_124 == 2);
        break;
    case 0xc0000002:
        update(0xc0000002, m_stub->m_128 == 2);
        break;
    case 0xc0000003:
        update(0xc0000003, m_stub->m_132 == 2);
        break;
    case 0xc0000004:
        update(0xc0000004, m_stub->m_136 == 2);
        break;
    }
    if (add(attr, 1) == 0) {
        m_stub->request(attr, m_listener);
        trace.info(msgSent0908a1d8, name(), attrName(attr));
    } else
        trace.info(msgKept0908a1d8, name(), attrName(attr));
}
