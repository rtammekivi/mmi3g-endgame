/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"
#include "CSGNavEvents.h"

extern const char s_nop_SO_GetVicinityDescriptionResult[] __asm__("s_093f2e70");
extern const char s_invalid_SO_GetVicinityDescriptionResult[] __asm__("s_093f2ec0");
extern const char s_dataInvalid_SO_GetVicinityDescriptionResult[] __asm__("s_093f2f14");
extern const char s_requestError_SO_GetVicinityDescriptionResult[] __asm__("s_093f2f6c");
extern const char s_requestBusy_SO_GetVicinityDescriptionResult[] __asm__("s_093f2fc4");
extern const char s_receivedSOGetVicinityDescriptionResult[] __asm__("s_093f301c");
extern const char s_couldNotRead_ResultCode[] __asm__("s_093f3048");
extern const char s_couldNotRead_CurrentLD[] __asm__("s_093f3074");
extern const char s_couldNotRead_NextLD[] __asm__("s_093f30a0");
extern const char s_couldNotRead_PreviousLD[] __asm__("s_093f30c8");
extern const char s_couldNotRead_CurrentSignPost[] __asm__("s_093f30f4");
extern const char s_couldNotRead_NextSignPost[] __asm__("s_093f3124");
extern const char s_couldNotRead_PreviousSignPost[] __asm__("s_093f3150");
extern const char s_receivedResultCode[] __asm__("s_093f3180");
extern const char s_startingTimerWithIntervall[] __asm__("s_093f3198");
extern const char s_nop_SO_PosPosition[] __asm__("s_093f31bc");
extern const char s_invalid_SO_PosPosition[] __asm__("s_093f31fc");
extern const char s_dataInvalid_SO_PosPosition[] __asm__("s_093f3240");
extern const char s_requestError_SO_PosPosition[] __asm__("s_093f3288");
extern const char s_requestBusy_SO_PosPosition[] __asm__("s_093f32d0");
extern const char s_couldNotRead_SO_PosPosition[] __asm__("s_093f3318");
extern const char s_nop_SO_PosPositionDescription[] __asm__("s_093f3348");
extern const char s_invalid_SO_PosPositionDescription[] __asm__("s_093f3390");
extern const char s_dataInvalid_SO_PosPositionDescription[] __asm__("s_093f33dc");
extern const char s_requestError_SO_PosPositionDescription[] __asm__("s_093f3430");
extern const char s_requestBusy_SO_PosPositionDescription[] __asm__("s_093f3484");
extern const char s_couldNotRead_SO_PosPositionDescription[] __asm__("s_093f34d8");
extern const char s_nop_SO_PosPositionAttributes[] __asm__("s_093f3514");
extern const char s_invalid_SO_PosPositionAttributes[] __asm__("s_093f355c");
extern const char s_dataInvalid_SO_PosPositionAttributes[] __asm__("s_093f35a8");
extern const char s_requestError_SO_PosPositionAttributes[] __asm__("s_093f35f8");
extern const char s_requestBusy_SO_PosPositionAttributes[] __asm__("s_093f364c");
extern const char s_couldNotRead_SO_PosPositionAttributes[] __asm__("s_093f369c");
extern const CHBTraceInfo traceStatemachineSO __asm__("d_09a6dad4");

