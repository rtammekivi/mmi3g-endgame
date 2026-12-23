/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserScrollDataC1ERKiS1_S1_S1_S1_=0x083a3c44 _ZN18CBrowserScrollDataD1Ev=0x083a3c6a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_true[] __asm__("s_094eedd4");
extern const char s_false[] __asm__("s_094eeddc");
extern const char s_updateHorizontal[] __asm__("s_094eef50");
extern const char s_disableHorizontal[] __asm__("s_094eef88");
extern const char s_enableHorizontal[] __asm__("s_094eefc8");
extern const char s_on[] __asm__("s_094ef008");
extern const char s_off[] __asm__("s_094ef00c");
extern const char s_hidden[] __asm__("s_094ef010");
extern const char s_visible[] __asm__("s_094ef018");
extern const char s_drawHorizontal[] __asm__("s_094ef020");
extern const char s_updateVertical[] __asm__("s_094ef04c");
extern const char s_disableVertical[] __asm__("s_094ef084");
extern const char s_enableVertical[] __asm__("s_094ef0c4");
extern const char s_drawVertical[] __asm__("s_094ef104");

extern const CHBTraceInfo traceScroll __asm__("d_09cd99c0");


class CBrowserScrollData {
public:
    CBrowserScrollData(const int &panel, const int &direction, const int &position, const int &offset,
                       const int &extent);
    ~CBrowserScrollData();

private:
    int m_0[5];
};

void postEvent(const CBrowserScrollData &data) __asm__("FUN_083b3e94");
void getHorizontalExtent(int panel, int *position, int *offset, int *extent, int *page) __asm__("FUN_08a11a20");
void getVerticalExtent(int panel, int *position, int *offset, int *extent, int *page) __asm__("FUN_08a11ad0");

void CHBEZUIObserver::updateLayout(void *, unsigned panel)
{
    if (!m_front) {
        hbAssertFailed(1943, s_file);
        return;
    }
    int position;
    int offset;
    int extent;
    int page;
    if (m_front->m_panel == (int)panel) {
        getHorizontalExtent(panel, &position, &offset, &extent, &page);
        if (position != m_horizontalPosition || offset != m_344 || extent != m_horizontalExtent) {
            CHBTrace trace(&traceScroll);
            trace.info(s_updateHorizontal, position, offset, extent, m_horizontalHidden ? s_true : s_false, m_hideHorizontal ? s_true : s_false);
            m_horizontalPosition = position;
            m_344 = offset;
            m_horizontalExtent = extent;
            CBrowserScrollData data(panel, 0, m_horizontalPosition, m_344, m_horizontalExtent);
            postEvent(data);
            if (m_scrollbars == 1) {
                if (position == -1 && offset == -1 && extent == -1) {
                    if (m_hideHorizontal) {
                        if (!m_horizontalHidden) {
                            m_top = 0;
                            m_horizontalHidden = 1;
                            m_height = m_panelHeight;
                            trace.info(s_disableHorizontal, m_left, m_top, m_width, m_height);
                            m_resizePanel = panel;
                        }
                    } else if (m_horizontalHidden) {
                        m_horizontalHidden = 0;
                        if (m_horizontalLocation == 2)
                            m_top = m_horizontalSize;
                        else
                            m_top = 0;
                        m_height = m_panelHeight - m_horizontalSize;
                        trace.info(s_enableHorizontal, m_left, m_top, m_width, m_height);
                        m_resizePanel = panel;
                    }
                } else if (m_horizontalHidden) {
                    m_horizontalHidden = 0;
                    if (m_horizontalLocation == 2)
                        m_top = m_horizontalSize;
                    else
                        m_top = 0;
                    m_height = m_panelHeight - m_horizontalSize;
                    trace.info(s_enableHorizontal, m_left, m_top, m_width, m_height);
                    m_resizePanel = panel;
                }
                if (!m_horizontalHidden && m_horizontalBar) {
                    int hidden = 1;
                    int shown = 0;
                    trace.info(s_drawHorizontal, position, extent, m_scrollRange, !m_horizontalHighlight ? s_on : s_off,
                               m_verticalHidden ? s_hidden : s_visible);
                    m_horizontalBar->update(position, extent, m_scrollRange, m_horizontalHighlight, m_verticalHidden ? hidden : shown);
                }
            }
        }
    }
    if (m_front->m_panel == (int)panel) {
        getVerticalExtent(panel, &position, &offset, &extent, &page);
        if (position != m_verticalPosition || offset != m_356 || extent != m_verticalExtent) {
            CHBTrace trace(&traceScroll);
            m_verticalPosition = position;
            m_356 = offset;
            m_verticalExtent = extent;
            trace.info(s_updateVertical, position, offset, extent, m_verticalHidden ? s_true : s_false, m_hideVertical ? s_true : s_false);
            CBrowserScrollData data(panel, 1, m_verticalPosition, m_356, m_verticalExtent);
            postEvent(data);
            if (m_scrollbars == 1) {
                if (position == -1 && offset == -1 && extent == -1) {
                    if (m_hideVertical) {
                        if (!m_verticalHidden) {
                            m_left = 0;
                            m_verticalHidden = 1;
                            m_width = m_panelWidth;
                            trace.info(s_disableVertical, m_left, m_top, m_width, m_height);
                            m_resizePanel = panel;
                        }
                    } else if (m_verticalHidden) {
                        m_verticalHidden = 0;
                        if (m_verticalLocation == 0)
                            m_left = m_verticalSize;
                        else
                            m_left = 0;
                        m_width = m_panelWidth - m_verticalSize;
                        trace.info(s_enableVertical, m_left, m_top, m_width, m_height);
                        m_resizePanel = panel;
                    }
                } else if (m_verticalHidden) {
                    m_verticalHidden = 0;
                    if (m_verticalLocation == 0)
                        m_left = m_verticalSize;
                    else
                        m_left = 0;
                    m_width = m_panelWidth - m_verticalSize;
                    trace.info(s_enableVertical, m_left, m_top, m_width, m_height);
                    m_resizePanel = panel;
                }
                if (!m_verticalHidden && m_verticalBar) {
                    int hidden = 1;
                    int shown = 0;
                    trace.info(s_drawVertical, position, extent, m_scrollRange, !m_verticalHighlight ? s_on : s_off,
                               m_horizontalHidden ? s_hidden : s_visible);
                    m_verticalBar->update(position, extent, m_scrollRange, m_verticalHighlight, m_horizontalHidden ? hidden : shown);
                }
            }
        }
    }
    if (m_verticalPosition != -1 || m_356 != -1 || m_verticalExtent != -1 || m_horizontalPosition != -1 ||
        m_344 != -1 || m_horizontalExtent != -1)
        checkFocus(panel, 1);
    if (m_focusEnabled && m_focus.m_pending)
        m_focusPanel = panel;
}
