/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceProcessPersistencyEvent __asm__("d_09d05150");
extern const char sUpdIdResponseStoreGeneralData[] __asm__("s_096e7608");
extern const char sUnexpectedCSGPersistencyNotificationEvent[] __asm__("s_096e7628");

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
