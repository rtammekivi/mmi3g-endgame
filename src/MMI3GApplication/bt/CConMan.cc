/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV7CConMan=0x09692d60 _ZN14CSPHConManStubC2Ev=0x09166f48 _ZN14CSPHConManStubD2Ev=0x09166f74 _ZN15CHBThreadAccessC2Ev=0x08075388 _ZN15CHBThreadAccessD2Ev=0x080753b4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN24CSPHCarServiceClientBaseC2EPv=0x0916012c _ZN24CSPHCarServiceClientBaseD2Ev=0x09160198 _ZN23CSPHTelephonyClientBaseC2EPv=0x087307e0 _ZN23CSPHTelephonyClientBaseD2Ev=0x0873084c _ZN23CSPHBluetoothClientBaseC2EPv=0x0913334c _ZN23CSPHBluetoothClientBaseD2Ev=0x091333b8 _ZN24CSPHBtPresCtrlClientBaseC2EPv=0x09138264 _ZN24CSPHBtPresCtrlClientBaseD2Ev=0x091382d0 _ZN37CSPHBluetoothPrioManagementClientBaseC2EPv=0x0913ad9c _ZN37CSPHBluetoothPrioManagementClientBaseD2Ev=0x0913ae08 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN7CConManC1Ev=0x088acb40 _ZN7CConManD0Ev=0x088ac828 _ZN7CConManD1Ev=0x088aca14 */

#include "CConMan.h"
#include "CHBString.h"

extern const char enumTableEmptyText[] __asm__("s_096934e8");
extern const char enumUnknownFormat[] __asm__("s_09693518");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d00430");
extern const char unexpectedExpiryText[] __asm__("s_09693564");
extern const char timerExpiredText[] __asm__("s_096935b0");
extern const CHBTraceInfo traceClampSignal __asm__("d_09d00424");
extern const char clampInvalidFormat[] __asm__("s_096935e8");
extern const char clampFormat[] __asm__("s_09693614");
extern const char textOn[] __asm__("s_0969360c");
extern const char textOff[] __asm__("s_09693610");
extern const CHBTraceInfo tracePrepareDisconnect __asm__("d_09d0040c");
extern const char prepareFormat[] __asm__("s_096936a0");
extern const char callActiveText[] __asm__("s_0969368c");
extern const char noCallText[] __asm__("s_09693698");
extern const char prepareInvalidFormat[] __asm__("s_096936ec");
extern const char prepareModeFormat[] __asm__("s_0969372c");
extern const char setPrivateText[] __asm__("s_09693758");
extern const char startTimerText[] __asm__("s_096937cc");
extern const CHBTraceInfo traceDisconnect __asm__("d_09d00400");
extern const char disconnectFormat[] __asm__("s_09693810");
extern const char disconnectSimapText[] __asm__("s_09693854");
extern const char disconnectHfpText[] __asm__("s_096938c4");
extern const CHBTraceInfo traceActivationState __asm__("d_09d003f4");
extern const char activationFormat[] __asm__("s_09693930");
extern const CHBTraceInfo traceCallList __asm__("d_09d003e8");
extern const char callListFormat[] __asm__("s_0969397c");
extern const char trueText[] __asm__("s_0969396c");
extern const char falseText[] __asm__("s_09693974");
extern const char gotCallText[] __asm__("s_096939d0");
extern const char callEndedText[] __asm__("s_096939fc");
extern const char disconnectHeadsetText[] __asm__("s_09693a2c");
extern const CHBTraceInfo traceHandsfreeMode __asm__("d_09d003dc");
extern const char modeInvalidFormat[] __asm__("s_09693a9c");
extern const char modeFormat[] __asm__("s_09693adc");
extern const CHBTraceInfo traceSetModeFailed __asm__("d_09d003d0");
extern const char setModeFailedFormat[] __asm__("s_09693b08");
extern const char setModeFormat[] __asm__("s_09693b3c");
extern const char carServiceName[] __asm__("s_09693be0");
extern const char telephonyName[] __asm__("s_09693bf4");
extern const char bluetoothName[] __asm__("s_09693bcc");
extern const CHBTraceInfo traceCtor __asm__("d_09d00454");
extern const char startedText[] __asm__("s_09693c08");

const char *conManEnumName(const CEnumName *table, int value)
{
    int i;
    for (i = 0; table[i].name; i++)
        if (value == table[i].value)
            return table[i].name;
    CHBString s;
    if (i == 0)
        s = enumTableEmptyText;
    else
        s.format(enumUnknownFormat, table[i - 1].name, value);
    return s.c_str();
}

void CConMan::processEvent(const CHBTimerEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    if (event.m_timerId == mTimerSwitchHfp) {
        if (!mbSwitchHfp) {
            trace.error(unexpectedExpiryText);
        } else {
            trace.info(timerExpiredText);
            mbSwitchHfp = 0;
            disconnectBtTel();
        }
    }
}

void CConMan::onClampSignalUpdate(const int &clampS, const int &validity)
{
    CHBTrace trace(&traceClampSignal);
    if (validity != 2) {
        trace.error(clampInvalidFormat, conManEnumName(validityNames, validity));
    } else {
        mbClampS = clampS;
        trace.info(clampFormat, mbClampS ? textOn : textOff, mbTelOn ? textOn : textOff, conManEnumName(telDeviceNames, mTelDevice));
        if (mbClampS) {
            mbSwitchHfp = 0;
            mTimerSwitchHfp.stop();
        } else {
            prepareDisconnectBtTel(false);
        }
    }
}

