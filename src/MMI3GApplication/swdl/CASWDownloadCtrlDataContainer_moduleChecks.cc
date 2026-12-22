/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWLock.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int findText(const CSWString &text, const CSWString &part, int start) __asm__("FUN_086e37c4");
void writeHistory(const CSWDeviceList &removed, const CSWDeviceList &added, const CSWString &path) __asm__("FUN_086c6060");

extern const CHBTraceInfo s_traceUpdate __asm__("d_09ce4070");
extern const CHBTraceInfo s_traceCount __asm__("d_09ce4274");
extern const CHBTraceInfo s_traceDevices __asm__("d_09ce42d4");
extern const CHBTraceInfo s_traceMissing __asm__("d_09ce3f2c");
extern const CHBTraceInfo s_traceValidApp __asm__("d_09ce3f38");
extern const CHBTraceInfo s_traceWaiting __asm__("d_09ce3f50");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce419c");
extern const char s_class[] __asm__("s_095b7af0");
extern const char s_file[] __asm__("s_095b7760");
extern const char s_isCounted[] __asm__("s_095b8c0c");
extern const char s_lameClient[] __asm__("s_095b8d74");
extern const char s_invalidApp[] __asm__("s_095b8dbc");
extern const char s_removedEntry[] __asm__("s_095b8de4");
extern const char s_invalidModule[] __asm__("s_095b8e1c");
extern const char s_noValidApp[] __asm__("s_095b8e40");
extern const char s_noValidAppOf[] __asm__("s_095b8e5c");
extern const char s_details[] __asm__("s_095b8e70");
extern const char s_waitingForDL[] __asm__("s_095b8e90");
extern const char s_waitingForDLBy[] __asm__("s_095b8eac");
extern const char s_dash[] __asm__("d_095b7a34");
extern const char s_comma[] __asm__("d_095b7864");
extern const char s_added[] __asm__("d_095b7830");

void CASWDownloadCtrlDataContainer::setModuleUpdate(int update)
{
    CHBTrace trace(&s_traceUpdate);
    CSWLock lock(g_swdlSection);
    m_moduleUpdate = update;
    if (update) {
        CSWDeviceList list = transports();
        int count = m_moduleList->count();
        for (int i = 0; i < count; i++)
            m_moduleList->at(i).collectTransports(list, i);
        copyManager()->selectAll(list.count() > 0);
    }
}

void CASWDownloadCtrlDataContainer::countModules(signed char &updated, signed char &failed, signed char &skipped)
{
    CHBTrace trace(&s_traceCount);
    CSWLock lock(g_swdlSection);
    updated = 0;
    failed = 0;
    skipped = 0;
    int count = m_moduleList->count();
    int i;
    for (i = 0; i < count; i++) {
        CSWModule &module = m_moduleList->at(i);
        switch (module.m_state) {
        case 0:
        case 4:
            if ((module.m_type == 240 && module.m_error == 80) || module.m_type == 241
                || deviceInfo()->device() == module.m_id)
                ++skipped;
            else if ((module.m_type == 240 && module.m_error != 80) || module.m_type == 7)
                ++failed;
            else if (module.m_updated)
                ++updated;
            break;
        }
    }
    if (downloadMode() == 2) {
        CSWDeviceList names(1, 1);
        CSWFileInfoList *files = copyManager()->m_files;
        count = files->count();
        for (i = 0; i < count; i++) {
            CSWFileInfo &file = files->at(i);
            if (!file.m_state && names.find(CSWString(file.m_name)) == -1) {
                if (file.m_selected && !file.m_copy.m_copied) {
                    names.append(CSWString(file.m_name));
                    int j;
                    for (j = i + 1; j < count; j++) {
                        CSWFileInfo &other = files->at(j);
                        if (!other.m_state && other.m_name == file.m_name && (!other.m_selected || other.m_copy.m_copied))
                            break;
                    }
                    if (j >= count)
                        ++updated;
                } else if (file.m_copy.m_copied) {
                    ++failed;
                }
            }
        }
    }
}

void CASWDownloadCtrlDataContainer::computeDownloadDeviceCount()
{
    CHBTrace trace(&s_traceDevices);
    CSWLock lock(g_swdlSection);
    m_downloadDeviceCount = 0;
    int count = m_moduleList->count();
    for (int i = 0; i < count; i++) {
        CSWModule &module = m_moduleList->at(i);
        switch (module.m_state) {
        case 0:
        case 4:
            if (module.m_type != 240) {
                int versions = module.m_versions.count();
                for (int j = 0; j < versions; j++) {
                    CSWModuleVersion &version = module.m_versions.at(j);
                    if (!version.m_selected || !version.m_needed) {
                        trace.info(s_isCounted, s_class, module.name().c_str(), version.name().c_str());
                        m_downloadDeviceCount++;
                        break;
                    }
                }
            }
            break;
        }
    }
    if (downloadMode() == 2) {
        CSWDeviceList names(1, 1);
        CSWFileInfoList *files = copyManager()->m_files;
        int count = files->count();
        for (int i = 0; i < count; i++) {
            CSWFileInfo &file = files->at(i);
            if (!file.m_state && names.find(CSWString(file.m_name)) == -1) {
                m_downloadDeviceCount++;
                names.append(CSWString(file.m_name));
            }
        }
    }
}

