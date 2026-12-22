/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevEventBroker.h"

extern const char s_cGNavDevEventBrokerCpp[] __asm__("s_0984197c");
extern const char s_removeNotificationsOfSM[] __asm__("s_09841994");
extern const char s_observeFuncIDForSMFlags[] __asm__("s_09841a4c");
extern const char s_warningDuplicateEntryToRoutingTableFuncIDForSMFlags[] __asm__("s_09841a74");
extern const char s_removeObservationOfFuncIDForSM[] __asm__("s_09841ac0");
extern const char s_entryFoundInRoutingTableRemoving[] __asm__("s_09841aec");
extern const char s_registeringSM[] __asm__("s_09841b14");
extern const char s_deregisteringSM[] __asm__("s_09841b84");
extern const CHBTraceInfo traceBaseCGNavDevEventBroker __asm__("d_09d0f590");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGNavDevEventBroker::removeObservations(CGNavDevMachine *machine)
{
    if (machine == 0)
        hbAssertFailed(94, s_cGNavDevEventBrokerCpp);
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (trace.isEnabled(64))
        trace.debug(s_removeNotificationsOfSM, machine->name().c_str());
    for (CGNavDevMachineRouteIterator route = m_routes.routesOf(machine); route.isValid(); route.next()) {
        unsigned short functionId = route.functionId();
        if (m_routes.activeCount(functionId) == 1)
            disableNotification(functionId);
    }
    m_routes.removeAll(machine);
}

int CGNavDevEventBroker::observe(unsigned short functionId, CGNavDevMachine *machine, int flags)
{
    if (machine == 0)
        hbAssertFailed(196, s_cGNavDevEventBrokerCpp);
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (trace.isEnabled(64))
        trace.debug(s_observeFuncIDForSMFlags, mostFunctionName(functionId), machine->name().c_str(), flags);
    bool isValid = machine && functionId;
    if (isValid) {
        if (m_routes.isUnused(functionId, machine, flags)) {
            if (m_routes.activeCount(functionId) > 0 || enableNotification(functionId)) {
                m_routes.add(functionId, machine, flags);
                return 1;
            }
        } else {
            trace.warning(s_warningDuplicateEntryToRoutingTableFuncIDForSMFlags, mostFunctionName(functionId), machine->name().c_str(), flags);
        }
    }
    return 0;
}

int CGNavDevEventBroker::removeObservation(unsigned short functionId, CGNavDevMachine *machine)
{
    if (machine == 0)
        hbAssertFailed(229, s_cGNavDevEventBrokerCpp);
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (trace.isEnabled(64))
        trace.debug(s_removeObservationOfFuncIDForSM, mostFunctionName(functionId), machine->name().c_str());
    bool isValid = machine && functionId;
    if (isValid) {
        if (m_routes.contains(functionId, machine)) {
            if (trace.isEnabled(64))
                trace.debug(s_entryFoundInRoutingTableRemoving);
            m_routes.remove(functionId, machine);
            if (m_routes.count(functionId) == 0)
                disableNotification(functionId);
            return 1;
        }
    }
    return 0;
}

void CGNavDevEventBroker::addMachine(CGNavDevMachine *machine)
{
    if (machine == 0)
        hbAssertFailed(254, s_cGNavDevEventBrokerCpp);
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (trace.isEnabled(64))
        trace.debug(s_registeringSM, machine->name().c_str());
    m_machines.append(machine);
    if (m_controller->isConnected())
        machine->onConnected();
}

void CGNavDevEventBroker::removeMachine(CGNavDevMachine *machine)
{
    if (machine == 0)
        hbAssertFailed(267, s_cGNavDevEventBrokerCpp);
    CHBTrace trace(&traceBaseCGNavDevEventBroker);
    if (trace.isEnabled(64))
        trace.debug(s_deregisteringSM, machine->name().c_str());
    removeObservations(machine);
    m_machines.remove(machine);
}
