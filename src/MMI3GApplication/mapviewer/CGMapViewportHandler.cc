/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc _ZdlPv=0x0807e414 __fpscr_values=0x09a61230 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN21CGMapSizeInfoObserverC2Ev=0x0925a1e0 _ZN21CGMapSizeInfoObserverD2Ev=0x0925a1f8 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN19CGMapViewportCameraC1Ev=0x08d30aa4 _ZN19CGMapViewportCameraC1ERKS_=0x08d30ae8 _ZTV20CGMapViewportHandler=0x09a166c0 _ZN11CHBValueSetIP23CGMapViewportControllerED1Ev=0x0935ca78 _ZN20CGMapViewportHandlerD1Ev=0x0935cfe0 _ZN20CGMapViewportHandlerD0Ev=0x0935cf24 _ZN20CGMapViewportHandlerC1EP21CGMapViewportListenerRK27CGMapViewportControllerList=0x0935cb88 _ZN11CHBValueSetIP23CGMapViewportControllerE6insertERKS1_=0x0935ce94 _ZN11CHBValueSetIP23CGMapViewportControllerEC1Eii=0x0935cc9c _ZThn16_N20CGMapViewportHandlerD1Ev=0x0935cfd4 _ZThn16_N20CGMapViewportHandlerD0Ev=0x0935cf18 _ZThn16_N20CGMapViewportHandler21notifyMapSizeInfoDataERK17CGMapSizeInfoData=0x0935cac4 */
#include "CGMapViewportHandler.h"
#include "CHBTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGMapViewportHandler_cpp[] __asm__("s_09a166ec");
extern const CHBTraceInfo traceSetViewport __asm__("d_09d8bd2c");
extern const CHBTraceInfo traceNotifyMapSize __asm__("d_09d8bd38");
extern const char msgViewport[] __asm__("s_09a1678c");

template <class T> struct CHBValueSet : CHBList<T> {
    CHBValueSet(int allowsDuplicates, int capacity);
    ~CHBValueSet();
    int insert(const T &value);

    int m_allowsDuplicates;
    int m_compare;
};

CGMapViewportHandler::CGMapViewportHandler(CGMapViewportListener *listener,
                                           const CGMapViewportControllerList &controllers)
    : m_profile(0), m_listener(listener), m_updateTime(0), m_isAnimating(0), m_timer(this), m_isLimited(0)
{
    memset(m_controllers, 0, sizeof m_controllers);
    for (int i = 0; i < controllers.m_count; ++i) {
        if (controllers[i].m_id >= ControllerCount)
            hbAssertFailed(68, s_CGMapViewportHandler_cpp);
        else
            m_controllers[controllers[i].m_id] = controllers[i].m_controller;
    }
}

CGMapViewportHandler::~CGMapViewportHandler()
{
    CHBValueSet<CGMapViewportController *> deleted(0, ControllerCount);
    for (unsigned i = 0; i < ControllerCount; ++i) {
        if (deleted.insert(m_controllers[i]))
            delete m_controllers[i];
        m_controllers[i] = 0;
    }
}

void CGMapViewportHandler::setViewport(const CGMapViewportCamera &camera, int isNotified, int isForced)
{
    CHBTrace trace(&traceSetViewport);
    if (trace.isEnabled(64))
        trace.debug(msgViewport, camera.m_rotation, camera.center().x(), camera.center().y(), camera.m_scale,
                    isNotified);
    m_target = camera;
    if (m_isLimited) {
        CGMapViewportPosition center(m_target.center());
        if (center.m_x < m_minX) {
            center.m_x = m_minX;
            m_target.setCenter(center);
        } else if (center.m_x > m_maxX) {
            center.m_x = m_maxX;
            m_target.setCenter(center);
        }
        if (center.m_y < m_minY) {
            center.m_y = m_minY;
            m_target.setCenter(center);
        } else if (center.m_y > m_maxY) {
            center.m_y = m_maxY;
            m_target.setCenter(center);
        }
    }
    update(isNotified, isForced);
}

void CGMapViewportHandler::notifyMapSizeInfoData(const CGMapSizeInfoData &size)
{
    CHBTrace trace(&traceNotifyMapSize);
    if (size.isEmpty())
        hbAssertFailed(222, s_CGMapViewportHandler_cpp);
    m_minX = size.m_min.m_x;
    m_maxX = size.m_max.m_x;
    m_minY = size.m_min.m_y;
    m_maxY = size.m_max.m_y;
    m_isLimited = 1;
}
