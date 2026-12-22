/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN21CASWDLUnfinishedEntryC1Ev=0x086c8708 _ZN9CSWStringD2Ev=0x08609ae0 */
/* asmtree-syms: */
#include "CASWDLStartAppListUnfinishedDL.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_traceFind __asm__("d_09ce52dc");
extern const CHBTraceInfo s_traceIsTodo __asm__("d_09ce52ac");
extern const CHBTraceInfo s_traceIsDone __asm__("d_09ce52b8");
extern const CHBTraceInfo s_traceRemove __asm__("d_09ce52a0");
extern const CHBTraceInfo s_traceAddDone __asm__("d_09ce52e8");
extern const CHBTraceInfo s_traceAddTodo __asm__("d_09ce530c");
extern const CHBTraceInfo s_traceTrial __asm__("d_09ce52d0");
extern const CHBTraceInfo s_traceNext __asm__("d_09ce52f4");
extern const CHBTraceInfo s_traceProcess __asm__("d_09ce5300");
extern const CHBTraceInfo s_traceAddEntry __asm__("d_09ce5318");
extern const char s_prefix[] __asm__("s_095c7b8c");
extern const char s_removed[] __asm__("s_095c7c08");
extern const char s_addDone[] __asm__("s_095c7c48");
extern const char s_addTodo[] __asm__("s_095c7e18");
extern const char s_waiting[] __asm__("s_095c7c60");
extern const char s_ignored[] __asm__("s_095c7d64");
extern const char s_giveUp[] __asm__("s_095c7ca4");
extern const char s_send[] __asm__("s_095c7cb4");
extern const char s_broadcast[] __asm__("s_095c7cd4");
extern const char s_waitAnother[] __asm__("s_095c7ce0");
extern const char s_setTimer[] __asm__("s_095c7d18");
extern const char s_noIdea[] __asm__("s_095c7d28");
extern const char s_killTimer[] __asm__("s_095c7bdc");
extern const char s_finished[] __asm__("s_095c7d98");
extern const char s_callNext[] __asm__("s_095c7db0");
extern const char s_retry[] __asm__("s_095c7e30");
extern const char s_dontSend[] __asm__("s_095c7e64");
extern const char s_already[] __asm__("s_095c7ed0");
extern const char s_addIgnored[] __asm__("s_095c7f20");

static inline int isTrue(int value)
{
    return value;
}

CASWDLUnfinishedEntry *CASWDLStartAppListUnfinishedDL::findEntryInTodoList(const CSWModule &module)
{
    CHBTrace trace(&s_traceFind);
    CASWDLUnfinishedEntry *result = 0;
    for (int i = m_todo.count() - 1; i >= 0; --i) {
        CASWDLUnfinishedEntry &entry = m_todo.at(i);
        if (entry.matches(module)) {
            result = &entry;
            break;
        }
    }
    return result;
}

bool CASWDLStartAppListUnfinishedDL::isDeviceInTodoList(const CSWModule &module) const
{
    CHBTrace trace(&s_traceIsTodo);
    for (int i = m_todo.count() - 1; i >= 0; --i) {
        const CASWDLUnfinishedEntry &entry = m_todo.at(i);
        if (entry.matches(module))
            return true;
    }
    return false;
}

bool CASWDLStartAppListUnfinishedDL::isDeviceInDoneList(const CSWModule &module) const
{
    CHBTrace trace(&s_traceIsDone);
    for (int i = m_done.count() - 1; i >= 0; --i) {
        const CASWDLUnfinishedEntry &entry = m_done.at(i);
        if (entry.matches(module))
            return true;
    }
    return false;
}

void CASWDLStartAppListUnfinishedDL::removeDeviceFromTodoList(const CSWModule &module)
{
    CHBTrace trace(&s_traceRemove);
    int count = m_todo.count();
    for (int i = 0; i < count; ++i) {
        CASWDLUnfinishedEntry &entry = m_todo.at(i);
        if (isTrue(compareNames(entry.m_name, module.name(), true) == 0 && entry.m_number == module.number())) {
            trace.info(s_removed, s_prefix, module.name().c_str(), module.number());
            m_todo.removeAt(i);
            break;
        }
    }
}

