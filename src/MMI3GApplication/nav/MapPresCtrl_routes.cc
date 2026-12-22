/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CRouteStyleC1Eiii=0x08d669fe _ZN15CRouteStyleListC1Ev=0x08110bac _ZN15CRouteStyleListD1Ev=0x08111b44 __fpscr_values=0x09a61230 */
#include "MapPresCtrl.h"

void requestUpdate(MapPresCtrl *controller, unsigned int id) __asm__("FUN_09062878");

extern const CHBTraceInfo traceZoomListIndex __asm__("d_09ce0494");
extern const CHBTraceInfo traceRouteStyles __asm__("d_09ce0440");
extern const char sMapPresCtrlUpdateZoomListIndexDZoomlevelRoundedToF[] __asm__("s_0955f384");
extern const char sMapPresCtrlUpdateZoomListIndexD[] __asm__("s_0955f3c4");
extern const char sMapPresCtrlRGIsActiveMakeCurrentRouteVisibleZoomable[] __asm__("s_0955f9ec");
extern const char sMapPresCtrlRGStopedMakeRoutesInvisibleNotZoomable[] __asm__("s_0955fa40");

void MapPresCtrl::updateZoomListIndex(const int &index, const int &status)
{
    CHBTrace trace(&traceZoomListIndex);
    if (status != 2) {
        requestUpdate(this, 0xc000000a);
    } else {
        if (index == -1 && m_app->m_status == 2 && m_app->m_maximumZoomStatus == 2) {
            const CScaleList &scales = m_app->m_scales;
            float maximumZoom = m_app->m_maximumZoom;
            for (int i = 0; i < scales.m_count; i++) {
                if (scales[i] >= maximumZoom) {
                    trace.info(sMapPresCtrlUpdateZoomListIndexDZoomlevelRoundedToF, i, scales[i]);
                    updateZoomIndex(i);
                    break;
                }
            }
        } else {
            trace.info(sMapPresCtrlUpdateZoomListIndexD, index);
            updateZoomIndex(index);
        }
        updateStatus();
    }
}

void MapPresCtrl::updateRouteStyles()
{
    int isZoomable = 0;
    CHBTrace trace(&traceRouteStyles);
    CRouteStyleList styles;
    if (m_locations.isGuidanceActive()) {
        trace.info(sMapPresCtrlRGIsActiveMakeCurrentRouteVisibleZoomable);
        styles.append(CRouteStyle(1, 1, 1));
        styles.append(CRouteStyle(3, 1, 0));
        styles.append(CRouteStyle(2, 1, 1));
        styles.append(CRouteStyle(4, 0, 0));
        styles.append(CRouteStyle(5, 1, 0));
        if (m_mode == 0)
            isZoomable = 1;
    } else {
        trace.info(sMapPresCtrlRGStopedMakeRoutesInvisibleNotZoomable);
        styles.append(CRouteStyle(1, 0, 0));
        styles.append(CRouteStyle(3, 0, 0));
        styles.append(CRouteStyle(2, 0, 0));
        styles.append(CRouteStyle(4, 0, 1));
        styles.append(CRouteStyle(5, 0, 0));
    }
    setRouteStyles(styles, 0, isZoomable);
}