void CGNavAppSOSM::processNavEvent(const CNavCtrlEvent &event)
{
    CHBTrace trace(&traceStatemachineSO);
    if (event.m_id == 0x80000009) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_GetVicinityDescriptionResult, s_invalid_SO_GetVicinityDescriptionResult, s_dataInvalid_SO_GetVicinityDescriptionResult, s_requestError_SO_GetVicinityDescriptionResult, s_requestBusy_SO_GetVicinityDescriptionResult)
    }
    if (event.m_id == 0x80000009) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedSOGetVicinityDescriptionResult);
        int resultCodeState;
        int resultCode = m_ctrl->getNav()->getResultCode(resultCodeState);
        if (resultCodeState != 2)
            trace.warning(s_couldNotRead_ResultCode);
        if (resultCodeState == 2) {
            int currentLDState;
            const CNavLocation &currentLD = m_ctrl->getNav()->getCurrentLD(currentLDState);
            if (currentLDState != 2)
                trace.warning(s_couldNotRead_CurrentLD);
            if (currentLDState == 2) {
                int nextLDState;
                const CNavLocation &nextLD = m_ctrl->getNav()->getNextLD(nextLDState);
                if (nextLDState != 2)
                    trace.warning(s_couldNotRead_NextLD);
                if (nextLDState == 2) {
                    int previousLDState;
                    const CNavLocation &previousLD = m_ctrl->getNav()->getPreviousLD(previousLDState);
                    if (previousLDState != 2)
                        trace.warning(s_couldNotRead_PreviousLD);
                    if (previousLDState == 2) {
                        int currentSignPostState;
                        const CNavSignpost &currentSignPost = m_ctrl->getNav()->getCurrentSignPost(currentSignPostState);
                        if (currentSignPostState != 2)
                            trace.warning(s_couldNotRead_CurrentSignPost);
                        if (currentSignPostState == 2) {
                            int nextSignPostState;
                            const CNavSignpost &nextSignPost = m_ctrl->getNav()->getNextSignPost(nextSignPostState);
                            if (nextSignPostState != 2)
                                trace.warning(s_couldNotRead_NextSignPost);
                            if (nextSignPostState == 2) {
                                int previousSignPostState;
                                const CNavSignpost &previousSignPost = m_ctrl->getNav()->getPreviousSignPost(previousSignPostState);
                                if (previousSignPostState != 2)
                                    trace.warning(s_couldNotRead_PreviousSignPost);
                                if (previousSignPostState == 2) {
                                if (trace.isEnabled(64))
                                    trace.debug(s_receivedResultCode, resultCode);
                                if (resultCode == 0) {
                                    CGNavAppVicinity vicinity;
                                    vicinity.m_currentLocation = currentLD;
                                    vicinity.m_nextLocation = nextLD;
                                    vicinity.m_previousLocation = previousLD;
                                    vicinity.m_currentSignpost = currentSignPost;
                                    vicinity.m_nextSignpost = nextSignPost;
                                    vicinity.m_previousSignpost = previousSignPost;
                                    vicinity.m_0 = ++m_updateId;
                                    m_ctrl->setSO_VicinityDescription(vicinity);
                                }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (m_interval) {
            if (trace.isEnabled(64))
                trace.debug(s_startingTimerWithIntervall, m_interval);
            m_timer.start(m_interval, 1);
        }
        return;
    }
    if (event.m_id == 0xc000000a) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_PosPosition, s_invalid_SO_PosPosition, s_dataInvalid_SO_PosPosition, s_requestError_SO_PosPosition, s_requestBusy_SO_PosPosition)
        int positionState;
        m_position = m_ctrl->getNav()->getSO_PosPosition(positionState);
        if (positionState != 2)
            trace.warning(s_couldNotRead_SO_PosPosition);
        if (positionState == 2) {
            m_ctrl->setSO_PosPostion(m_position);
            return;
        }
    }
    if (event.m_id == 0xc000000b) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_PosPositionDescription, s_invalid_SO_PosPositionDescription, s_dataInvalid_SO_PosPositionDescription, s_requestError_SO_PosPositionDescription, s_requestBusy_SO_PosPositionDescription)
        int descriptionState;
        const CNavLocation &description = m_ctrl->getNav()->getSO_PosPositionDescription(descriptionState);
        if (descriptionState != 2)
            trace.warning(s_couldNotRead_SO_PosPositionDescription);
        if (descriptionState == 2) {
            m_ctrl->setSO_PosPostionDescription(description);
            return;
        }
    }
    if (event.m_id == 0xc000002b) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_PosPositionAttributes, s_invalid_SO_PosPositionAttributes, s_dataInvalid_SO_PosPositionAttributes, s_requestError_SO_PosPositionAttributes, s_requestBusy_SO_PosPositionAttributes)
        int attributesState;
        const CNavPositionAttributes &attributes = m_ctrl->getNav()->getSO_PosPositionAttributes(attributesState);
        if (attributesState != 2)
            trace.warning(s_couldNotRead_SO_PosPositionAttributes);
        if (attributesState == 2) {
            m_ctrl->setSO_PosPostionAttributes(attributes);
            return;
        }
    }
}
