/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringD1Ev=0x08609ae0 _ZN21CASWDLSendDlModeEntryC1Ev=0x086c79cc _ZN9CSWStringD2Ev=0x08609ae0 */
/* asmtree-syms: */
#include "CASWDLSendDlModeList.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_traceAvailable __asm__("d_09ce5240");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce524c");
extern const CHBTraceInfo s_traceUnavailable __asm__("d_09ce5258");
extern const CHBTraceInfo s_traceInit __asm__("d_09ce5234");
extern const char s_added[] __asm__("s_095c7900");
extern const char s_prefix[] __asm__("s_095c791c");

CASWDLSendDlModeEntry *CASWDLSendDlModeList::searchAvailableEntries()
{
    CHBTrace trace(&s_traceAvailable);
    m_current = -1;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLSendDlModeEntry &entry = m_entries.at(i);
        if (!entry.m_isDone && !entry.m_isUnavailable) {
            m_current = i;
            break;
        }
    }
    return m_current != -1 ? &m_entries.at(m_current) : 0;
}

void CASWDLSendDlModeList::checkForUnavailableDeviceIDs()
{
    CHBTrace trace(&s_traceCheck);
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLSendDlModeEntry &entry = m_entries.at(i);
        if (!entry.m_isDone && !entry.m_isUnavailable) {
            CSWModule *module = m_container->dataBase()->findModule(entry.m_name, entry.m_number);
            if (module && m_deviceInfo->device() == module->m_id)
                entry.m_isUnavailable = 1;
        }
    }
}

CASWDLSendDlModeEntry *CASWDLSendDlModeList::searchUnavailableEntries()
{
    CHBTrace trace(&s_traceUnavailable);
    m_current = -1;
    int count = m_entries.count();
    for (int i = 0; i < count; ++i) {
        CASWDLSendDlModeEntry &entry = m_entries.at(i);
        if (!entry.m_isDone && entry.m_isUnavailable) {
            CSWModule *module = m_container->dataBase()->findModule(entry.m_name, entry.m_number);
            if (module) {
                int id = module->m_id;
                if (id != m_deviceInfo->device()) {
                    m_current = i;
                    break;
                }
            }
        }
    }
    return m_current != -1 ? &m_entries.at(m_current) : 0;
}

void CASWDLSendDlModeList::initList()
{
    CHBTrace trace(&s_traceInit);
    destroyList();
    CSWModuleList *modules = m_container->dataBase();
    int count = modules->count();
    for (int i = 0; i < count; ++i) {
        CSWString name = modules->at(i).name();
        CASWDLSendDlModeEntry entry;
        entry.m_name = name;
        entry.m_number = modules->at(i).number();
        m_entries.append(entry);
        trace.info(s_added, s_prefix, name.c_str(), entry.m_number);
    }
}
