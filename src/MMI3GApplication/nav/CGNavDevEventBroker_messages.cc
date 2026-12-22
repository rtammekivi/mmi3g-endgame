/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevEventBroker.h"

extern const char s_processingEventWithFuncID[] __asm__("s_098419b4");
extern const char s_removeNotification[] __asm__("s_098419dc");
extern const char s_eventBrokerForwardingEventTo[] __asm__("s_098419f0");
extern const char s_warningEventNotProcessedWithFuncID[] __asm__("s_09841a18");
extern const char s_broadcastingEventFromSm[] __asm__("s_09841b28");
extern const char s_broadcastingEventFromLogdevlistener[] __asm__("s_09841b48");
extern const char s_forwardingTo[] __asm__("s_09841b70");
extern const CHBTraceInfo traceBaseCGNavDevEventBroker __asm__("d_09d0f590");

void CGNavDevEventBroker::enableNotifications()
{
    if (m_controller->isConnected()) {
        for (CGNavDevFunctionIterator function = m_routes.functions(); function.isValid(); function.next())
            enableNotification(function.functionId());
    }
}

void CGNavDevEventBroker::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    int isProcessed = 0;
    if (trace.isEnabled(64))
        trace.debug(s_processingEventWithFuncID, mostFunctionName(message.functionId()), message.functionId());
    switch (message.operation()) {
    case 1:
    case 2:
        case 7: {
            CGNavDevReceiverIterator receiver = m_routes.receivers(message);
            if (m_routes.activeCount(message.functionId()) == 0 && !m_isKeepingNotifications) {
                if (trace.isEnabled(64))
                    trace.debug(s_removeNotification);
                disableNotification(message.functionId());
            }
            for (; receiver.isValid(); receiver.next()) {
                CGNavDevMachine *machine = receiver.machine();
                if (trace.isEnabled(64))
                    trace.debug(s_eventBrokerForwardingEventTo, machine->name().c_str());
                machine->processMessage(message);
                isProcessed = 1;
            }
            break;
        }
    case 0:
    case 4:
        case 8: {
            CGNavDevReceiverIterator receiver = m_routes.receivers(message);
            if (m_routes.activeCount(message.functionId()) == 0 && !m_isKeepingNotifications) {
                if (trace.isEnabled(64))
                    trace.debug(s_removeNotification);
                disableNotification(message.functionId());
            }
            for (; receiver.isValid(); receiver.next()) {
                CGNavDevMachine *machine = receiver.machine();
                if (trace.isEnabled(64))
                    trace.debug(s_eventBrokerForwardingEventTo, machine->name().c_str());
                machine->processError(message);
                isProcessed = 1;
            }
            break;
        }
    }
    if (!isProcessed)
        trace.warning(s_warningEventNotProcessedWithFuncID, mostFunctionName(message.functionId()), message.functionId());
}

void CGNavDevEventBroker::sendEvent(const CGNavDevEvent &event, CGNavDevMachine *sender)
{
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (sender) {
        if (trace.isEnabled(64))
            trace.debug(s_broadcastingEventFromSm, sender->name().c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_broadcastingEventFromLogdevlistener);
    }
    for (int i = 0; i < m_machines.count(); i++) {
        CGNavDevMachine *machine = m_machines.at(i);
        bool isReceiver = machine != sender && machine;
        if (isReceiver) {
            if (trace.isEnabled(64))
                trace.debug(s_forwardingTo, machine->name().c_str());
            machine->processEvent(event);
        }
    }
}
