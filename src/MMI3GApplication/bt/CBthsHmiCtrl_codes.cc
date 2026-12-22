/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBthsHmiCtrlClass.h"

extern const char msgBusy[] __asm__("s_0965a654");
extern const char msgCodeError[] __asm__("s_0965aa74");
extern const char msgCallBusy[] __asm__("s_0965a730");

extern const CHBTraceInfo traceOnSelectNetworkOperator __asm__("d_09cfcc20");
extern const char msgOnSelectNetworkOperator[] __asm__("s_0965a628");
extern const char msgManualSelect[] __asm__("s_0965a67c");
extern const char msgAutomaticSelect[] __asm__("s_0965a6c0");

int CBthsHmiCtrl::onSelectNetworkOperator(int mode, const CHBString &name, int userData)
{
    CHBTrace trace(&traceOnSelectNetworkOperator);
    trace.info(msgOnSelectNetworkOperator, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSelectNetworkOperator(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    m_request.m_state = 14;
    m_request.m_timer->start(65000, 1);
    if (mode == 1) {
        m_stub.selectOperator(name, false);
        trace.info(msgManualSelect);
    } else {
        m_stub.selectOperator(name, true);
        trace.info(msgAutomaticSelect);
    }
    return 1;
}

extern const CHBTraceInfo traceOnDialNumber __asm__("d_09cfcee4");
extern const char msgOnDialNumber[] __asm__("s_0965a708");
extern const char msgRedial[] __asm__("s_0965a748");
extern const char msgNoNumberStored[] __asm__("s_0965a758");
extern const char emergencyNumber[] __asm__("s_0965a774");
extern const char msgEmergencyCall[] __asm__("s_0965a778");
extern const char msgVoiceCall[] __asm__("s_0965a798");

int CBthsHmiCtrl::onDialNumber(const CHBString &number, int userData)
{
    CHBTrace trace(&traceOnDialNumber);
    if (trace.isEnabled(64))
        trace.debug(msgOnDialNumber, m_access.m_bthsId, number.c_str());
    const char *text = number.c_str();
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respDialNumber(255, 5, userData);
        trace.info(msgCallBusy);
        return 0;
    }
    m_request.m_userData = userData;
    if (text == 0 || *text == 0) {
        CHBString stored;
        int found = m_phoneBook.lastDialedNumber(stored);
        if (found) {
            if (trace.isEnabled(64))
                trace.debug(msgRedial, stored.c_str());
            m_request.m_state = 15;
            m_stub.dial(stored, 0);
            m_request.m_timer->start(45000, 1);
        } else {
            if (m_access.api())
                m_access.api()->respDialNumber(255, 4, userData);
            m_request.m_userData = 0;
            trace.info(msgNoNumberStored);
        }
    } else {
        if (number == emergencyNumber) {
            m_request.m_state = 15;
            m_stub.dial(number, 3);
            m_request.m_timer->start(10000, 1);
            trace.info(msgEmergencyCall);
        } else {
            m_request.m_state = 15;
            m_stub.dial(number, 0);
            m_request.m_timer->start(45000, 1);
            trace.info(msgVoiceCall);
        }
    }
    releaseCalls(0);
    return 1;
}

extern const CHBTraceInfo traceOnPhoneEnable __asm__("d_09cfcec0");
extern const char msgOnPhoneEnable[] __asm__("s_0965aa50");

int CBthsHmiCtrl::onPhoneEnable(int type, const CHBString &code, int userData)
{
    CHBTrace trace(&traceOnPhoneEnable);
    trace.info(msgOnPhoneEnable, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respPhoneEnable(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    int codeType = 0;
    switch (type) {
    case 1:
        codeType = 0;
        break;
    case 2:
        codeType = 1;
        break;
    case 3:
        codeType = 2;
        break;
    case 4:
        codeType = 3;
        break;
    default:
        if (m_access.api())
            m_access.api()->respPhoneEnable(4, userData);
        m_request.m_userData = 0;
        trace.info(msgCodeError);
        return 0;
    }
    CHBString pin(code);
    m_request.m_state = 16;
    m_request.m_timer->start(30000, 1);
    m_stub.enterCode(codeType, pin, (const char *)0);
    return 1;
}

extern const CHBTraceInfo traceOnChangeUnlockCode __asm__("d_09cfceb4");
extern const char msgOnChangeUnlockCode[] __asm__("s_0965aa94");

int CBthsHmiCtrl::onChangeUnlockCode(int type, const char *oldCode, const char *newCode, int userData)
{
    CHBTrace trace(&traceOnChangeUnlockCode);
    trace.info(msgOnChangeUnlockCode, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respChangeUnlockCode(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    int codeType = 0;
    switch (type) {
    case 1:
        codeType = 0;
        break;
    case 2:
        codeType = 1;
        break;
    case 3:
        codeType = 2;
        break;
    case 4:
        codeType = 3;
        break;
    default:
        if (m_access.api())
            m_access.api()->respChangeUnlockCode(4, userData);
        m_request.m_userData = 0;
        trace.info(msgCodeError);
        return 0;
    }
    CHBString oldText(oldCode);
    CHBString newText(newCode);
    m_request.m_state = 22;
    m_request.m_timer->start(30000, 1);
    if (codeType == 0 || codeType == 1)
        m_stub.changeCode(codeType, newText, oldText);
    else if (codeType == 2 || codeType == 3)
        m_stub.enterCode(codeType, oldText, newText);
    return 1;
}
