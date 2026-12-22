/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#include "CGGdbRoutePosition.h"

enum { MinimumInterval = 25, MaximumInterval = 5000 };

void CGGdbRoutePosition::onClose()
{
    CGnTraceNull trace;
    m_isActive = 0;
    if (m_timer.isRunning())
        m_timer.stop();
}

void CGGdbRoutePosition::setSpeed(int speed)
{
    CGnTraceNull trace;
    m_speed = speed;
    if (m_interval)
        m_distance = m_speed * m_interval / 1000;
    else
        m_distance = 0;
}

void CGGdbRoutePosition::setUpdateFrequency(unsigned interval)
{
    CGnTraceNull trace;
    if (interval < MinimumInterval)
        interval = MinimumInterval;
    if (interval > MaximumInterval)
        interval = MaximumInterval;
    m_interval = interval;
    if (m_isActive) {
        m_timer.start(interval, -1);
        setSpeed(m_speed);
    }
}
