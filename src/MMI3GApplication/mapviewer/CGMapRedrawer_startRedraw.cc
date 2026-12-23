/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivsi3_i4=0x0804a33c */
#pragma interface

#include "CGMapViewportCamera.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStartRedraw __asm__("d_09d8be04");
extern const char msgStartRedraw[] __asm__("s_09a16fa0");

class CGMapRedrawer : public CHBTimerListener {
public:
    virtual ~CGMapRedrawer();
    virtual void processTimerEvent();
    virtual void startRedraw(const unsigned &rate) __asm__("FUN_0935f10c");

private:
    int m_16;
    CHBTimer m_timer;
};

void CGMapRedrawer::startRedraw(const unsigned &rate)
{
    CHBTrace trace(&traceStartRedraw);
    trace.info(msgStartRedraw);
    m_timer.start(1000 / rate, 1);
}
