/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo tiY __asm__("d_09cd90ac");
extern const char msgNoMixer[] __asm__("s_09493dcc");

struct CEvTime;
struct CMixerQueue {
    void post(const int &kind, int value) __asm__("FUN_0834f4bc");
    void postTime(const int &kind, const CEvTime &t) __asm__("FUN_0834f4bc");
};
struct CMixerFallback {
    void report(const unsigned &state) __asm__("FUN_0835cbb0");
};
struct CEvTime {
    CEvTime() { now(); }
    void now() __asm__("FUN_08f6c40c");
    int m_0;
};
struct CMixer {
    char m_0[0x13c];
    int m_13c;
    char m_140[0x6f4 - 0x140];
    CMixerFallback m_6f4;
    char m_6f5[0x89c - 0x6f5];
    CMixerQueue m_89c;
};
struct CMixerCtrl {
    char m_0[144];
    CMixer *m_mixer;
    void set(int value) __asm__("FUN_083634e8");
    void now() __asm__("FUN_08363578");
};

void CMixerCtrl::set(int value)
{
    CHBTrace t(&tiY);
    register CMixer *mixer __asm__("r0") = m_mixer;
    int ready = mixer->m_13c;
    if (ready)
        mixer->m_89c.post(1, value);
    else {
        t.warning(msgNoMixer);
        m_mixer->m_6f4.report(ready);
    }
}

void CMixerCtrl::now()
{
    CHBTrace t(&tiY);
    register CMixer *mixer __asm__("r0") = m_mixer;
    int ready = mixer->m_13c;
    if (ready) {
        int kind = 0;
        CMixerQueue &queue = mixer->m_89c;
        queue.postTime(kind, CEvTime());
    }
    else {
        t.warning(msgNoMixer);
        m_mixer->m_6f4.report(ready);
    }
}
