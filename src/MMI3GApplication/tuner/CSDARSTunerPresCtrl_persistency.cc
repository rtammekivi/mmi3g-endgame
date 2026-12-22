/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN11CByteStreamC1Ei=0x0807dc60 _ZN11CByteStreamD1Ev=0x0807d524 _ZN7CHBTimeC1Eii=0x08084d62 _ZN7CHBTimeD1Ev=0x08084da2 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceProcessPersistencyEvent __asm__("d_09d05150");
extern const CHBTraceInfo traceStoreLists __asm__("d_09d05108");
extern const char sUpdIdResponseStoreGeneralData[] __asm__("s_096e7608");
extern const char sUnexpectedCSGPersistencyNotificationEvent[] __asm__("s_096e7628");
extern const char sStoreStationLists[] __asm__("s_096e8bf8");

extern const unsigned defaultNotificationTime __asm__("d_096ea2a4");

void CSDARSTunerPresCtrl::processPersistencyEvent(const CNotificationEvent &event)
{
    CHBTrace trace(&traceProcessPersistencyEvent);
    if (event.m_id == 0x80000000) {
        trace.info(sUpdIdResponseStoreGeneralData);
        requestStore(m_persistencyKey);
    } else {
        trace.warning(sUnexpectedCSGPersistencyNotificationEvent);
    }
}

void CSDARSTunerPresCtrl::requestLoadData()
{
    requestLoad(m_persistencyKey);
}

static inline CPersistencyListener *persistencyListener(CSDARSTunerPresCtrl *controller)
{
    return controller;
}

void CSDARSTunerPresCtrl::storeLists()
{
    CHBTrace trace(&traceStoreLists);
    if (m_categoryListReceived == 1 && m_stationListReceived == 1) {
        CByteStream data(8192);
        if (m_notificationTimeValid == 1)
            data << m_notificationTime;
        else
            data << defaultNotificationTime;
        stationList().write(data);
        categoryList().write(data);
        trace.info(sStoreStationLists);
        m_persistency->requestStore(persistencyListener(this), m_persistencyKey, 1, CHBTime(1, 0), data, 1, 3);
        printStream(data);
    } else {
        requestStore(m_persistencyKey);
    }
}
