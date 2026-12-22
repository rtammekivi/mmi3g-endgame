/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _ZN19CASWDLStartAppEntryC1Ev=0x086c9bfc */
#include "CASWDLStartAppList.h"
#include "CHBTrace.h"

int compareNames(const CSWString &left, const CSWString &right, bool ignoreCase) __asm__("FUN_086e36d8");
void trimName(CSWString &name) __asm__("FUN_08651420");
extern const CHBTraceInfo s_traceAvailable __asm__("d_09ce5360");
extern const CHBTraceInfo s_tracePossible __asm__("d_09ce536c");
extern const CHBTraceInfo s_traceStarted __asm__("d_09ce5378");
extern const CHBTraceInfo s_traceReset __asm__("d_09ce53a8");
extern const CHBTraceInfo s_traceInit __asm__("d_09ce53b4");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce53d8");
extern const CHBTraceInfo s_traceUnavailable __asm__("d_09ce53e4");
extern const CHBTraceInfo s_traceStatus __asm__("d_09ce53f0");
extern const char s_prefix[] __asm__("s_095c83d4");
extern const char s_setCurrent[] __asm__("s_095c847c");
extern const char s_isStarted[] __asm__("s_095c83b0");
extern const char s_isUnavailable[] __asm__("s_095c83e4");
extern const char s_isMissing[] __asm__("s_095c8414");
extern const char s_maxTrials[] __asm__("s_095c8448");
extern const char s_setUnavailable[] __asm__("s_095c849c");
extern const char s_isInvalid[] __asm__("s_095c84cc");
extern const char s_startedNumber[] __asm__("s_095c84ec");
extern const char s_isAvailable[] __asm__("s_095c850c");
extern const char s_maxTrialsNumber[] __asm__("s_095c853c");
extern const char s_notStarted[] __asm__("s_095c856c");
extern const char s_wasStarted[] __asm__("s_095c85a0");
extern const char s_allStarted[] __asm__("s_095c85e4");
extern const char s_separator[] __asm__("s_095c8610");
extern const char s_status[] __asm__("s_095c8614");
extern const char s_resetCheck[] __asm__("s_095c8654");
extern const char s_notReset[] __asm__("s_095c8680");

CASWDLStartAppEntry *CASWDLStartAppList::searchAvailableEntries()
{
    CHBTrace trace(&s_traceAvailable);
    m_current = -1;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        if (!entry.m_isStarted && entry.m_trials < m_maxTrials && !entry.m_isUnavailable) {
            m_current = i;
            trace.info(s_setCurrent, s_prefix, i);
            break;
        }
        if (entry.m_isStarted)
            trace.info(s_isStarted, s_prefix, i, m_entries.at(i).m_name.c_str());
        if (entry.m_isUnavailable)
            trace.info(s_isUnavailable, s_prefix, i, m_entries.at(i).m_name.c_str());
        if (entry.m_isDescriptionMissing)
            trace.info(s_isMissing, s_prefix, i, m_entries.at(i).m_name.c_str());
        if (entry.m_trials >= m_maxTrials)
            trace.info(s_maxTrials, s_prefix, i, m_entries.at(i).m_name.c_str());
    }
    return m_current != -1 ? &m_entries.at(m_current) : 0;
}

void CASWDLStartAppList::checkForUnavailableDeviceIDs()
{
    CHBTrace trace(&s_traceCheck);
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        if (!entry.m_isStarted && entry.m_trials < m_maxTrials && !entry.m_isUnavailable) {
            CSWModule *module = m_container->dataBase()->findModule(entry.m_name, entry.m_number);
            if (module && m_deviceInfo->device() == module->m_id) {
                entry.m_isUnavailable = 1;
                trace.info(s_setUnavailable, s_prefix, entry.m_name.c_str());
            }
        }
    }
}

