/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceApplicationState __asm__("d_09ce43f4");
extern const CHBTraceInfo traceApplicationVersion __asm__("d_09ce4460");
extern const CHBTraceInfo traceBootloaderVersion __asm__("d_09ce446c");
extern const CHBTraceInfo traceModuleHardware __asm__("d_09ce449c");
extern const CHBTraceInfo traceModuleName __asm__("d_09ce44a8");
extern const CHBTraceInfo traceExclusive __asm__("d_09ce443c");
extern const char sText[] __asm__("s_095b798c");
extern const char sOpen[] __asm__("s_095b79f8");
extern const char sClose[] __asm__("s_095b79fc");
extern const char sText2[] __asm__("s_095b7e90");
extern const char sNoExclusiveBoloUpdate[] __asm__("s_095b8724");
extern const char sTrue[] __asm__("s_095b79cc");

int scanValue(const char *text, const char *format, int *value) __asm__("FUN_0804b4d8");

unsigned char CASWDownloadCtrlDataContainer::mediumDirectoryNumber() const
{
    CSwdlLock lock(&containerMutex);
    if (m_mediumDirectory.isEmpty())
        return 1;
    int number = 0;
    scanValue(m_mediumDirectory.substr(1).c_str(), sText, &number);
    return number;
}

void CASWDownloadCtrlDataContainer::updateSvmHistory(const CSwdlString &device)
{
    CSwdlLock lock(&containerMutex);
    if (m_svmHistory && !m_isShuttingDown) {
        if (m_svmHistory->isUpdating()) {
            m_svmHistory->setUpdated(device);
        } else {
            m_svmHistory->finish();
            m_timers->startSvmFinished();
        }
    }
}

int CASWDownloadCtrlDataContainer::availableState()
{
    CHBTrace trace(&traceApplicationState);
    CSwdlLock lock(&containerMutex);
    if ((unsigned char)m_currentModule >= (*m_deviceTable)[(unsigned char)m_currentDevice].modules().count())
        return 2;
    return (*m_deviceTable)[(unsigned char)m_currentDevice].m_modules[(unsigned char)m_currentModule].m_isApplicationCurrent;
}

unsigned CASWDownloadCtrlDataContainer::availableTargetVersion()
{
    CHBTrace trace(&traceApplicationVersion);
    CSwdlLock lock(&containerMutex);
    if ((unsigned char)m_currentModule >= (*m_deviceTable)[(unsigned char)m_currentDevice].modules().count())
        return 0xffffffff;
    return (*m_deviceTable)[(unsigned char)m_currentDevice].m_modules[(unsigned char)m_currentModule].m_targetApplication;
}

unsigned CASWDownloadCtrlDataContainer::installedTargetVersion()
{
    CHBTrace trace(&traceBootloaderVersion);
    CSwdlLock lock(&containerMutex);
    if ((unsigned char)m_currentModule >= (*m_deviceTable)[(unsigned char)m_currentDevice].modules().count())
        return 0xffffffff;
    return (*m_deviceTable)[(unsigned char)m_currentDevice].m_modules[(unsigned char)m_currentModule].m_targetBootloader;
}

unsigned char CASWDownloadCtrlDataContainer::moduleHardware(signed char module, int device)
{
    CHBTrace trace(&traceModuleHardware);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    return (*m_deviceTable)[device].m_modules[module].hardware();
}

CSwdlString CASWDownloadCtrlDataContainer::moduleName(signed char module, int device)
{
    CHBTrace trace(&traceModuleName);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    return (*m_deviceTable)[device].m_modules[module].name();
}

int CASWDownloadCtrlDataContainer::isNoExclusiveBoloUpdate(const CSwdlString &module)
{
    CHBTrace trace(&traceExclusive);
    CSwdlLock lock(&containerMutex);
    CSwdlString deviceSection;
    CSwdlString moduleSection;
    int isCurrentDevice = 0;
    if (module.isEmpty()) {
        deviceSection << CSwdlString(sOpen) << (*m_deviceTable)[(unsigned char)m_currentDevice].name() << CSwdlString(sClose);
        CSwdlString name = (*m_deviceTable)[(unsigned char)m_currentDevice].m_modules[(unsigned char)m_currentModule].name();
        moduleSection << CSwdlString(sOpen) << (*m_deviceTable)[(unsigned char)m_currentDevice].name() << CSwdlString(sText2)
                      << name << CSwdlString(sClose);
        isCurrentDevice = 1;
    } else {
        deviceSection << CSwdlString(sOpen) << module << CSwdlString(sClose);
    }
    CSwdlString deviceRange = metaInfo()->value(deviceSection, CSwdlString(sNoExclusiveBoloUpdate));
    CSwdlString moduleRange;
    if (isCurrentDevice)
        moduleRange = metaInfo()->value(moduleSection, CSwdlString(sNoExclusiveBoloUpdate));
    if (deviceRange.length() == 0 && moduleRange.length() == 0)
        return 0;
    CSwdlString enabled(sTrue);
    if (enabled.compare(deviceRange, 1) == 0 || enabled.compare(moduleRange, 1) == 0)
        return 1;
    if (deviceRange.length() == 0)
        return isVersionInRange(moduleRange);
    if (moduleRange.length() == 0)
        return isVersionInRange(deviceRange);
    return isVersionInRange(moduleRange) && isVersionInRange(deviceRange);
}
