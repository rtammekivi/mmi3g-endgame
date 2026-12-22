/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo deviceInfo __asm__("d_09cf6c3c");
extern const char unsupportedText[] __asm__("d_095de650");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

class CRemoteAccessDevImpl {
public:
    void processDeviceInfoEvent(const CMostMessage &message) __asm__("FUN_0874279c");

private:
    void processErrorOccurence(const CMostMessage &message) __asm__("FUN_08742288");
    void processBootTrap(const CMostMessage &message) __asm__("FUN_08742370");
    void processWatchdogSleep(const CMostMessage &message) __asm__("FUN_08741d98");
    void processActivate(const CMostMessage &message) __asm__("FUN_087423d8");
    void processTTY(const CMostMessage &message) __asm__("FUN_08742540");
    void processNTFTable(const CMostMessage &message) __asm__("FUN_08741de4");
    void processAKEReject(const CMostMessage &message) __asm__("FUN_08741e40");
    void processMsgBehavior(const CMostMessage &message) __asm__("FUN_08741e9c");
    void processModifyStreamBytes(const CMostMessage &message) __asm__("FUN_08741ef8");
    void processOddEvenBitChangeTime(const CMostMessage &message) __asm__("FUN_08741f54");
    void processSRMUpdate(const CMostMessage &message) __asm__("FUN_08741fb0");
    void processAKEPassed(const CMostMessage &message) __asm__("FUN_0874200c");
    void processAKEFailed(const CMostMessage &message) __asm__("FUN_08742068");
    void processAddressbook(const CMostMessage &message) __asm__("FUN_087420c4");
    void processVersion(const CMostMessage &message) __asm__("FUN_08742120");
    void processGetVersion(const CMostMessage &message) __asm__("FUN_087421d4");
};

void CRemoteAccessDevImpl::processDeviceInfoEvent(const CMostMessage &message)
{
    CHBTrace trace(&deviceInfo);
    switch (message.m_26) {
    case 512:
        processErrorOccurence(message);
        break;
    case 513:
        processBootTrap(message);
        break;
    case 514:
        processWatchdogSleep(message);
        break;
    case 1024:
        processActivate(message);
        break;
    case 1025:
        processTTY(message);
        break;
    case 1059:
        processNTFTable(message);
        break;
    case 1120:
        processAKEReject(message);
        break;
    case 1121:
        processMsgBehavior(message);
        break;
    case 1122:
        processModifyStreamBytes(message);
        break;
    case 1123:
        processOddEvenBitChangeTime(message);
        break;
    case 1124:
        processSRMUpdate(message);
        break;
    case 1125:
        processAKEPassed(message);
        break;
    case 1126:
        processAKEFailed(message);
        break;
    case 1248:
        processAddressbook(message);
        break;
    case 3327:
        processVersion(message);
        break;
    case 3584:
        processGetVersion(message);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(unsupportedText, message.m_26);
        break;
    }
}
