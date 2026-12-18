/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo trace0835fe10 __asm__("d_09cd9030");
extern const char s0835fe10a[] __asm__("s_0949377c");
extern const char s0835fe10b[] __asm__("s_0949378c");
extern const char s0835fe10c[] __asm__("s_0949379c");
extern const char s0835fe10d[] __asm__("s_094937a8");
extern const char s0835fe10e[] __asm__("s_094937b8");
extern const char s0835fe10f[] __asm__("s_094937c4");

struct D0835fe10 {
    char m_pad[0x14c];
    int m_14c;
    char m_pad2[0xa14 - 0x150];
    int m_done[6];
    int &done(int i) { return m_done[i]; }
};
class C0835fe10 {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void reset();
    void step(const int *restart) __asm__("FUN_0835fe10");
    void step0() __asm__("FUN_0835faac");
    void step1() __asm__("FUN_0835f2fc");
    void step2() __asm__("FUN_0835f348");
    void step3() __asm__("FUN_0835f3c4");
    void step4() __asm__("FUN_0835fb14");
    void step5() __asm__("FUN_0835fd04");
    D0835fe10 *m_4;
};

void C0835fe10::step(const int *restart)
{
    CHBTrace trace(&trace0835fe10);
    if (*restart)
        reset();
    if (m_4->m_14c && !m_4->done(0)) {
        trace.info(s0835fe10a);
        m_4->done(0) = 1;
        step0();
        return;
    }
    if (!m_4->done(1)) {
        trace.info(s0835fe10b);
        m_4->done(1) = 1;
        step1();
        return;
    }
    if (!m_4->done(2)) {
        trace.info(s0835fe10c);
        m_4->done(2) = 1;
        step2();
        return;
    }
    if (!m_4->done(3)) {
        trace.info(s0835fe10d);
        m_4->done(3) = 1;
        step3();
        return;
    }
    if (!m_4->done(4)) {
        trace.info(s0835fe10e);
        m_4->done(4) = 1;
        step4();
        return;
    }
    bool todo = !m_4->done(5);
    if (todo) {
        trace.info(s0835fe10f);
        m_4->done(5) = 1;
        step5();
        return;
    }
    return;
}
