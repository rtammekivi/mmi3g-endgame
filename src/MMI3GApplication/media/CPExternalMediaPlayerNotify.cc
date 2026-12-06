/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceA __asm__("d_09ce1bac");
extern const CHBTraceInfo traceB __asm__("d_09ce1ba0");
extern const char msgA[] __asm__("s_0958cbc0");
extern const char msgB[] __asm__("s_0958cbe4");

struct CPExternalMediaPlayerListener {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void *p, int result);
    virtual void vf3(void *p, int result);
};

struct CPExternalMediaPlayerMedium {
    char m_0[6];
    short m_6;
};

struct CPExternalMediaPlayerHead {
    char m_4[60];
};

struct CPExternalMediaPlayerTail {
    char m_0[56];
    int m_56;
};

class CPExternalMediaPlayer : public CPExternalMediaPlayerHead, public CPExternalMediaPlayerTail {
public:
    virtual void vf0();
    void notifyA() __asm__("FUN_085d3104");
    void notifyB() __asm__("FUN_085d3184");

private:
    CPExternalMediaPlayerListener *&listener() { return *(CPExternalMediaPlayerListener **)((char *)this + 8); }
    CPExternalMediaPlayerMedium *&medium() { return *(CPExternalMediaPlayerMedium **)((char *)this + 44); }
};

void CPExternalMediaPlayer::notifyA()
{
    CHBTrace trace(&traceA);
    trace.info(msgA);
    int valid = medium()->m_6 != 0x7fff;
    if (valid && m_56)
        listener()->vf2((char *)this + 120, 0);
    else
        listener()->vf2((char *)this + 120, 70);
}

void CPExternalMediaPlayer::notifyB()
{
    CHBTrace trace(&traceB);
    trace.info(msgB);
    int valid = medium()->m_6 != 0x7fff;
    if (valid && m_56)
        listener()->vf3((char *)this + 120, 0);
    else
        listener()->vf3((char *)this + 120, 70);
}
