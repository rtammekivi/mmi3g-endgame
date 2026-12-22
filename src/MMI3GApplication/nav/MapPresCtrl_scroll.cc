/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
#include "MapPresCtrl.h"

double _LSin(double angle, unsigned quadrant) __asm__("FUN_0804c32c");

inline double sinl(double angle)
{
    return _LSin(angle, 0);
}

inline double cosl(double angle)
{
    return _LSin(angle, 1);
}

inline float radians(unsigned short degrees)
{
    return degrees * 3.1415927f / 180.0f;
}

extern const CHBTraceInfo traceScroll __asm__("d_09ce0494");
extern const char s_moreEventsThanExpected[] __asm__("s_0955ec30");
extern const char s_useCustomParameter[] __asm__("s_0955ec6c");
extern const char s_settingScrollSpeed[] __asm__("s_0955eca8");
extern const char s_useMapViewerScrolling[] __asm__("s_0955ecf8");

void MapPresCtrl::scroll()
{
    CHBTrace trace(&traceScroll);
    if (m_scrollTicks > 2) {
        trace.warning(s_moreEventsThanExpected);
        m_scrollTicks = 2;
    }
    const CScrollSettings &settings = m_scrollSettings;
    CScrollStep step;
    if (settings.isCustom()) {
        trace.info(s_useCustomParameter);
        double speed = 0.0;
        switch (m_scrollTicks) {
        case 0:
            speed = settings.startSpeed();
            break;
        case 1:
            speed = settings.middleSpeed();
            break;
        case 2:
            speed = settings.fullSpeed();
            break;
        }
        double distance = m_scrollSettings.m_interval * speed / 1000.0;
        step.clear();
        step.m_x = roundToInt(distance * sinl(radians(m_scrollDirection)));
        step.m_y = roundToInt(distance * cosl(radians(m_scrollDirection)));
        if (step.m_x == 0 && step.m_y == 0) {
            if (sinl(radians(m_scrollDirection)) > 0.1)
                step.m_x = 1;
            else if (sinl(radians(m_scrollDirection)) < -0.1)
                step.m_x = -1;
            if (cosl(radians(m_scrollDirection)) > 0.1)
                step.m_y = 1;
            else if (cosl(radians(m_scrollDirection)) < -0.1)
                step.m_y = -1;
        }
        if (trace.isEnabled(64))
            trace.debug(s_settingScrollSpeed, distance, step.m_x, step.m_y);
        m_scroller->scrollBy(step, m_scrollSettings.m_interval);
    } else {
        trace.info(s_useMapViewerScrolling);
        step.clear();
        step.m_x = (int)(sinl(radians(m_scrollDirection)) * 10.0);
        step.m_y = (int)(cosl(radians(m_scrollDirection)) * 10.0);
        m_scroller->scrollInDirection(m_scrollTicks, step);
    }
}
