/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CMapViewC1Ev=0x09061bd4 _ZN8CMapViewD1Ev=0x09061bfc __fpscr_values=0x09a61230 */
#include "MapPresCtrl.h"

extern const CHBTraceInfo traceViewPort __asm__("d_09ce0488");
extern const char s_updateViewPort[] __asm__("s_0955ef64");
extern const char s_zoomLevelRounded[] __asm__("s_0955ef84");
extern const char s_updateView[] __asm__("s_0955efd8");
extern const char s_updateZoomLevel[] __asm__("s_0955f030");
extern const char s_demoSpeedCommand[] __asm__("s_0955f054");
extern const char s_settingDemoSpeed[] __asm__("s_0955f05c");

void MapPresCtrl::updateViewPort(const SGMapViewPort &viewPort, const int &status)
{
    CHBTrace trace(&traceViewPort);
    if (trace.isEnabled(64))
        trace.debug(s_updateViewPort, viewPort.toString().c_str());
    if (status == 2) {
        CMapView view;
        view.m_longitude = viewPort.m_position.longitude();
        view.m_latitude = viewPort.m_position.latitude();
        view.m_rotation = viewPort.rotation();
        const CMapViewerApp *app = m_app;
        int scalesStatus = app->m_status;
        const CScaleList &scales = app->m_scales;
        if (scalesStatus == 2) {
            for (int i = 0; i < scales.m_count; i++) {
                if (scales[i] >= viewPort.m_scale) {
                    if (m_zoomIndexState != 2 || m_zoomIndex != i) {
                        trace.info(s_zoomLevelRounded, i, scales[i], scales[i] * 1.64666395);
                        view.m_zoomIndex = i;
                        updateZoomIndex(i);
                    }
                    break;
                }
            }
        }
        if (isViewMoving() || m_mode == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_updateView, view.m_longitude, view.m_latitude, view.m_rotation, view.m_zoomIndex);
            updateView(view);
        }
        if (m_rotation != viewPort.rotation()) {
            m_rotation = viewPort.rotation();
            if (isRotationSendable(m_rotationState))
                sendMapRotation();
        }
        float zoom = viewPort.m_scale;
        m_scaleInMetres = (int)(zoom * 0.0033);
        zoom *= 1.64666395f;
        if (zoom != m_zoom) {
            trace.info(s_updateZoomLevel, zoom);
            updateZoom(zoom);
            int speed;
            if (zoom < 49000.0f)
                speed = 1;
            else if (zoom < 990000.0f)
                speed = 3;
            else
                speed = 5;
            if (m_demoSpeed != speed) {
                m_demoSpeed = speed;
                CHBString command;
                command.format(s_demoSpeedCommand, speed);
                trace.info(s_settingDemoSpeed, speed);
                m_locations.sendCommand(command);
            }
        }
    }
}
