/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char sourceFile[] __asm__("s_09656800");
extern const CHBTraceInfo traceInfo9cfc71c __asm__("d_09cfc71c");
extern const char text9656834[] __asm__("s_09656834");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFailed2(int line, const char *file) __asm__("FUN_08084d14");

class CBrowserFSM;

class CBrowserFSMOwner {
public:
    void attach(CBrowserFSM *fsm) __asm__("FUN_0881a46c");

private:
    int m_0;
    CBrowserFSM *m_4;
};

class CBrowserFSM {
public:
    void run() __asm__("FUN_0881a6b0");
    void step(int a) __asm__("FUN_0881a4d8");

private:
    char m_0[32];
    CBrowserFSMOwner *m_20;
    char m_24[0xa4 - 0x24];
    int m_a4;
    int m_a8;
};

void CBrowserFSMOwner::attach(CBrowserFSM *fsm)
{
    if (m_4 != 0 && fsm != m_4) {
        hbAssertFailed2(305, sourceFile);
        return;
    }
    m_4 = fsm;
}

void CBrowserFSM::run()
{
    CHBTrace trace(&traceInfo9cfc71c);
    if (m_a4 != 31) {
        hbAssertFailed(224, sourceFile);
    } else {
        trace.info(text9656834);
        m_20->attach(this);
        m_a8 = 1;
        step(0);
        m_a8 = 0;
    }
}
