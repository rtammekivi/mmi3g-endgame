/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d03080");
extern const char textWriteInt[] __asm__("s_096b4eb0");
extern const char textDevice[] __asm__("s_096b4ee4");
extern const char textDeviceWasSet[] __asm__("s_096b4f14");
extern const char textDeviceFailed[] __asm__("s_096b4f60");
extern const char textAllFunctions[] __asm__("s_096b4f9c");
extern const char textSetDevice[] __asm__("s_096b4fe4");
extern const char textSetFunction[] __asm__("s_096b503c");
extern const char textFunction[] __asm__("s_096b5094");
extern const char textFunctionWasSet[] __asm__("s_096b50c8");
extern const char textFunctionFailed[] __asm__("s_096b5114");
extern const char textDelete[] __asm__("s_096b5154");
extern const char textDeleteFunction[] __asm__("s_096b5180");
extern const char textDeleteError[] __asm__("s_096b51d0");
extern const char textTrigger[] __asm__("s_096b4d14");
extern const char textInvalidKey[] __asm__("s_096b5218");

void CIRCPresCtrl::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&traceWriteInt);
    trace.info(textWriteInt, key, value);
    switch (key) {
    case 1:
        trace.info(textDevice);
        m_status = 0;
        if (m_deviceId && m_functionId) {
            trace.info(textDeviceWasSet);
            if (!setNotification(m_deviceId, m_functionId, 2)) {
                trace.info(textDeviceFailed);
                m_status = 9;
            }
        }
        m_deviceId = value;
        if (m_deviceId && m_functionId) {
            unsigned char mode;
            if (m_functionId == 0xffff) {
                trace.info(textAllFunctions);
                mode = 0;
            } else {
                trace.info(textSetDevice, m_deviceId);
                trace.info(textSetFunction, m_functionId);
                mode = 1;
            }
            if (!setNotification(m_deviceId, m_functionId, mode)) {
                trace.info(textDeviceFailed);
                m_status = 9;
                m_deviceId = 0;
                m_functionId = 0;
            }
        }
        m_stub->responseWriteInt(5, key, m_status);
        break;
    case 2:
        trace.info(textFunction);
        m_status = 0;
        if (m_deviceId && m_functionId) {
            trace.info(textFunctionWasSet);
            if (!setNotification(m_deviceId, m_functionId, 2)) {
                trace.info(textFunctionFailed);
                m_status = 9;
            }
        }
        m_functionId = value;
        if (m_deviceId && m_functionId) {
            unsigned char mode;
            if (m_functionId == 0xffff) {
                trace.info(textAllFunctions);
                mode = 0;
            } else {
                trace.info(textSetDevice, m_deviceId);
                trace.info(textSetFunction, m_functionId);
                mode = 1;
            }
            if (!setNotification(m_deviceId, m_functionId, mode)) {
                trace.info(textFunctionFailed);
                m_status = 9;
                m_deviceId = 0;
                m_functionId = 0;
            }
        }
        m_stub->responseWriteInt(5, key, m_status);
        break;
    case 7:
        trace.info(textDelete);
        if (value >= 0) {
            trace.info(textDeleteFunction);
            m_device->erase()->setFunction(value & 0xfff);
            m_device->erase()->send(2);
            m_state = 9;
        } else {
            trace.warning(textDeleteError, value);
            m_stub->responseWriteInt(5, key, 5);
        }
        break;
    case 0x10001 ... 0x1000f:
    case 0x1003d ... 0x1003f:
        trace.info(textTrigger);
        m_recorder->requestSetTrigger(value != 0, key & 63);
        m_stub->responseWriteInt(5, key, 0);
        break;
    default:
        trace.warning(textInvalidKey);
        m_stub->responseWriteInt(5, key, 2);
        break;
    }
}
