/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavTripStartC1ERKS_=0x08e3abd4 _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN16CGNavDevTestTripC1Ev=0x08e34a44 _ZN16CGNavDevTestTripD1Ev=0x08e34a98 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"
#include "CGNavDevETCSM.h"

extern const char s_iSNaviDebugReceived[] __asm__("s_0984b870");
extern const char s_answerForDemomode[] __asm__("s_0984b88c");
extern const char s_demoAus[] __asm__("s_0984b8a0");
extern const char s_dEMOEIN[] __asm__("s_0984b8ac");
extern const char s_receivedUnknownResultForDemoAclineCommand[] __asm__("s_0984b8b8");
extern const char s_answerForACLineCommand[] __asm__("s_0984b8f4");
extern const char s_receivedUnknownHandleExpResultForAclineCommand[] __asm__("s_0984b910");
extern const char s_navMetricSystemReceived[] __asm__("s_0984b958");
extern const char s_receiveSensorReplayActiveTripDefinitionCmdRoutesize[] __asm__("s_0984b97c");
extern const char s_navTriggerCommandReceived[] __asm__("s_0984b9bc");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984b9dc");
extern const char s_receivedErrorOnISNaviDebug[] __asm__("s_0984b628");
extern const char s_receivedErrorOnNavTriggerCommand0x[] __asm__("s_0984b648");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_0984b678");
extern const CHBTraceInfo traceNavigationTopicETC __asm__("d_09d0f83c");

void CGNavDevETCSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicETC);
    const CGNavDevMessageData *data = message.data();
    if (message.functionId() == 0xfcd) {
        CHBString answer;
        const unsigned short handle = data->m_senderHandle;
        controller()->device().database().debugAnswer(handle, answer, 1);
        if (trace.isEnabled(64))
            trace.debug(s_iSNaviDebugReceived, answer.c_str());
        if (handle == m_demoModeHandle) {
            m_demoModeHandle = -1;
            if (trace.isEnabled(64))
                trace.debug(s_answerForDemomode);
            if (answer == CHBString(s_demoAus))
                setDemoModeState(0);
            else if (answer == CHBString(s_dEMOEIN))
                setDemoModeState(1);
            else
            trace.warning(s_receivedUnknownResultForDemoAclineCommand, answer.c_str(), m_command.c_str());
            setState(state() & ~(1 << STATE_SETTING_DEMO_MODE));
        } else if (handle == m_commandHandle) {
            m_commandHandle = -1;
            if (trace.isEnabled(64))
                trace.debug(s_answerForACLineCommand);
            controller()->responseETC_SetACLineCommandResult(answer);
        } else {
            trace.warning(s_receivedUnknownHandleExpResultForAclineCommand, handle, m_commandHandle, answer.c_str(), m_command.c_str());
        }
        return;
    }
    if (message.functionId() == 0x237) {
        const unsigned metricSystem = controller()->device().functions()->metricSystem()->metricSystem().get();
        if (trace.isEnabled(64))
            trace.debug(s_navMetricSystemReceived, navMetricSystemName(metricSystem), metricSystem);
        controller()->setETC_MetricSystem(metricSystem);
        return;
    }
    if (message.functionId() == 0xfca) {
        int command = 0;
        CGNavDevTestTrip trip;
        CNavRoute route;
        controller()->device().requests().testTrip(command, trip);
        CNavTripStart start(trip.start());
        CNavLocation location;
        location = navLocation(location, start);
        route = navRoute(route, trip);
        if (trace.isEnabled(64))
            trace.debug(s_receiveSensorReplayActiveTripDefinitionCmdRoutesize, command, *&trip.m_stations.m_count);
        const unsigned testCommand = command;
        controller()->setETC_TestStartPosition(location);
        controller()->setETC_TestRoute(route);
        controller()->setETC_TestCommand(testCommand);
        return;
    }
    if (message.functionId() == 0xfcc) {
        const unsigned short result = controller()->device().functions()->triggerCommand()->result().get();
        if (trace.isEnabled(64))
            trace.debug(s_navTriggerCommandReceived, result);
        controller()->responseETC_TriggerCommandResult(result);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevETCSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicETC);
    const CGNavDevMessageData *data = message.data();
    if (message.functionId() == 0xfcd) {
        controller()->device().functions()->debugCommand()->removeSession(data->m_senderHandle);
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnISNaviDebug);
    }
    if (message.functionId() == 0xfcc) {
        const unsigned char error = controller()->device().functions()->triggerCommand()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnNavTriggerCommand0x, error);
        controller()->responseETC_TriggerCommandResult(0);
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