void CASWDownloadCtrlDataContainer::updateMissing(bool missing, CSWModule &module, CSWIndexList &list, int id,
                                                  int checkIgnored)
{
    CHBTrace trace(&s_traceMissing);
    CSWLock lock(g_swdlSection);
    CSWString name = module.displayName();
    if (checkIgnored && isModuleKnown(module.name(), module.number())) {
        trace.info(s_lameClient, name.c_str());
        return;
    }
    unsigned char mode = downloadMode() - 2;
    bool updating = mode <= 1;
    int index = list.find(name.str());
    bool known = index != -1;
    CSWDeviceList removed(1, 1);
    CSWDeviceList added(1, 1);
    CSWString path(s_invalidApp);
    bool changed = false;
    if (known) {
        if (!missing) {
            if (!updating) {
                CSWString text(s_removedEntry);
                ((text += name) += CSWString(s_dash)) << id;
                trace.error(text.c_str());
                added.append(text);
                writeHistory(removed, added, path);
            }
            if (index < 0)
                hbAssertFailed(2525, s_file);
            list.removeAt(index);
            changed = true;
        }
    } else if (missing) {
        if (!updating) {
            CSWString text(s_invalidModule);
            ((text += name) += CSWString(s_dash)) << id;
            trace.error(text.c_str());
            added.append(text);
            writeHistory(removed, added, path);
        }
        list.append(name.str());
        changed = true;
    }
    if (changed)
        notifier()->notify(id, 0xffff, CSWString(s_added), 0);
}

bool CASWDownloadCtrlDataContainer::checkValidApp(CSWModule &module)
{
    bool invalid = false;
    bool anyValid = false;
    bool anyInvalid = false;
    CHBTrace trace(&s_traceValidApp);
    CSWLock lock(g_swdlSection);
    int count = module.m_versions.count();
    for (int i = 0; i < count; i++) {
        CSWModuleVersion &version = module.m_versions.at(i);
        if (version.m_valid)
            anyValid = true;
        if (!version.m_valid && !version.m_invalid)
            anyInvalid = true;
    }
    if ((!anyValid && count > 0) || anyInvalid) {
        trace.info(s_noValidApp, s_class, module.name().c_str(), module.number());
        CSWString text;
        ((text += CSWString(s_noValidAppOf)) += module.name()) << module.number();
        if (!m_incomplete.empty() && findText(m_incomplete, text, 0) == -1) {
            m_incomplete.append(CSWString(s_comma) + text);
            updateProgress();
            trace.info(s_details, s_class, m_incomplete.c_str());
        } else if (m_incomplete.empty()) {
            m_incomplete = text;
        }
        setChanged(true);
        invalid = true;
    }
    updateInvalidApp(invalid, module);
    return invalid;
}

bool CASWDownloadCtrlDataContainer::checkWaitingForDL(CSWModule &module)
{
    bool waiting = false;
    CHBTrace trace(&s_traceWaiting);
    CSWLock lock(g_swdlSection);
    if (module.m_type == 2) {
        trace.info(s_waitingForDL, s_class, module.name().c_str(), module.number());
        CSWString text;
        ((text += CSWString(s_waitingForDLBy)) += module.name()) << module.number();
        if (!m_incomplete.empty() && findText(m_incomplete, text, 0) == -1) {
            m_incomplete.append(CSWString(s_comma) + text);
            updateProgress();
            trace.info(s_details, s_class, m_incomplete.c_str());
        } else if (m_incomplete.empty()) {
            m_incomplete = text;
        }
        setChanged(true);
        waiting = true;
    }
    updateWaitingForDL(waiting, module);
    return waiting;
}

bool CASWDownloadCtrlDataContainer::checkModule(unsigned check, CSWModule &module)
{
    CHBTrace trace(&s_traceCheck);
    CSWLock lock(g_swdlSection);
    bool failed = false;
    if (!isUpdateBlocked()) {
        if (check <= 1)
            failed = checkWaitingForDL(module);
        bool checkApp = check == 0 || check == 2;
        if (checkApp)
            failed = failed || checkValidApp(module);
    }
    return failed;
}
