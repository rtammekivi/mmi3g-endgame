/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14CTelEnteredPinC1Ev=0x0922912c _ZN14CTelEnteredPinD1Ev=0x0897ce8c */

#include "CTelephonyPhone.h"

extern const CHBTraceInfo traceRequestChangeCode __asm__("d_09d06284");
extern const char requestChangeCodeText[] __asm__("s_096f4b08");
extern const char unimplementedLockCode[] __asm__("s_096f4b2c");
extern const char changePinPrefix[] __asm__("s_096f4b50");
extern const char changePinSeparator[] __asm__("s_096f4b58");
extern const char changePinEnd[] __asm__("s_096f4b5c");
extern const char changePinDialString[] __asm__("s_096f4b60");

void CTelephonyPhone::requestChangeCode(const int &lockCode, const CHBString &oldCode, const CHBString &newCode)
{
    CHBTrace trace(&traceRequestChangeCode);
    if (trace.isEnabled(64))
        trace.debug(requestChangeCodeText, lockCode, oldCode.c_str(), newCode.c_str());
    m_changeCodeType = lockCode;
    int type = 0;
    switch (lockCode) {
    case 0:
        type = 1;
        break;
    case 1:
        type = 2;
        break;
    case 4:
        type = 5;
        break;
    default: {
        int result = 7;
        responseChangeCode(lockCode, result);
        trace.error(unimplementedLockCode, lockCode);
        return;
    }
    }
    if (getNetworkType() == 2) {
        CHBString dial;
        dial = changePinPrefix;
        dial.append(oldCode);
        dial.append(changePinSeparator);
        dial.append(newCode);
        dial.append(changePinSeparator);
        dial.append(newCode);
        dial.append(changePinEnd);
        m_changeCodeDialled = 1;
        m_atHandler->responseEmergencyCall(dial);
        if (trace.isEnabled(64))
            trace.debug(changePinDialString, dial.c_str());
    } else {
        m_device->requestCode(type, newCode, oldCode);
    }
    CTelEnteredPin pin;
    pin.m_code = oldCode;
    pin.m_newCode = newCode;
    pin.m_type = type;
    pin.m_imsi = getIdentity().m_imsi;
    pin.m_simId = getIdentity().m_simId;
    pin.m_imei = getIdentity().m_imei;
    pin.m_meImei = getIdentity().m_meImei;
    pin.m_bdAddr = getIdentity().m_bdAddr;
    m_phoneFSM->setPin(pin);
}