CASWDLStartAppEntry *CASWDLStartAppList::searchUnavailableEntries()
{
    CHBTrace trace(&s_traceUnavailable);
    m_current = -1;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        if (!entry.m_isStarted && entry.m_trials < m_maxTrials && entry.m_isUnavailable) {
            CSWModule *module = m_container->dataBase()->findModule(entry.m_name, entry.m_number);
            if (module) {
                if (module->id() != m_deviceInfo->device()) {
                    trace.info(s_setCurrent, s_prefix, i);
                    entry.m_isUnavailable = 0;
                    m_current = i;
                    break;
                }
                trace.info(s_isInvalid, s_prefix, entry.m_name.c_str());
            }
        } else {
            if (entry.m_isStarted)
                trace.info(s_startedNumber, s_prefix, entry.m_name.c_str(), entry.m_number);
            if (!entry.m_isUnavailable)
                trace.info(s_isAvailable, s_prefix, entry.m_name.c_str(), entry.m_number);
            if (entry.m_trials >= m_maxTrials)
                trace.info(s_maxTrialsNumber, s_prefix, entry.m_name.c_str(), entry.m_number);
        }
    }
    return m_current != -1 ? &m_entries.at(m_current) : 0;
}

int CASWDLStartAppList::isStartingAnotherDevicePossible()
{
    CHBTrace trace(&s_tracePossible);
    int isPossible = 0;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        if (!entry.m_isStarted && entry.m_trials < m_maxTrials) {
            CSWModule *module = m_container->dataBase()->findModule(entry.m_name, entry.m_number);
            if (module && module->id() != m_deviceInfo->device()) {
                isPossible = 1;
                break;
            }
        }
    }
    return isPossible;
}

int CASWDLStartAppList::checkAllDevicesStarted()
{
    CHBTrace trace(&s_traceStarted);
    int isStarted = 1;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        if (!entry.m_isStarted && entry.m_trials < m_maxTrials) {
            trace.info(s_notStarted, s_prefix, entry.m_name.c_str(), entry.m_number);
            isStarted = 0;
            break;
        }
        trace.info(s_wasStarted, s_prefix, entry.m_name.c_str(), entry.m_number, entry.m_isStarted, entry.m_trials);
    }
    trace.info(s_allStarted, s_prefix, isStarted, count);
    return isStarted;
}

CSWString CASWDLStartAppList::getStatus(const CSWString &prefix)
{
    CHBTrace trace(&s_traceStatus);
    CSWString status;
    trimName(status);
    CSWString separator(s_separator);
    if (!prefix.empty())
        separator = prefix;
    trimName(separator);
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        CSWString name;
        if (entry.m_number)
            name << entry.m_name << (unsigned)entry.m_number;
        else
            name = entry.m_name;
        trimName(name);
        trace.info(s_status, s_prefix, CSWString(name).c_str(), entry.m_isStarted, entry.m_trials,
                   entry.m_isUnavailable, entry.m_isDescriptionMissing);
        if (i == m_current) {
            if (!status.empty())
                status.append(separator);
            CSWString suffix;
            status.append(name + suffix);
        } else if (!entry.m_isStarted && entry.m_trials < m_maxTrials && !entry.m_isUnavailable) {
            if (!status.empty())
                status.append(separator);
            status.append(name);
        } else if (!entry.m_isStarted && entry.m_trials < m_maxTrials && entry.m_isUnavailable) {
            if (!status.empty())
                status.append(separator);
            CSWString unavailable;
            status.append(name);
        }
    }
    return status;
}

bool CASWDLStartAppList::resetStartFlag(const CSWString &name, int number)
{
    CHBTrace trace(&s_traceReset);
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLStartAppEntry &entry = m_entries.at(i);
        trace.info(s_resetCheck, s_prefix, entry.m_name.c_str(), entry.m_number, entry.m_isStarted, entry.m_trials);
        if (entry.m_name == name && entry.m_number == number && entry.m_isStarted && entry.m_trials < m_maxTrials) {
            entry.m_isStarted = 0;
            ++entry.m_trials;
            return true;
        }
    }
    trace.info(s_notReset, s_prefix, name.c_str(), number, m_maxTrials);
    return false;
}

void CASWDLStartAppList::initList(bool isSingle, const CSWString &name)
{
    CHBTrace trace(&s_traceInit);
    destroyList();
    CSWModuleList *modules = m_container->dataBase();
    int count = modules->count();
    for (int i = 0; i < count; ++i) {
        CSWString moduleName = modules->at(i).name();
        CASWDLStartAppEntry entry;
        entry.m_name = moduleName;
        entry.m_number = modules->at(i).number();
        bool isIgnored = m_container->isDeviceIgnored(moduleName, entry.m_number);
        if ((!isSingle && !isIgnored) || (isSingle && compareNames(name, moduleName, true) == 0))
            m_entries.append(entry);
    }
}
