/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CTriggerListC1ERKS_=0x08113928 _ZN12CTriggerListD1Ev=0x08111b6c memset=0x0804b7cc */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09d03074");
extern const char textReadInt[] __asm__("s_096b4c08");
extern const char textCloseSession[] __asm__("s_096b4c30");
extern const char textSavedDevice[] __asm__("s_096b4c78");
extern const char textSavedFunction[] __asm__("s_096b4cc4");
extern const char textTrigger[] __asm__("s_096b4d14");
extern const char textTriggersInvalid[] __asm__("s_096b4d1c");
extern const char textInvalidKey[] __asm__("s_096b4d5c");

void CIRCPresCtrl::requestReadInt(const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textReadInt, key);
    switch (key) {
    case 6:
        trace.info(textCloseSession);
        m_files.resize(0, SIRCLogFile());
        m_device->result()->setCommand(2);
        m_device->result()->send(2);
        m_state = 3;
        break;
    case 1:
        trace.info(textSavedDevice, m_deviceId);
        m_stub->responseReadInt(5, key, m_deviceId, 0);
        break;
    case 2:
        trace.info(textSavedFunction, m_functionId);
        m_stub->responseReadInt(5, key, m_functionId, 0);
        break;
    case 0x10001 ... 0x1000f:
    case 0x1003d ... 0x1003f:
        trace.info(textTrigger);
        if (m_recorder->triggersValidity() == 2) {
            CTriggerList triggers(m_recorder->triggers());
            int missing = -(triggers.at(key & 63) == 0);
            int value = missing + 1;
            m_stub->responseReadInt(5, key, value, 0);
        } else {
            trace.warning(textTriggersInvalid);
            m_triggersValid = 0;
            m_stub->responseReadInt(5, key, -1, 6);
        }
        break;
    default:
        trace.warning(textInvalidKey);
        m_stub->responseReadInt(5, key, -1, 2);
        break;
    }
}
