/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN24CSPHCarServiceClientBaseC2EPv=0x0916012c _ZN16CSGOnOffListenerC2Ev=0x0876c280 _ZN27CSPHPowerManagementListenerC2Ev=0x0919d900 _ZTV29CBTCarInfoNotificationHandler=0x0964b2a0 _ZN29CBTCarInfoNotificationHandlerC1EP18CBluetoothPresCtrl=0x08808e28 _ZThn44_N29CBTCarInfoNotificationHandlerD1Ev=0x08808f74 _ZThn28_N29CBTCarInfoNotificationHandlerD1Ev=0x08808f80 _ZThn16_N29CBTCarInfoNotificationHandlerD1Ev=0x08808f8c _ZN29CBTCarInfoNotificationHandlerD1Ev=0x08808f98 _ZThn44_N29CBTCarInfoNotificationHandlerD0Ev=0x08809078 _ZThn28_N29CBTCarInfoNotificationHandlerD0Ev=0x08809084 _ZThn16_N29CBTCarInfoNotificationHandlerD0Ev=0x08809090 _ZN29CBTCarInfoNotificationHandlerD0Ev=0x0880909c _ZN27CSPHPowerManagementListenerD2Ev=0x0919d924 _ZN16CSGOnOffListenerD2Ev=0x0876c2a4 _ZN24CSPHCarServiceClientBaseD2Ev=0x09160198 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { EVENT_UPDATE = 0x202 };
enum { UPD_ID_OnOffState = 0xc0000004, UPD_ID_MMIState = 0xc0000005 };
enum { UPD_ID_PowerManagementState = 0xc0000000 };
enum { UPD_ID_VIN = 0xc0000001, UPD_ID_ClampSignal = 0xc0000003 };
enum { VALIDITY_VALID = 2 };
enum { ONOFF_STATE_NORMAL = 0 };
enum { MMI_STATE_SHUTDOWN = 1 };

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo traceCtor __asm__("d_09cfbdac");
extern const CHBTraceInfo traceDtor __asm__("d_09cfbda0");
extern const CHBTraceInfo traceProcessBluetoothNotificationEvent __asm__("d_09cfbd94");
extern const CHBTraceInfo traceIsNormalOperation __asm__("d_09cfbd88");
extern const CHBTraceInfo traceOnClampSignalUpdate __asm__("d_09cfbd7c");
extern const CHBTraceInfo traceOnVINUpdate __asm__("d_09cfbd70");

extern const CEnumName onOffStateNames[] __asm__("d_0964baf8");
extern const CEnumName validityNames[] __asm__("d_0964bb28");

extern const char strCarServicePresCtrl[] __asm__("s_0964b4cc");
extern const char strOnOffDevCtrl[] __asm__("s_0964b4e0");
extern const char strOnOffPresCtrl[] __asm__("s_0964b4f0");
extern const char strEmpty[] __asm__("d_0964b500");
extern const char strSourceFile[] __asm__("s_0964b504");
extern const char msgNoOnOffProxy[] __asm__("s_0964b528");
extern const char msgNoPowerManagementProxy[] __asm__("s_0964b560");
extern const char strOn[] __asm__("s_0964b620");
extern const char strOff[] __asm__("s_0964b624");

CBTCarInfoNotificationHandler::CBTCarInfoNotificationHandler(CBluetoothPresCtrl *presCtrl)
    : CSPHCarServiceClientBase((void *)strCarServicePresCtrl), m_presCtrl(presCtrl),
      m_onOff(CSGOnOff::attach(strOnOffDevCtrl)), m_powerManagement(CSPHPowerManagement::attach(strOnOffPresCtrl)),
      mbSContactOn(0), mbPowerOn(0), m_vin(strEmpty)
{
    CHBTrace trace(&traceCtor);
    if (!m_onOff)
        hbFatal(53, strSourceFile, msgNoOnOffProxy);
    m_onOff->request(UPD_ID_MMIState, this);
    m_onOff->request(UPD_ID_OnOffState, this);
    if (!m_powerManagement)
        hbFatal(58, strSourceFile, msgNoPowerManagementProxy);
    m_powerManagement->request(UPD_ID_PowerManagementState, this);
    request(UPD_ID_ClampSignal, true);
    request(UPD_ID_VIN, true);
}

CBTCarInfoNotificationHandler::~CBTCarInfoNotificationHandler()
{
    CHBTrace trace(&traceDtor);
    CBTCarInfoNotificationHandler *self = this;
    m_onOff->detach(self);
    m_onOff->release();
    m_powerManagement->detach(this);
    m_powerManagement->release();
    request(UPD_ID_ClampSignal, false);
    request(UPD_ID_VIN, false);
}

extern const char msgMMIState[] __asm__("s_0964b5a4");
extern const char msgOnOffState[] __asm__("s_0964b5f0");

