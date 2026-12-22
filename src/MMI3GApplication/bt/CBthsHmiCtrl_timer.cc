/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CBthsKeyListC1Ev=0x08073e7c _ZN12CBthsKeyListD1Ev=0x0804d504 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceProcessTimerEvent __asm__("d_09cfcba8");
extern const char msgProcessTimerEvent[] __asm__("s_0965ce80");
extern const char testNumber[] __asm__("s_0965cea8");
extern const char msgSwitchOnTimeout[] __asm__("s_0965ceb0");
extern const char msgSwitchOffTimeout[] __asm__("s_0965cedc");
extern const char msgSelectOperatorTimeout[] __asm__("s_0965cf08");
extern const char msgDialTimeout[] __asm__("s_0965cf40");
extern const char msgPhoneEnableTimeout[] __asm__("s_0965cf6c");
extern const char msgChangeCodeTimeout[] __asm__("s_0965cf98");
extern const char msgOperatorListTimeout[] __asm__("s_0965cfcc");
extern const char msgHangupTimeout[] __asm__("s_0965d000");
extern const char msgReleaseTimeout[] __asm__("s_0965d02c");
extern const char msgResumeTimeout[] __asm__("s_0965c0f0");
extern const char msgSwapTimeout[] __asm__("s_0965c11c");
extern const char msgHoldTimeout[] __asm__("s_0965c148");
extern const char msgConferenceTimeout[] __asm__("s_0965d058");
extern const char msgAcceptTimeout[] __asm__("s_0965d08c");
extern const char msgHandsFreeTimeout[] __asm__("s_0965d0bc");
extern const char msgServiceCodeTimeout[] __asm__("s_0965d0f0");
extern const char msgCallWaitingTimeout[] __asm__("s_0965d120");
extern const char msgCallForwardTimeout[] __asm__("s_0965d154");
extern const char msgFacilityLockTimeout[] __asm__("s_0965d188");
extern const char msgClirTimeout[] __asm__("s_0965d1bc");
extern const char msgUnknownRequest[] __asm__("s_0965d1e4");
extern const char msgServiceTimer[] __asm__("s_0965d210");
extern const char msgOtherTimer[] __asm__("s_0965d234");

void CBthsHmiCtrl::processTimerEvent(const CBthsTimerEvent &event)
{
    int userData = 0;
    CHBTrace trace(&traceProcessTimerEvent);
    trace.info(msgProcessTimerEvent, m_access.bthsId());
    if (event.m_timer == m_request.m_timer) {
        m_request.m_timer->stop();
        if (m_request.m_testState != 0) {
            CBthsKeyList keys;
            switch (m_request.m_testState) {
            case 1:
                requestDial(0, 0, testNumber, 25, userData);
                m_request.m_testState = 2;
                m_request.m_timer->start(2000, 1);
                break;
            case 2:
                m_request.m_testState = 3;
                m_request.m_timer->start(2000, 1);
                break;
            case 3:
                keys.resize(0, 0);
                keys.append(0x4000020e);
                keys.append(0x400001f0);
                m_request.m_testState = 4;
                m_request.m_timer->start(2000, 1);
                break;
            default:
                m_request.m_testState = 0;
                break;
            }
        } else {
            switch (m_request.m_state) {
            case 10:
                if (m_access.api())
                    m_access.api()->respSwitchOn(5, m_request.m_userData);
                trace.info(msgSwitchOnTimeout);
                break;
            case 11:
                if (m_access.api())
                    m_access.api()->respSwitchOff(5, m_request.m_userData);
                trace.info(msgSwitchOffTimeout);
                break;
            case 14:
                if (m_access.api())
                    m_access.api()->respSelectNetworkOperator(5, m_request.m_userData);
                trace.info(msgSelectOperatorTimeout);
                break;
            case 15:
                if (m_access.api())
                    m_access.api()->respDialNumber(m_request.m_dialId, 5, m_request.m_userData);
                trace.info(msgDialTimeout);
                break;
            case 16:
                if (m_access.api())
                    m_access.api()->respPhoneEnable(5, m_request.m_userData);
                trace.info(msgPhoneEnableTimeout);
                break;
            case 22:
                if (m_access.api())
                    m_access.api()->respChangeUnlockCode(5, m_request.m_userData);
                trace.info(msgChangeCodeTimeout);
                break;
            case 13:
                if (m_access.api())
                    m_access.api()->respReadOperatorList(0, 0, 5, m_request.m_userData);
                trace.info(msgOperatorListTimeout);
                break;
            case 2:
                if (m_access.api())
                    m_access.api()->respHangupCall(5, m_request.m_userData);
                trace.info(msgHangupTimeout);
                break;
            case 4:
                if (m_access.api())
                    m_access.api()->respMPYRelease(5, m_request.m_userData);
                trace.info(msgReleaseTimeout);
                break;
            case 0:
                if (m_access.api())
                    m_access.api()->respResume(5, m_request.m_userData);
                trace.info(msgResumeTimeout);
                break;
            case 5:
                if (m_access.api())
                    m_access.api()->respMPYSwap(5, m_request.m_userData);
                trace.info(msgSwapTimeout);
                break;
            case 1:
                if (m_access.api())
                    m_access.api()->respHold(5, m_request.m_userData);
                trace.info(msgHoldTimeout);
                break;
            case 7:
                if (m_access.api())
                    m_access.api()->respMPYConference(5, m_request.m_userData);
                trace.info(msgConferenceTimeout);
                break;
            case 3:
                if (m_access.api())
                    m_access.api()->respAcceptCall(5, m_request.m_userData);
                trace.info(msgAcceptTimeout);
                break;
            case 8:
                if (m_access.api())
                    m_access.api()->respHandsFreeOnOff(5, m_request.m_userData);
                trace.info(msgHandsFreeTimeout);
                break;
            case 17:
                if (m_access.api())
                    m_access.api()->respServiceCode(5, m_request.m_userData);
                trace.info(msgServiceCodeTimeout);
                break;
            case 18:
                if (m_access.api())
                    m_access.api()->respCallWaitingState(0, 0, 5, m_request.m_userData);
                trace.info(msgCallWaitingTimeout);
                setServiceRequest(0);
                break;
            case 19:
                if (m_access.api())
                    m_access.api()->respCallForward(0, 0, 5, m_request.m_userData);
                trace.info(msgCallForwardTimeout);
                break;
            case 20:
                if (m_access.api())
                    m_access.api()->respFacilityLock(0, 0, 5, m_request.m_userData);
                trace.info(msgFacilityLockTimeout);
                break;
            case 21:
                if (m_access.api())
                    m_access.api()->respCLIR(0, 2, 5, m_request.m_userData);
                trace.info(msgClirTimeout);
                break;
            default:
                trace.info(msgUnknownRequest);
                goto done;
            }
            endRequest();
        }
    } else if (event.m_timer == m_request.m_serviceTimer) {
        if (m_updater) {
            trace.info(msgServiceTimer);
            m_updater->m_update->init();
        }
    } else {
        trace.info(msgOtherTimer);
        m_access.processEvent(event);
    }
done:;
}
