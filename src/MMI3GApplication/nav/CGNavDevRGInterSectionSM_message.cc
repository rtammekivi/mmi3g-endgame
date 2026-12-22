/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN26CGNavDevPositionToManeuverC1Ev=0x0833a09c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGInterSectionSM.h"

extern const char s_xACIntersectionDescriptionArrived[] __asm__("s_09849fa0");
extern const char s_maneuverAnnouncementArrived[] __asm__("s_09849fc8");
extern const char s_positionToManeuverArrived[] __asm__("s_09849fe8");
extern const char s_positionToManeuver[] __asm__("s_0984a004");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984a020");
extern const char s_xACIntersectionDescriptionERRORArrived[] __asm__("s_0984a060");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_0984a08c");
extern const CHBTraceInfo traceTopicRGInterSection __asm__("d_09d0f800");

void CGNavDevRGInterSectionSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicRGInterSection);
    if (message.functionId() == 0xe25 && state() == STATE_WAITING_FOR_DESCRIPTION) {
        if (trace.isEnabled(64))
            trace.debug(s_xACIntersectionDescriptionArrived);
        CGNavDevIntersectionImage *image = controller()->device().functions()->intersectionImage();
        CHBMemoryStream description = image->description().get();
        unsigned short messageId;
        messageId = image->messageId().get();
        controller()->responseRG_GetXACIntersectionDescription(0, messageId, description);
        setState(STATE_IDLE);
        return;
    }
    if (message.functionId() == 0xe20) {
        if (trace.isEnabled(64))
            trace.debug(s_maneuverAnnouncementArrived);
        CHBMemoryStream announcement(controller()->device().functions()->maneuverAnnouncement()->announcement().get());
        controller()->setRG_ManeuverAnnouncement(announcement);
        return;
    }
    if (message.functionId() == 0xe21) {
        if (trace.isEnabled(64))
            trace.debug(s_positionToManeuverArrived);
        CGNavDevManeuverPosition *status = controller()->device().functions()->maneuverPosition();
        CGNavDevPositionToManeuver position;
        position.m_maneuverId = status->maneuverId().get();
        position.m_distance = status->distance().get();
        position.m_vectorId = status->vectorId().get();
        position.m_nextVectorId = status->nextVectorId().get();
        position.m_carPosition = status->carPosition().get();
        position.m_carDirection = status->carDirection().get();
        if (trace.isEnabled(64))
            trace.debug(s_positionToManeuver, position.toString().c_str());
        controller()->setRG_ISZPositionToManeuver(position);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevRGInterSectionSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicRGInterSection);
    if (message.functionId() == 0xe25 && state() == STATE_WAITING_FOR_DESCRIPTION) {
        if (trace.isEnabled(64))
            trace.debug(s_xACIntersectionDescriptionERRORArrived);
        controller()->responseRG_GetXACIntersectionDescription(2, 0, CHBMemoryStream());
        setState(STATE_IDLE);
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
