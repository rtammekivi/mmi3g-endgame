/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo t0879eb2c __asm__("d_09cf944c");
extern const char ma0879eb2c[] __asm__("s_09600700");
extern const char mb0879eb2c[] __asm__("s_09600748");
extern const char mc0879eb2c[] __asm__("s_09600790");
extern const char md0879eb2c[] __asm__("s_0960079c");
extern const char me0879eb2c[] __asm__("s_096007a0");
extern const char mf0879eb2c[] __asm__("s_09600668");

struct Item0879eb2c {
    Item0879eb2c &operator=(const Item0879eb2c &e) __asm__("FUN_0879ead8");
    int m_0;
    unsigned long long m_4;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    CHBString m_28;
    char m_32[16];
};

class Cls0879eb2c;

struct Sink0879eb2c {
    int start(Cls0879eb2c *owner, const unsigned long long &zero, const unsigned long long &id, const CHBString *name)
        __asm__("FUN_08465f24");
    void fail(const unsigned long long &id, int code, const char *msg) __asm__("FUN_08465c48");
};

class Cls0879eb2c {
public:
    void f(const Item0879eb2c &it) __asm__("FUN_0879eb2c");
    const char *name() __asm__("FUN_0879ea54");
    char m_0[24];
    int m_24;
    Item0879eb2c m_28;
    char m_58[136 - 76];
    Sink0879eb2c *m_88;
};

void Cls0879eb2c::f(const Item0879eb2c &it)
{
    CHBTrace trace(&t0879eb2c);
    if (m_24) {
        trace.error(ma0879eb2c, name());
        return;
    }
    m_24 = 1;
    m_28 = it;
    if (it.m_24 == 1) {
        trace.info(mb0879eb2c, it.m_28.c_str(), it.m_4);
        m_88->start(this, 0ULL, (unsigned long long)it.m_4, &it.m_28);
    } else {
        trace.info(me0879eb2c, it.m_20 ? mc0879eb2c : md0879eb2c, it.m_4);
        m_88->fail((unsigned long long)it.m_4, it.m_12, mf0879eb2c);
    }
}