void CConMan::prepareDisconnectBtTel(bool failed)
{
    CHBTrace trace(&tracePrepareDisconnect);
    trace.info(prepareFormat, mbClampS ? textOn : textOff, mbTelOn ? textOn : textOff, conManEnumName(telDeviceNames, mTelDevice),
               mbActiveCalls ? callActiveText : noCallText);
    if (mbClampS) {
        mbSwitchHfp = 0;
        mTimerSwitchHfp.stop();
    } else if (!mbActiveCalls) {
        disconnectBtTel();
    } else if (mTelDevice == 5) {
        int validity;
        int mode = getHandsFreeMode(validity);
        if (validity != 2) {
            trace.error(prepareInvalidFormat, conManEnumName(validityNames, validity));
            disconnectBtTel();
        } else {
            trace.info(prepareModeFormat, conManEnumName(handsFreeModeNames, mode));
            if (mode) {
                disconnectBtTel();
            } else if (!mbSwitchHfp || failed) {
                trace.info(setPrivateText);
                requestSetHandsFreeMode(4);
                if (!failed) {
                    trace.info(startTimerText);
                    mbSwitchHfp = 1;
                    mTimerSwitchHfp.start(3000, 1);
                }
            }
        }
    }
}

void CConMan::disconnectBtTel()
{
    CHBTrace trace(&traceDisconnect);
    trace.info(disconnectFormat, mbClampS ? textOn : textOff, mbTelOn ? textOn : textOff, conManEnumName(telDeviceNames, mTelDevice),
               mbActiveCalls ? callActiveText : noCallText);
    mbSwitchHfp = 0;
    mTimerSwitchHfp.stop();
    if (!mbClampS && (!mbActiveCalls || mTelDevice == 5) && (mTelDevice < 1 || mTelDevice > 3)) {
        trace.info(disconnectSimapText);
        requestDisconnectService(4);
        trace.info(disconnectHfpText);
        requestDisconnectService(2);
    }
}

void CConMan::onActivationStateUpdate(const int &state, const int &validity)
{
    CHBTrace trace(&traceActivationState);
    if (validity == 2) {
        trace.info(activationFormat, conManEnumName(activationStateNames, state));
        int off = state != 5 && state != 1 && state != 7 && state != 9;
        if (off) {
            if (mbTelOn) {
                mbTelOn = 0;
                prepareDisconnectBtTel(false);
            }
        } else {
            mbTelOn = 1;
        }
    }
}

void CConMan::onCallListUpdate(const CTelCallListInfo &calls, const int &validity)
{
    CHBTrace trace(&traceCallList);
    int count = calls.m_count;
    trace.info(callListFormat, count, mbActiveCalls ? trueText : falseText);
    int active = calls.m_count > 0;
    if (mbActiveCalls != active) {
        mbActiveCalls = active;
        if (active) {
            trace.warning(gotCallText);
        } else {
            trace.warning(callEndedText);
            trace.info(disconnectHeadsetText);
            requestDisconnectService(8);
            if (!mbClampS || !mbTelOn)
                prepareDisconnectBtTel(false);
        }
    }
}

void CConMan::onHandsfreeModeUpdate(const int &mode, const int &validity)
{
    CHBTrace trace(&traceHandsfreeMode);
    if (validity != 2) {
        trace.error(modeInvalidFormat, conManEnumName(validityNames, validity));
    } else {
        trace.info(modeFormat, conManEnumName(handsFreeModeNames, mode));
        mHfMode = -1;
        if (mbSwitchHfp)
            prepareDisconnectBtTel(false);
    }
}

void CConMan::requestSetHandsFreeModeFailed(int error)
{
    CHBTrace trace(&traceSetModeFailed);
    trace.error(setModeFailedFormat, conManEnumName(validityNames, error));
    if (mbSwitchHfp) {
        prepareDisconnectBtTel(true);
    } else if (mHfMode != -1) {
        trace.info(setModeFormat, conManEnumName(handsFreeModeNames, mHfMode));
        requestSetHandsFreeMode(mHfMode);
    }
}

CConMan::~CConMan()
{
    conMan = 0;
}

CConMan::CConMan()
    : CSPHCarServiceClientBase((void *)carServiceName), CSPHTelephonyClientBase((void *)telephonyName),
      CSPHBluetoothClientBase((void *)bluetoothName), CSPHBtPresCtrlClientBase((void *)bluetoothName),
      CSPHBluetoothPrioManagementClientBase((void *)bluetoothName), mTimerSwitchHfp(this), mTelDevice(0), mbTelOn(0),
      mbActiveCalls(0), mbClampS(0), mbSwitchHfp(0), mHfMode(-1)
{
    CHBTrace trace(&traceCtor);
    conMan = this;
    trace.info(startedText);
    CSPHCarServiceClientBase::request(0xc0000003, true);
    CSPHTelephonyClientBase::request(0xc0000007, true);
    CSPHTelephonyClientBase::request(0xc0000000, true);
    CSPHTelephonyClientBase::request(0xc0000005, true);
    CSPHBluetoothPrioManagementClientBase::request(0xc0000000, true);
}
