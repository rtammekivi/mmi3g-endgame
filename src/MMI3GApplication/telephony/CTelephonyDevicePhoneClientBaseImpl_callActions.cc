/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListIiEC1Ev=0x0898fe18 _ZN8CTelListIiE6appendERKi=0x08990dec _ZN8CTelListIiEC1ERKS0_=0x089906cc _ZN8CTelListIiED1Ev=0x089901f4 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo d_09d06c78 __asm__("d_09d06c78");
extern const char s_097013bc[] __asm__("s_097013bc");
extern const CHBTraceInfo d_09d06d98 __asm__("d_09d06d98");
extern const CHBTraceInfo d_09d06c9c __asm__("d_09d06c9c");
extern const char s_09701450[] __asm__("s_09701450");
extern const CHBTraceInfo d_09d06dbc __asm__("d_09d06dbc");
extern const CHBTraceInfo d_09d06ca8 __asm__("d_09d06ca8");
extern const CHBTraceInfo d_09d06cb4 __asm__("d_09d06cb4");
extern const CHBTraceInfo d_09d06cc0 __asm__("d_09d06cc0");
extern const CHBTraceInfo d_09d06d14 __asm__("d_09d06d14");
extern const char s_097014fc[] __asm__("s_097014fc");
extern const CHBTraceInfo d_09d06e34 __asm__("d_09d06e34");
extern const CHBTraceInfo d_09d06d20 __asm__("d_09d06d20");

void CTelephonyDevicePhoneClientBaseImpl::requestMPY_ReplaceFailed(int error)
{
    CHBTrace trace(&d_09d06c78);
    trace.info(s_097013bc, error);
    CTelList<int> states;
    states.append(CALL_REPLACE);
    states.append(CALL_HANGUP);
    processCallActionResult(states, convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::responseMPY_Replace(const int &result, const int &reason)
{
    CHBTrace trace(&d_09d06d98);
    CTelList<int> states;
    states.append(CALL_REPLACE);
    states.append(CALL_HANGUP);
    processCallActionResult(states, convertCallResult(result, reason));
}

void CTelephonyDevicePhoneClientBaseImpl::requestMPY_SwapFailed(int error)
{
    CHBTrace trace(&d_09d06c9c);
    trace.info(s_09701450, error);
    CTelList<int> states;
    states.append(CALL_REPLACE);
    states.append(CALL_HOLD_ACCEPT);
    processCallActionResult(states, convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::responseMPY_Swap(const int &result, const int &reason)
{
    CHBTrace trace(&d_09d06dbc);
    CTelList<int> states;
    states.append(CALL_REPLACE);
    states.append(CALL_HOLD_ACCEPT);
    processCallActionResult(states, convertCallResult(result, reason));
}

void CTelephonyDevicePhoneClientBaseImpl::requestRH_RejectFailed(int error)
{
    CHBTrace trace(&d_09d06ca8);
    CTelList<int> states;
    states.append(CALL_HANGUP);
    processCallActionResult(states, convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::requestRH_AcceptFailed(int error)
{
    CHBTrace trace(&d_09d06cb4);
    CTelList<int> states;
    states.append(CALL_HOLD_ACCEPT);
    processCallActionResult(states, convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::requestRH_HoldFailed(int error)
{
    CHBTrace trace(&d_09d06cc0);
    CTelList<int> states;
    states.append(CALL_HOLD_ACCEPT);
    processCallActionResult(states, convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::requestHangupAllFailed(int error)
{
    CHBTrace trace(&d_09d06d14);
    trace.info(s_097014fc);
    if (m_phone->m_callListFSM->isHangupAllPending()) {
        m_phone->m_callListFSM->processHangupAllResult();
    } else {
        CTelList<int> states;
        states.append(CALL_HANGUP);
        processCallActionResult(states, convertError(error));
    }
}

void CTelephonyDevicePhoneClientBaseImpl::responseHangupAll(const int &result, const int &reason)
{
    CHBTrace trace(&d_09d06e34);
    if (m_phone->m_callListFSM->isHangupAllPending()) {
        m_phone->m_callListFSM->processHangupAllResult();
    } else {
        CTelList<int> states;
        states.append(CALL_HANGUP);
        processCallActionResult(states, convertCallResult(result, reason));
    }
}

void CTelephonyDevicePhoneClientBaseImpl::requestHangupFailed(int error)
{
    CHBTrace trace(&d_09d06d20);
    trace.info(s_097014fc);
    CTelList<int> states;
    states.append(CALL_HANGUP);
    processCallActionResult(states, convertError(error));
}