void CBTCarInfoNotificationHandler::processOnOffEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceProcessBluetoothNotificationEvent);
    if (event.resultType == EVENT_UPDATE) {
        switch ((unsigned)event.code) {
        case UPD_ID_MMIState: {
            unsigned state = m_onOff->mmiState();
            trace.info(msgMMIState, state);
            m_presCtrl->handleMMIshutdown(state <= MMI_STATE_SHUTDOWN);
            break;
        }
        case UPD_ID_OnOffState:
            trace.info(msgOnOffState, enumName(onOffStateNames, m_onOff->state()));
            break;
        }
    }
}

extern const char msgPowerOff[] __asm__("s_0964b628");
extern const char msgPowerOn[] __asm__("s_0964b680");

void CBTCarInfoNotificationHandler::processPowerManagementEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceProcessBluetoothNotificationEvent);
    if (event.resultType == EVENT_UPDATE) {
        if (event.code == (int)UPD_ID_PowerManagementState) {
            if (m_powerManagement->state() == 0) {
                if (mbPowerOn) {
                    trace.info(msgPowerOff, mbSContactOn ? strOn : strOff);
                    mbPowerOn = 0;
                }
            } else if (!mbPowerOn) {
                trace.info(msgPowerOn, mbSContactOn ? strOn : strOff);
                mbPowerOn = 1;
            }
            m_presCtrl->handleSContact(mbSContactOn && mbPowerOn);
        }
    }
}

extern const char msgClampInvalid[] __asm__("s_0964b6d8");
extern const char msgSContactOn[] __asm__("s_0964b718");
extern const char msgSContactOff[] __asm__("s_0964b76c");

void CBTCarInfoNotificationHandler::onClampSignalUpdate(const int &clampS, const int &validity)
{
    CHBTrace trace(&traceOnClampSignalUpdate);
    if (validity != VALIDITY_VALID) {
        trace.error(msgClampInvalid, enumName(validityNames, validity));
    } else if (clampS) {
        trace.info(msgSContactOn, mbPowerOn ? strOn : strOff);
        mbSContactOn = 1;
        m_presCtrl->handleSContact(mbSContactOn && mbPowerOn);
    } else {
        trace.info(msgSContactOff, mbPowerOn ? strOn : strOff);
        mbSContactOn = 0;
        m_presCtrl->handleSContact(mbSContactOn && mbPowerOn);
    }
}

extern const char msgNormalState[] __asm__("s_0964b7c0");
extern const char msgNormalTrue[] __asm__("s_0964b7f8");
extern const char msgNormalFalse[] __asm__("s_0964b830");

bool CBTCarInfoNotificationHandler::isNormalOperation()
{
    CHBTrace trace(&traceIsNormalOperation);
    int validity = m_onOff->stateValidity();
    int state = m_onOff->state();
    if (validity == VALIDITY_VALID) {
        trace.info(msgNormalState, enumName(onOffStateNames, state));
        if (state == ONOFF_STATE_NORMAL) {
            trace.info(msgNormalTrue);
            return true;
        }
    }
    trace.info(msgNormalFalse);
    return false;
}

extern const char msgVINInvalid[] __asm__("s_0964b868");
extern const char msgVIN[] __asm__("s_0964b8a0");

void CBTCarInfoNotificationHandler::onVINUpdate(const CVehicleIdentificationNumber &vin, const int &validity)
{
    CHBTrace trace(&traceOnVINUpdate);
    if (validity != VALIDITY_VALID) {
        trace.error(msgVINInvalid, enumName(validityNames, validity));
    } else {
        m_vin = strEmpty;
        m_vin.reserve(vin.count());
        char c[2];
        c[1] = 0;
        for (int i = 0; i < vin.count(); i++) {
            c[0] = vin[i];
            m_vin += c;
        }
        trace.info(msgVIN, m_vin.c_str());
    }
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char nameCBTCarInfoNotificationHandler[] __asm__("s_0964b8f0");
extern const char nameDtor[] __asm__("s_0964b950");
extern const char nameProcessBluetoothNotificationEvent[] __asm__("s_0964b998");
extern const char nameIsNormalOperation[] __asm__("s_0964b9fc");
extern const char nameOnClampSignalUpdate[] __asm__("s_0964ba50");
extern const char nameOnVINUpdate[] __asm__("s_0964baa8");
void staticInit(int initialize, int priority) __asm__("FUN_0880956c");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceCtor, nameCBTCarInfoNotificationHandler);
    if (int c = g)
        traceInfoInit(&traceDtor, nameDtor);
    if (int c = g)
        traceInfoInit(&traceProcessBluetoothNotificationEvent, nameProcessBluetoothNotificationEvent);
    if (int c = g)
        traceInfoInit(&traceIsNormalOperation, nameIsNormalOperation);
    if (int c = g)
        traceInfoInit(&traceOnClampSignalUpdate, nameOnClampSignalUpdate);
    if (int c = g)
        traceInfoInit(&traceOnVINUpdate, nameOnVINUpdate);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceOnVINUpdate);
    if (int c = g)
        traceInfoFini(&traceOnClampSignalUpdate);
    if (int c = g)
        traceInfoFini(&traceIsNormalOperation);
    if (int c = g)
        traceInfoFini(&traceProcessBluetoothNotificationEvent);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceDtor);
    if (int c = g)
        traceInfoFini(&traceCtor);
}
