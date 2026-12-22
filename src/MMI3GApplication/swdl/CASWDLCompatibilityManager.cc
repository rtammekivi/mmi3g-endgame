/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN9CHBStringC1EPKc=0x08078040 _ZN10CSWVersionC1Ejjj=0x08640ef0 _ZN15CSWNamedVersionC1ERK9CHBStringRK10CSWVersion=0x0860cf5c _ZN15CSWNamedVersionD1Ev=0x0860a544 _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 __movstrSI12_i4=0x0804d180 */
#include "CASWDLCompatibilityManager.h"
#include "CHBTrace.h"
#include "CSWDeviceList.h"

int downloadResult(int state) __asm__("FUN_086c4ea0");
CSWString &appendNumber(const CSWString &text, unsigned number) __asm__("FUN_086e3a00");

extern const CHBTraceInfo s_trace __asm__("d_09ce482c");
extern const char s_majorDiffers[] __asm__("s_095bdc5c");
extern const char s_minorSmaller[] __asm__("s_095bdc70");
extern const char s_dot[] __asm__("s_095bdc84");
extern const char s_anyVersion[] __asm__("s_095bdcb4");
extern const char s_backslash[] __asm__("s_095bdcbc");
extern const char s_notFound[] __asm__("s_095bdcc0");
extern const char s_eraseOld[] __asm__("s_095bdcdc");
extern const char s_addReleased[] __asm__("s_095bdd08");
extern const char s_illegalReleased[] __asm__("s_095bdd2c");
extern const char s_insertReleased[] __asm__("s_095bdd6c");
extern const char s_insertInstalled[] __asm__("s_095bddac");
extern const char s_ignoredInstalled[] __asm__("s_095bddec");
extern const char s_illegalRequiredReleased[] __asm__("s_095bde44");
extern const char s_illegalRequired[] __asm__("s_095bde70");

bool CASWDLCompatibilityManager::isCompatible(const CSWVersion &installed, CSWVersion required)
{
    CHBTrace trace(&s_trace);
    if (installed.m_major != required.m_major) {
        trace.info(s_majorDiffers, installed.m_major, required.m_major);
        return false;
    }
    if (installed.m_minor < required.m_minor) {
        trace.info(s_minorSmaller, installed.m_minor, required.m_minor);
        return false;
    }
    return true;
}

CHBString CASWDLCompatibilityManager::versionText(const CSWVersion &version)
{
    CSWString text;
    appendNumber(appendNumber(appendNumber(text, version.m_major) += CSWString(s_dot), version.m_minor)
                     += CSWString(s_dot),
                 version.m_patch);
    return text.str();
}

int CASWDLCompatibilityManager::checkIgnored(const CSWComponent &component, int result)
{
    bool selectable = result == 5 || result == 1;
    if (selectable) {
        CHBString any = component.m_module + CHBString(s_anyVersion);
        CHBString name = component.m_module + CHBString(s_backslash) + component.m_version;
        for (int i = 0; i < m_ignored.count(); i++) {
            if (m_ignored.at(i) == name || m_ignored.at(i) == any)
                return 6;
        }
    }
    return result;
}

int CASWDLCompatibilityManager::checkIgnored(const CSWModule &module, const CSWModuleVersion &version,
                                             int application, int result)
{
    bool selectable = result == 5 || result == 1;
    if (selectable) {
        CHBString name = (module.name() + CSWString(s_backslash) + version.name()).str();
        for (int i = 0; i < m_ignored.count(); i++) {
            if (m_ignored.at(i) == name)
                return 6;
        }
    }
    return result;
}

int CASWDLCompatibilityManager::checkIgnored(CSWModule &module, const CSWModuleVersion &version, int result)
{
    bool selectable = result == 5 || result == 1;
    if (selectable) {
        for (int i = 0; i < module.m_versionCount; i++) {
            const CSWModuleVersion &entry = module.m_versions.at(i);
            int entryResult = downloadResult(entry.m_needed);
            entryResult = checkIgnored(module, entry, 0, entryResult);
            if (entryResult != 6) {
                entryResult = downloadResult(entry.m_selected);
                entryResult = checkIgnored(module, entry, 1, entryResult);
            }
            if (entryResult == 6)
                return 6;
        }
    }
    return result;
}

