/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceResetResting __asm__("d_09ce47b4");
extern const CHBTraceInfo traceDump __asm__("d_09ce47d8");
extern const CHBTraceInfo traceErrorDevices __asm__("d_09ce479c");
extern const CHBTraceInfo traceDisconnected __asm__("d_09ce3f8c");
extern const CHBTraceInfo traceResetId __asm__("d_09ce4718");
extern const CHBTraceInfo traceUpdateTable __asm__("d_09ce4634");
extern const CHBTraceInfo traceAdjust __asm__("d_09ce4628");
extern const CHBTraceInfo traceCompatibility __asm__("d_09ce45bc");
extern const CHBTraceInfo traceModuleCount __asm__("d_09ce44b4");
extern const CHBTraceInfo traceBootloader __asm__("d_09ce4454");
extern const CHBTraceInfo traceApplication __asm__("d_09ce4448");
extern const CHBTraceInfo traceModuleResult __asm__("d_09ce4364");
extern const CHBTraceInfo traceSummary __asm__("d_09ce3e00");
extern const CHBTraceInfo traceModuleIndex __asm__("d_09ce4328");
extern const char sResetDevicesWithRestingError[] __asm__("s_095b89e8");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sResetDevicesWithRestingError2[] __asm__("s_095b8a0c");
extern const char sDumpDevice[] __asm__("s_095b87e0");
extern const char s0xErrState[] __asm__("s_095b87f4");
extern const char sTargetLangSelected[] __asm__("s_095b8814");
extern const char sFinished[] __asm__("s_095b8830");
extern const char sNaviDLActive[] __asm__("s_095b8844");
extern const char sDisconnects[] __asm__("s_095b885c");
extern const char sFlashTimeOut[] __asm__("s_095b8870");
extern const char sText[] __asm__("s_095b87dc");
extern const char sUpdateDeviceTable[] __asm__("s_095b87b0");
extern const char sDevices[] __asm__("s_095b87c8");
extern const char sAdjustUpdateInfo[] __asm__("s_095b8798");
extern const char sUpdateCompatibilityInfoForDevices[] __asm__("s_095b873c");
extern const char sUpdateCompatibilityInfoModule[] __asm__("s_095b8768");

void CASWDownloadCtrlDataContainer::resetDevicesWithRestingError()
{
    CHBTrace trace(&traceResetResting);
    CSwdlLock lock(&containerMutex);
    trace.info(sResetDevicesWithRestingError, sPrefix);
    dumpDeviceTable();
    int count = m_deviceTable->count();
    for (int i = 0; i < count; i++) {
        CSwdlDevice &device = (*m_deviceTable)[i];
        if (device.m_deviceType == 240 && device.m_updateState == 80) {
            device.m_deviceType = 241;
            device.m_updateState = 0;
        }
    }
    dumpDeviceTable();
    trace.info(sResetDevicesWithRestingError2, sPrefix);
}

void CASWDownloadCtrlDataContainer::dumpDeviceTable()
{
    CHBTrace trace(&traceDump);
    CSwdlLock lock(&containerMutex);
    int count = m_deviceTable->count();
    for (int i = 0; i < count; i++) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        trace.info(sDumpDevice, sPrefix, i);
        trace.info(s0xErrState, device.name().c_str(), device.hardware(), device.busId(), device.updateStatus(), device.deviceType());
        trace.info(sTargetLangSelected, device.m_b0);
        trace.info(sFinished, device.m_isExcluded);
        trace.info(sNaviDLActive, device.m_isLanguageOutdated);
        trace.info(sDisconnects, device.m_c0);
        trace.info(sFlashTimeOut, device.m_c4);
    }
}

CSwdlString CASWDownloadCtrlDataContainer::errorDevices() const
{
    CHBTrace trace(&traceErrorDevices);
    CSwdlLock lock(&containerMutex);
    CSwdlString names;
    int count = m_deviceTable->count();
    for (int i = 0; i < count; i++) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        if (m_deviceTable->isIncomplete(i, 0, 0) && device.m_deviceType != 1 && device.m_deviceType != 2) {
            if (names.length() == 0)
                names.append(device.name());
            else
                names.append(CSwdlString(sText) + device.name());
        }
    }
    return names;
}

void CASWDownloadCtrlDataContainer::setOneDisconnectedDeviceToError()
{
    int found = -1;
    unsigned short disconnects = 0;
    CHBTrace trace(&traceDisconnected);
    CSwdlLock lock(&containerMutex);
    int count = m_deviceTable->count();
    for (int i = count - 1; i >= 0; i--) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        if (m_deviceTable->isIncomplete(i, 0, 0) && device.m_deviceType == 241 && device.m_c0 >= disconnects) {
            disconnects = device.m_c0;
            found = i;
        }
    }
    if (found != -1) {
        CSwdlDevice &device = (*m_deviceTable)[found];
        device.m_deviceType = 240;
        device.m_updateState = 40;
    }
}

