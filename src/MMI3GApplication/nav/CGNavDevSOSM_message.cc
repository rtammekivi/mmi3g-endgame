/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1ERKiS1_=0x080c0750 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavPositionC1Ev=0x0833c870 _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN22CGNavDevPositionReportC1Ev=0x08e388b8 _ZN22CGNavDevPositionReportD1Ev=0x08e38900 _ZN26CGNavDevPositionAttributesC1Ev=0x0833c740 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevSOSM.h"

#include "CHBByteStream.h"

extern const char s_receivedPosPositionRHS[] __asm__("s_098492d0");
extern const char s_requestingPosPositionDescription[] __asm__("s_09849300");
extern const char s_receivedPosPositionAttributes[] __asm__("s_09849324");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_09849348");
extern const char s_receivedErrorOnPosPositionDescription[] __asm__("s_09849180");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_098491ac");
extern const char s_state[] __asm__("s_098492a8");
extern const char s_sIdle[] __asm__("s_09849278");
extern const char s_sDisconnected[] __asm__("s_09849280");
extern const char s_sWaitForDescription[] __asm__("s_09849290");
extern const char s_format[] __asm__("s_098492a4");
extern const CHBTraceInfo traceNavigationTopicSO __asm__("d_09d0f7dc");
void CGNavDevSOSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicSO);
    if (message.functionId() == 0x243) {
        CGNavDevPositionReport report;
        CNavPosition position;
        if (controller()->device().position().position(report) == 1) {
            position.setHeading(report.m_heading);
            position.setSpeed(report.m_speed);
            position.setRadius(report.m_radius);
            position.setCoordinates(CNavGeoPos(report.m_longitude, report.m_latitude));
            if (!(position.getCoordinates() == controller()->position().getCoordinates())) {
                if (trace.isEnabled(64))
                    trace.debug(s_receivedPosPositionRHS, report.m_longitude, report.m_latitude, report.m_radius, report.m_heading, report.m_speed);
                if (trace.isEnabled(64))
                    trace.debug(s_requestingPosPositionDescription);
                controller()->device().position().requestDescription();
                setState(state() | (1 << STATE_WAITING_FOR_DESCRIPTION));
            }
            controller()->setSO_PosPosition(position);
        }
        return;
    }
    if (message.functionId() == 0xf43) {
        CGNavDevPositionAttributes attributes;
        CGNavDevPositionAttributesStatus *status = controller()->device().functions()->positionAttributes();
        attributes.setCountry(status->country().get());
        attributes.setRoadClass(status->roadClass().get());
        attributes.setRoadType(status->roadType().get());
        attributes.setSpeedLimit(status->speedLimit().get());
        attributes.setSpeedUnit(status->speedUnit().get());
        attributes.setDrivingSide(status->drivingSide().get());
        CHBMemoryStream stream(status->extensions().get());
        unsigned char type = 0;
        unsigned char value = 0;
        stream.rewind();
        for (unsigned i = 0; i < (unsigned)stream.size(); i += 2) {
            reinterpret_cast<CHBInputStream &>(stream).readBytes(&type, 1);
            reinterpret_cast<CHBInputStream &>(stream).readBytes(&value, 1);
            if (type == 1)
                attributes.setExtension(value);
        }
        if (trace.isEnabled(64))
            trace.debug(s_receivedPosPositionAttributes, attributes.toString().c_str());
        controller()->setSO_PosPositionAttributes(attributes);
        return;
    }
    if (message.functionId() == 0x444) {
        CNavTripStart description;
        setState(state() & ~(1 << STATE_WAITING_FOR_DESCRIPTION));
        if (controller()->device().position().description(description)) {
            CNavLocation location;
            location = navLocation(location, description);
            controller()->setSO_PosPositionDescription(location);
        }
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevSOSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicSO);
    if (message.functionId() == 0x444) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnPosPositionDescription);
        setState(state() & ~(1 << STATE_WAITING_FOR_DESCRIPTION));
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

CHBString CGNavDevSOSM::stateText() const
{
    CHBString text;
    text.format(s_state, name().c_str(), (state() & (1 << STATE_IDLE)) ? s_sIdle : s_sDisconnected, (((unsigned)state() >> STATE_WAITING_FOR_DESCRIPTION) & 1) ? s_sWaitForDescription : s_format, state());
    return text;
}
