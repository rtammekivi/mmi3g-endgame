/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN16SNetworkOperatorC1ERKS_=0x087368c8 _ZN16SNetworkOperatorD1Ev=0x087368e8 _ZdaPv=0x0807e79c */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceOnReadSIMID __asm__("d_09cfcc08");
extern const char msgOnReadSIMID[] __asm__("s_0965a218");
extern const char msgSendSIMID[] __asm__("s_0965a238");
extern const char msgEmptySIMID[] __asm__("s_0965a274");
extern const char msgInvalidSIMID[] __asm__("s_0965a2a0");
extern const char emptyText[] __asm__("d_09659cb8");

int CBthsHmiCtrl::onReadSIMID(int userData)
{
    CHBTrace trace(&traceOnReadSIMID);
    trace.info(msgOnReadSIMID, m_access.bthsId());
    CHBString simId;
    bool valid = false;
    if (m_stub.data().simIdState() == 2) {
        simId = m_stub.data().simId();
        if (!simId.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(msgSendSIMID, m_access.bthsId(), simId.c_str());
            valid = true;
        } else {
            trace.info(msgEmptySIMID, m_access.bthsId());
        }
    } else {
        trace.info(msgInvalidSIMID, m_access.bthsId());
    }
    if (!valid)
        simId = emptyText;
    if (m_access.api())
        m_access.api()->respReadSIMID(simId.c_str(), 1, userData);
    return 1;
}

extern const CHBTraceInfo traceOnSignalQuality __asm__("d_09cfce30");
extern const char msgOnSignalQuality[] __asm__("s_0965ae54");
extern const char msgNotValid[] __asm__("s_0965ae7c");

int CBthsHmiCtrl::onSignalQuality(int userData)
{
    CHBTrace trace(&traceOnSignalQuality);
    trace.info(msgOnSignalQuality, m_access.bthsId());
    int quality = 0;
    int result;
    if (m_stub.data().signalQualityState() == 2) {
        int value = m_stub.data().signalQuality();
        quality = value == 255 ? 99 : (value + 19) / 20;
        result = 1;
    } else {
        result = 5;
        trace.info(msgNotValid);
    }
    if (m_access.api())
        m_access.api()->respSignalQuality(quality, 0, result, userData);
    return 1;
}

extern const CHBTraceInfo traceOnRegisterState __asm__("d_09cfce24");
extern const char msgOnRegisterState[] __asm__("s_0965aea8");
extern const char msgDataNotOk[] __asm__("s_0965aed0");

int CBthsHmiCtrl::onRegisterState(int userData)
{
    CHBTrace trace(&traceOnRegisterState);
    trace.info(msgOnRegisterState, m_access.bthsId());
    int quality = 0;
    int state = 0;
    int result;
    if (m_stub.data().registerStateState() == 2) {
        result = 1;
        if (!convertRegisterState(m_stub.data().registerState().m_state, state)) {
            result = 5;
            trace.info(msgDataNotOk);
        }
    } else {
        result = 5;
        trace.info(msgNotValid);
    }
    if (m_access.api())
        m_access.api()->respRegisterState(state, result, userData);
    if (m_stub.data().signalQualityState() == 2) {
        int dataState = 2;
        m_stub.data().getSignalQualityState(dataState);
        quality = m_stub.data().signalQuality();
        sendSignalQuality(quality, dataState);
    }
    return 1;
}

extern const CHBTraceInfo traceOnGetHandsFree __asm__("d_09cfce00");
extern const char msgOnGetHandsFree[] __asm__("s_0965aefc");
extern const char msgHandsFreeOk[] __asm__("s_0965af24");
extern const char msgHandsFreeError[] __asm__("s_0965af60");
extern const char msgHandsFreeNotValid[] __asm__("s_0965afa4");
extern const char msgHandsFreeCalled[] __asm__("s_0965afe8");

int CBthsHmiCtrl::onGetHandsFree(int userData)
{
    CHBTrace trace(&traceOnGetHandsFree);
    trace.info(msgOnGetHandsFree, m_access.bthsId());
    int mode = 3;
    int result;
    if (m_stub.data().handsFreeState() == 2) {
        if (convertHandsFree(m_stub.data().handsFree(), mode)) {
            result = 1;
            trace.info(msgHandsFreeOk);
        } else {
            result = 5;
            trace.info(msgHandsFreeError);
        }
    } else {
        result = 5;
        trace.info(msgHandsFreeNotValid);
    }
    if (m_access.api())
        m_access.api()->respGetHandsFree(mode, result, userData);
    trace.info(msgHandsFreeCalled);
    return 1;
}

extern const CHBTraceInfo traceOnGetPinCount __asm__("d_09cfcbfc");
extern const char msgOnGetPinCount[] __asm__("s_0965b05c");
extern const char msgCount[] __asm__("s_0965b080");
extern const char msgRespGetPinCount[] __asm__("s_0965b098");

int CBthsHmiCtrl::onGetPinCount(int userData)
{
    CHBTrace trace(&traceOnGetPinCount);
    trace.info(msgOnGetPinCount, m_access.bthsId());
    int count = 99;
    int result = 1;
    if (m_stub.data().pinCountState() == 2) {
        count = m_stub.data().pinCount();
        if (count == 63)
            count = 99;
        trace.info(msgCount, count);
    } else {
        result = 5;
    }
    if (m_access.api())
        m_access.api()->respGetPinCount(count, result, userData);
    trace.info(msgRespGetPinCount, count);
    return 1;
}