void CASWDownloadCtrlDataContainer::resetDeviceId()
{
    CHBTrace trace(&traceResetId);
    CSwdlLock lock(&containerMutex);
    int count = m_deviceTable->count();
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            CSwdlDevice &device = (*m_deviceTable)[i];
            if (deviceIds()->mmiAddress() != (device.m_busId & 0xffff))
                device.m_busId = deviceIds()->mmiId();
        }
    }
}

void CASWDownloadCtrlDataContainer::updateDeviceTable(int isLanguageSelected)
{
    CHBTrace trace(&traceUpdateTable);
    CSwdlLock lock(&containerMutex);
    trace.info(sUpdateDeviceTable, sPrefix);
    trace.info(sDevices, sPrefix, m_deviceTable->count());
    CSwdlDeviceVector &devices = deviceTable();
    unsigned char count = devices.count();
    for (unsigned char i = 0; i < count; i++) {
        CSwdlDevice &device = devices[i];
        if (isLanguageSelected) {
            device.m_targetLanguage = device.m_language;
            device.m_b0 = 1;
        }
        device.readVersions();
    }
}

void CASWDownloadCtrlDataContainer::adjustUpdateInfo()
{
    CHBTrace trace(&traceAdjust);
    CSwdlLock lock(&containerMutex);
    trace.info(sAdjustUpdateInfo, sPrefix);
    int count = m_deviceTable->count();
    for (int i = 0; i < count; i++)
        (*m_deviceTable)[i].selectModules();
}

void CASWDownloadCtrlDataContainer::updateCompatibilityInfo()
{
    CHBTrace trace(&traceCompatibility);
    CSwdlLock lock(&containerMutex);
    int count = m_deviceTable->count();
    trace.info(sUpdateCompatibilityInfoForDevices, sPrefix, count);
    for (int i = 0; i < count; i++) {
        CSwdlDevice &device = (*m_deviceTable)[i];
        int modules = device.m_type;
        for (int j = 0; j < modules; j++) {
            const CSwdlModule &module = device.modules()[j];
            trace.info(sUpdateCompatibilityInfoModule, sPrefix, device.name().c_str(), module.name().c_str());
            device.updateCompatibilityInfo(device.name(), module);
        }
    }
    fileCopyManager()->exportDependencies();
    dependencies()->update();
}

unsigned char CASWDownloadCtrlDataContainer::moduleCount(signed char device)
{
    CHBTrace trace(&traceModuleCount);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    return (*m_deviceTable)[device].m_modules.count();
}

unsigned CASWDownloadCtrlDataContainer::bootloaderVersion(signed char device, signed char module)
{
    CHBTrace trace(&traceBootloader);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    if (module == -1)
        module = m_currentModule;
    if (device >= m_deviceTable->count() || module >= (*m_deviceTable)[device].m_modules.count())
        return 0xffffffff;
    return (*m_deviceTable)[device].m_modules[module].m_bootloader;
}

unsigned CASWDownloadCtrlDataContainer::applicationVersion(signed char device, signed char module)
{
    CHBTrace trace(&traceApplication);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    if (module == -1)
        module = m_currentModule;
    if (device >= m_deviceTable->count() || module >= (*m_deviceTable)[device].m_modules.count())
        return 0xffffffff;
    return (*m_deviceTable)[device].m_modules[module].m_application;
}

int CASWDownloadCtrlDataContainer::moduleResult(int module, int device) const
{
    CHBTrace trace(&traceModuleResult);
    CSwdlLock lock(&containerMutex);
    if (device == -1)
        device = m_currentDevice;
    int result = 255;
    if (device >= 0 && device < m_deviceTable->count() && module >= 0 && module < (*m_deviceTable)[device].m_type)
        result = (*m_deviceTable)[device].m_modules[module].m_state;
    return result;
}

void CASWDownloadCtrlDataContainer::shortSummary(char &complete, char &failed, char &incomplete) const
{
    CHBTrace trace(&traceSummary);
    CSwdlLock lock(&containerMutex);
    complete = 0;
    failed = 0;
    incomplete = 0;
    int count = m_deviceTable->count();
    for (int i = 0; i < count; i++) {
        int state = (*m_deviceTable)[i].m_state;
        if (state == 0)
            complete++;
        else if (state == 1)
            incomplete++;
        else if (state == 4)
            failed++;
    }
}

int CASWDownloadCtrlDataContainer::moduleIndex(const CSwdlDevice &device, const CSwdlString &name) const
{
    CHBTrace trace(&traceModuleIndex);
    CSwdlLock lock(&containerMutex);
    int index = -1;
    int count = device.modules().count();
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            if (device.modules()[i].name() == name) {
                index = i;
                break;
            }
        }
    }
    return index;
}
