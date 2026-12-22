/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CIOCPresCtrlFotTemperature14requestReadIntERKx=0x0891c394 */
#include "CIOCPresCtrlFotTemperature.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09d0406c");
extern const int invalidTemperature __asm__("d_096cbd2c");
extern const char textReadInt[] __asm__("s_096cbdb0");
extern const char textTemperature[] __asm__("s_096cbde8");
extern const char textModeValid[] __asm__("s_096cbdf4");
extern const char textModeActive[] __asm__("s_096cbe04");
extern const char textValue[] __asm__("s_096cbe14");
extern const char textModeInvalid[] __asm__("s_096cbe24");
extern const char textWrongKey[] __asm__("s_096cbe38");
extern const char textNotConnected[] __asm__("s_096cbe78");

void CIOCPresCtrlFotTemperature::requestReadInt(const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textReadInt, key);
    if (m_connected) {
        switch (key) {
        case 4:
            trace.info(textTemperature);
            if (m_boloMode->state() == 2) {
                trace.info(textModeValid);
                if (m_boloMode->value()) {
                    trace.info(textModeActive);
                    m_stub->responseReadInt(3, key, invalidTemperature, 6);
                } else {
                    trace.info(textValue, m_temperature);
                    m_stub->responseReadInt(3, key, m_temperature, 0);
                }
            } else {
                trace.info(textModeInvalid);
                m_stub->responseReadInt(3, key, invalidTemperature, 4);
            }
            break;
        default:
            trace.warning(textWrongKey);
            m_stub->responseReadInt(3, key, invalidTemperature, 2);
            break;
        }
    } else {
        trace.warning(textNotConnected);
        m_stub->responseReadInt(3, key, invalidTemperature, 6);
    }
}
