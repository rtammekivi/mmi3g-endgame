/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiDvdWriteInt __asm__("d_09d04474");
extern const char sWriteInt[] __asm__("s_096d27d0");
extern const char sRegionActual[] __asm__("s_096d280c");
extern const char sRegionStored[] __asm__("s_096d2838");
extern const char sDeleteCounter[] __asm__("s_096d2864");
extern const char sDeleteParental[] __asm__("s_096d2898");
extern const char sReadingTest[] __asm__("s_096d28c4");
extern const char sStopTest[] __asm__("s_096d28e8");
extern const char sStartTest[] __asm__("s_096d28f8");
extern const char sNoTestAction[] __asm__("s_096d2908");
extern const char sResetTemperature[] __asm__("s_096d292c");
extern const char sResetPassword[] __asm__("s_096d2960");
extern const char sInvalidKey[] __asm__("s_096d2988");

void CEngineeringAccessDvd::writeInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiDvdWriteInt);
    trace.info(sWriteInt, key);
    switch (key) {
    case 0x160010:
        trace.info(sRegionActual, value);
        if (value <= 8) {
            m_player->setRegionCode(value, 0);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160011:
        trace.info(sRegionStored, value);
        if (value <= 8) {
            m_player->setRegionCode(value, 1);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160012:
        trace.info(sDeleteCounter, value);
        if (value == 1) {
            m_player->deleteRegionCounter(1);
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160013:
        trace.info(sDeleteParental);
        m_client->deleteParentalLevel();
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160014:
        trace.info(sReadingTest, value);
        if (value == 1) {
            trace.info(sStopTest);
            m_testClient->stop(&m_testListener);
        } else if (value == 2 || value == 3) {
            trace.info(sStartTest);
            m_testClient->start(&m_testListener, value);
            m_stub->responseWriteInt(1, key, 0);
        } else {
            trace.info(sNoTestAction, value);
            m_stub->responseWriteInt(1, key, 4);
        }
        break;
    case 0x160021:
        trace.info(sResetTemperature, value);
        if (value == 1) {
            m_player->resetMaxTemperature();
            m_result = 0;
        } else {
            m_result = 4;
        }
        m_stub->responseWriteInt(1, key, m_result);
        break;
    case 0x160022:
        trace.info(sResetPassword);
        m_client->resetPassword();
        m_result = 0;
        m_stub->responseWriteInt(1, key, m_result);
        break;
    default:
        trace.info(sInvalidKey);
        m_stub->responseWriteInt(1, key, 2);
        break;
    }
}
