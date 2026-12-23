/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface

#include "CGMapViewportCamera.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRotate __asm__("d_09d8bdd4");
extern const CHBTraceInfo traceProcessTimer __asm__("d_09d8bdc8");
extern const char msgRotate[] __asm__("s_09a16e64");
extern const char msgProcessEvent[] __asm__("s_09a16e7c");

class CGMapView {
public:
    void setRotation(const short &rotation) __asm__("FUN_08d34420");
};

class CGMapRotator : public CHBTimerListener {
public:
    virtual ~CGMapRotator();
    virtual void processTimerEvent() __asm__("FUN_0935eb78");
    virtual void rotate(const short &step, const int &interval) __asm__("FUN_0935ea80");

private:
    void addStep()
    {
        m_rotation += m_step;
        if (m_rotation < -360 || m_rotation > 360)
            m_rotation %= 360;
    }

    CGMapView *m_view;
    CHBTimer m_timer;
    short m_step;
    short m_rotation;
    int m_interval;
    int m_isRotating;
};

void CGMapRotator::rotate(const short &step, const int &interval)
{
    CHBTrace trace(&traceRotate);
    trace.info(msgRotate);
    m_isRotating = 1;
    m_step = step;
    m_interval = interval;
    m_timer.stop();
    addStep();
    m_view->setRotation(m_rotation);
    m_timer.start(m_interval, -1);
}

void CGMapRotator::processTimerEvent()
{
    CHBTrace trace(&traceProcessTimer);
    trace.info(msgProcessEvent);
    addStep();
    m_view->setRotation(m_rotation);
}