void CASWDLStartAppListUnfinishedDL::addToDoneList(const CSWModule &module)
{
    CHBTrace trace(&s_traceAddDone);
    trace.info(s_addDone, s_prefix, module.name().c_str(), module.number());
    CASWDLUnfinishedEntry entry;
    CSWString name = module.name();
    entry.m_name = name;
    entry.m_number = module.number();
    m_done.append(entry);
}

void CASWDLStartAppListUnfinishedDL::addToTodoList(const CSWModule &module)
{
    CHBTrace trace(&s_traceAddTodo);
    trace.info(s_addTodo, s_prefix, module.name().c_str(), module.number());
    CASWDLUnfinishedEntry entry;
    CSWString name = module.name();
    entry.m_name = name;
    entry.m_number = module.number();
    m_todo.append(entry);
}

void CASWDLStartAppListUnfinishedDL::processNextTrial(CSWModule *module, bool isWaitAllowed)
{
    CHBTrace trace(&s_traceTrial);
    if (!m_isStopped) {
        if (module) {
            CASWDLUnfinishedEntry *entry = findEntryInTodoList(*module);
            if (entry) {
                if (isWaitAllowed && m_deviceInfo->device() == module->id() && m_isWaiting && m_timer->isRunning()) {
                    trace.info(s_waiting, s_prefix);
                } else {
                    ++entry->m_trials;
                    if (entry->m_trials > m_maxTrials) {
                        trace.info(s_giveUp, s_prefix);
                        removeDeviceFromTodoList(*module);
                        addToDoneList(*module);
                        processNextDeviceInTodoList();
                    } else {
                        m_container->setStartAppPending(true);
                        if (module->id() != m_deviceInfo->device()) {
                            trace.info(s_send, s_prefix, module->name().c_str(), module->id());
                            m_sender->sendTo(CSWString(s_broadcast), 4095, 7, module->id());
                            m_sender->sendStart(module->id());
                            m_isWaiting = 0;
                        } else {
                            trace.info(s_waitAnother, s_prefix);
                        }
                        trace.info(s_setTimer, s_prefix);
                        m_timer->start();
                    }
                }
            }
        } else {
            trace.info(s_noIdea, s_prefix);
            processNextDeviceInTodoList();
        }
    } else {
        trace.info(s_ignored, s_prefix);
    }
}

void CASWDLStartAppListUnfinishedDL::processNextDeviceInTodoList()
{
    CHBTrace trace(&s_traceNext);
    if (m_todo.count() == 0) {
        trace.info(s_killTimer, s_prefix);
        m_timer->stop();
        trace.info(s_finished, s_prefix);
        m_container->setStartAppPending(false);
    } else {
        CSWModule *module = m_container->dataBase()->findModule(m_todo.at(0).m_name, m_todo.at(0).m_number);
        trace.info(s_callNext, s_prefix);
        processNextTrial(module, false);
    }
}

void CASWDLStartAppListUnfinishedDL::processDevice(CSWModule &module)
{
    CHBTrace trace(&s_traceProcess);
    if (m_isStopped && m_container->isIdle() == 1)
        m_isStopped = 0;
    if (m_container->checkModule(0, module)) {
        if (findEntryInTodoList(module) == &m_todo.at(0))
            processNextTrial(&module, false);
    } else if (isDeviceInTodoList(module)) {
        removeDeviceFromTodoList(module);
        addToDoneList(module);
        processNextDeviceInTodoList();
    }
}

void CASWDLStartAppListUnfinishedDL::addEntry(CSWModule &module, bool isForced)
{
    CHBTrace trace(&s_traceAddEntry);
    if (m_isStopped && m_container->isIdle() == 1)
        m_isStopped = 0;
    if (isDeviceInTodoList(module)) {
        if (!m_isStopped) {
            if (findEntryInTodoList(module) == &m_todo.at(0)) {
                trace.info(s_retry, s_prefix);
                if (isForced || m_isWaiting)
                    processNextTrial(&module, false);
                else
                    trace.info(s_dontSend, s_prefix);
            } else {
                trace.info(s_already, s_prefix);
            }
        } else {
            trace.info(s_addIgnored, s_prefix);
        }
    } else if (!isDeviceInDoneList(module)) {
        addToTodoList(module);
        if (m_todo.count() == 1)
            processNextTrial(&module, false);
    }
}
