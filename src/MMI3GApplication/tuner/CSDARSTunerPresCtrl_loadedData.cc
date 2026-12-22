/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBTimeC1Eii=0x08084d62 _ZN7CHBTimeD1Ev=0x08084da2 */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceProcessLoadedData __asm__("d_09d05114");
extern const char sListNotificationTime[] __asm__("s_096e8c0c");
extern const char sLoadLists[] __asm__("s_096e8c2c");
extern const char sNotificationTime[] __asm__("s_096e8c48");
extern const char sListSizes[] __asm__("s_096e8c80");
extern const char sStartImmediately[] __asm__("s_096e8cb0");
extern const char sStartTimer[] __asm__("s_096e8cd8");
extern const char sNo[] __asm__("s_096e7fc8");
extern const char sYes[] __asm__("s_096e7fc4");

void CSDARSTunerPresCtrl::processLoadedData(const signed char &result, const CHBTime &time, CByteStream &data)
{
    CHBTrace trace(&traceProcessLoadedData);
    bool valid = false;
    printStream(data);
    valid = result == 1 && time >= CHBTime(1, 0) && m_persistencyLoaded == 0;
    if (valid) {
        m_persistencyLoaded = 1;
        data.restart();
        if (data.available() > 3) {
            m_notificationTimeValid = 1;
            data >> m_notificationTime;
            trace.info(sListNotificationTime, m_notificationTime);
            if (m_categoryListReceived == 0 && m_stationListReceived == 0) {
                trace.info(sLoadLists);
                stationList().read(data);
                categoryList().read(data);
                printStationList();
                printCategoryList();
                CSPHSDARSTunerStub::notify(0xc0000005);
                CSPHSDARSTunerStub::notify(0xc0000004);
            }
        }
        if (m_categoryListReceived == 0 && m_stationListReceived == 0 && m_deviceConnected == 1) {
            if (trace.isEnabled(64))
                trace.debug(sNotificationTime, m_notificationTime, !m_notificationTimer.isRunning() ? sNo : sYes);
            if (trace.isEnabled(64))
                trace.debug(sListSizes, stationList().count(), categoryList().count());
            if ((m_notificationTime < 1000 && m_notificationTimer.isRunning() == true) || stationList().count() == 0
                || categoryList().count() == 0) {
                trace.info(sStartImmediately);
                m_notificationTimer.stop();
                startListNotifications();
            } else {
                trace.info(sStartTimer, m_notificationTime);
                m_notificationTimer.start(m_notificationTime, 1);
            }
        }
    }
}
