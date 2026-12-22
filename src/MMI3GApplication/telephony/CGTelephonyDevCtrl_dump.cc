/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTelephonyDevCtrl.h"

extern const char msgDumpHeader[] __asm__("s_0950c0ac");
extern const char msgInstanceId[] __asm__("s_0950c104");
extern const char invalidValue[] __asm__("s_0950c134");
extern const char msgActivation[] __asm__("s_0950c138");
extern const char msgPhoneStatus[] __asm__("s_0950c164");
extern const char msgPower[] __asm__("s_0950c190");
extern const char msgLock[] __asm__("s_0950c1bc");
extern const char msgRegistration[] __asm__("s_0950c1e8");
extern const char msgLine[] __asm__("s_0950c214");
extern const char msgSignalQuality[] __asm__("s_0950c240");
extern const char msgNetworkProvider[] __asm__("s_0950c26c");
extern const char msgHandsFree[] __asm__("s_0950c298");
extern const char muteOn[] __asm__("s_0950c2c4");
extern const char muteOff[] __asm__("s_0950c2cc");
extern const char msgMute[] __asm__("s_0950c2d4");
extern const char msgSerialNumber[] __asm__("s_0950c300");
extern const char textTrue[] __asm__("s_0950c32c");
extern const char textFalse[] __asm__("s_0950c334");
extern const char msgSimCardReader[] __asm__("s_0950c33c");
extern const char msgMultipartyCall[] __asm__("s_0950c368");
extern const char msgRingingCalls[] __asm__("s_0950c394");
extern const char msgEstablishingCalls[] __asm__("s_0950c3c0");
extern const char msgDialingCalls[] __asm__("s_0950c3ec");
extern const char msgActiveCalls[] __asm__("s_0950c418");
extern const char msgOnHoldCalls[] __asm__("s_0950c444");
extern const char msgDisconnectingCalls[] __asm__("s_0950c470");
extern const char msgActiveDurations[] __asm__("s_0950c49c");
extern const char msgOnHoldDurations[] __asm__("s_0950c4c8");
extern const char msgDumpFooter[] __asm__("s_0950c4f4");

CHBString activationName(int activation) __asm__("FUN_08f7d5bc");
CHBString phoneStatusName(int status) __asm__("FUN_08f7d64c");
CHBString powerName(int power) __asm__("FUN_08f7d6e8");
CHBString lockStateName(int state) __asm__("FUN_08f7d800");
CHBString registrationName(int registration) __asm__("FUN_08f7d8ac");
CHBString lineName(int line) __asm__("FUN_08f7db54");
CHBString handsFreeName(int handsFree) __asm__("FUN_08f7d91c");

void CGTelephonyDevCtrl::dumpProperties()
{
    CHBTrace trace(&traceTelephonyDevCtrl);
    CTelephonyStubAccess *stub = this;
    trace.info(msgDumpHeader);
    trace.info(msgInstanceId, stub->m_instanceIdStatus == ATTRIBUTE_VALID ? stub->instanceId() : -1);
    trace.info(msgActivation, stub->m_activationStatus == ATTRIBUTE_VALID ? activationName(stub->activation()).c_str() : invalidValue);
    trace.info(msgPhoneStatus, stub->m_phoneStatusStatus == ATTRIBUTE_VALID ? phoneStatusName(stub->phoneStatus()).c_str() : invalidValue);
    trace.info(msgPower, stub->m_powerStatus == ATTRIBUTE_VALID ? powerName(stub->power()).c_str() : invalidValue);
    trace.info(msgLock, stub->m_unlockingStatus == ATTRIBUTE_VALID ? lockStateName(stub->lockState()).c_str() : invalidValue);
    trace.info(msgRegistration, stub->m_registrationStatus == ATTRIBUTE_VALID ? registrationName(stub->registration()).c_str() : invalidValue);
    trace.info(msgLine, stub->m_lineStatus == ATTRIBUTE_VALID ? lineName(stub->line()).c_str() : invalidValue);
    trace.info(msgSignalQuality, stub->m_signalQualityStatus == ATTRIBUTE_VALID ? stub->signalQuality() : -1);
    trace.info(msgNetworkProvider, stub->m_networkNameStatus == ATTRIBUTE_VALID ? stub->networkName().c_str() : invalidValue);
    trace.info(msgHandsFree, stub->m_handsFreeStatus == ATTRIBUTE_VALID ? handsFreeName(stub->handsFree()).c_str() : invalidValue);
    trace.info(msgMute, stub->m_muteStatus == ATTRIBUTE_VALID ? (stub->mute() == 1 ? muteOn : muteOff) : invalidValue);
    trace.info(msgSerialNumber, stub->m_serialNumberStatus == ATTRIBUTE_VALID ? stub->serialNumber().c_str() : invalidValue);
    trace.info(msgSimCardReader, stub->m_simCardReadersStatus == ATTRIBUTE_VALID && stub->m_simCardReaders.count() ? (stub->m_simCardReaders[0] ? textTrue : textFalse) : invalidValue);
    trace.info(msgMultipartyCall, stub->m_callStateStatus == ATTRIBUTE_VALID ? multipartyCallStateName(stub->multipartyCall()).c_str() : invalidValue);
    trace.info(msgRingingCalls, stub->m_ringingCallsStatus == ATTRIBUTE_VALID && stub->m_ringingCalls.count() ? stub->m_ringingCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgEstablishingCalls, stub->m_establishingCallsStatus == ATTRIBUTE_VALID && stub->m_establishingCalls.count() ? stub->m_establishingCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgDialingCalls, stub->m_dialingCallsStatus == ATTRIBUTE_VALID && stub->m_dialingCalls.count() ? stub->m_dialingCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgActiveCalls, stub->m_activeCallsStatus == ATTRIBUTE_VALID && stub->m_activeCalls.count() ? stub->m_activeCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgOnHoldCalls, stub->m_onHoldCallsStatus == ATTRIBUTE_VALID && stub->m_onHoldCalls.count() ? stub->m_onHoldCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgDisconnectingCalls, stub->m_disconnectingCallsStatus == ATTRIBUTE_VALID && stub->m_disconnectingCalls.count() ? stub->m_disconnectingCalls[0].m_number.c_str() : invalidValue);
    trace.info(msgActiveDurations, stub->m_activeDurationsStatus == ATTRIBUTE_VALID && stub->m_activeDurations.count() ? stub->m_activeDurations[0] : 0);
    trace.info(msgOnHoldDurations, stub->m_onHoldDurationsStatus == ATTRIBUTE_VALID && stub->m_onHoldDurations.count() ? stub->m_onHoldDurations[0] : 0);
    trace.info(msgDumpFooter);
}