int CASWDLCompatibilityManager::checkIgnored(CSWModule &module, int result)
{
    bool selectable = result == 5 || result == 1;
    if (selectable) {
        for (int i = 0; i < module.m_versionCount; i++) {
            const CSWModuleVersion &version = module.m_versions.at(i);
            if (checkIgnored(module, version, downloadResult(version.m_result)) == 6)
                return 6;
        }
    }
    return result;
}

CHBString CASWDLCompatibilityManager::componentName(const CHBString &name)
{
    CHBTrace trace(&s_trace);
    int complete = name.find(CHBString(s_backslash)) != name.end();
    if (complete)
        return name;
    int index = m_aliases.find(name);
    if (index == -1) {
        trace.error(s_notFound, name.c_str());
        return name + CHBString(s_anyVersion);
    }
    return m_aliases.at(index);
}

void CASWDLCompatibilityManager::addReleaseInstalledVersions(const CHBString &name, const CHBString &version)
{
    CHBTrace trace(&s_trace);
    int index = m_installed.find(name);
    if (index != -1) {
        m_released.removeAt(index);
        trace.info(s_eraseOld);
    }
    CSWVersion value(0, 0, 0);
    if (parseVersion(version, value)) {
        m_released.insert(name, value);
        if (trace.isEnabled(64))
            trace.debug(s_addReleased, name.c_str(), version.c_str());
    } else {
        trace.error(s_illegalReleased, version.c_str(), name.c_str());
    }
}

void CASWDLCompatibilityManager::collectInstalledAfterUpdate(CSWVersionMap &versions)
{
    CHBTrace trace(&s_trace);
    versions.clear();
    CSWStringList names;
    int i;
    for (i = 0; i < m_released.count(); i++) {
        CSWVersion version = m_released.at(i).m_version;
        trace.info(s_insertReleased, m_released.at(i).m_name.c_str(), version.m_major, version.m_minor, version.m_patch);
        versions.insert(m_released.at(i).m_name, version);
        names.append(m_released.at(i).m_name);
    }
    for (i = 0; i < m_installed.count(); i++) {
        if (names.find(m_installed.at(i).m_name) == -1) {
            CSWVersion version = m_installed.at(i).m_version;
            trace.info(s_insertInstalled, m_installed.at(i).m_name.c_str(), version.m_major, version.m_minor,
                       version.m_patch);
            versions.insert(m_installed.at(i).m_name, version);
        } else {
            trace.info(s_ignoredInstalled, m_installed.at(i).m_name.c_str());
        }
    }
}

void CASWDLCompatibilityManager::collectRequired(CSWReleaseMap &versions)
{
    versions.clear();
    CSWStringList names;
    int i;
    for (i = 0; i < m_releaseRequired.count(); i++) {
        versions.insert(m_releaseRequired.at(i).m_name, m_releaseRequired.at(i).m_version);
        names.append(m_releaseRequired.at(i).m_name);
    }
    for (i = 0; i < m_installedRequired.count(); i++) {
        if (names.find(m_installedRequired.at(i).m_name) == -1)
            versions.insert(m_installedRequired.at(i).m_name, m_installedRequired.at(i).m_version);
    }
}

void CASWDLCompatibilityManager::addReleaseRequired(const CHBString &name, const CHBString &component,
                                                    const CHBString &version)
{
    CHBTrace trace(&s_trace);
    for (int i = 0; i < m_installedRequired.count(); i++) {
        if (name == m_installedRequired.nameAt(i) && component == m_installedRequired.versionNameAt(i)) {
            m_releaseRequired.removeAt(i);
            break;
        }
    }
    CSWVersion value(0, 0, 0);
    if (parseVersion(version, value))
        m_releaseRequired.insert(name, CSWNamedVersion(component, value));
    else
        trace.error(s_illegalRequiredReleased, version.c_str(), name.c_str(), component.c_str());
}

void CASWDLCompatibilityManager::addInstalledRequired(const CHBString &name, const CHBString &component,
                                                      const CHBString &version)
{
    CHBTrace trace(&s_trace);
    for (int i = 0; i < m_installedRequired.count(); i++) {
        if (name == m_installedRequired.nameAt(i) && component == m_installedRequired.versionNameAt(i)) {
            m_installedRequired.removeAt(i);
            break;
        }
    }
    CSWVersion value(0, 0, 0);
    if (parseVersion(version, value))
        m_installedRequired.insert(name, CSWNamedVersion(component, value));
    else
        trace.error(s_illegalRequired, version.c_str(), name.c_str(), component.c_str());
}
