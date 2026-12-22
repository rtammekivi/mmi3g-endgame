/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CASWDLUpdateResultC1ERKS_=0x086560b0 _ZN18CASWDLUpdateResultC1Ev=0x08656320 _ZN18CASWDLUpdateResultD1Ev=0x08656048 _ZN19CSwdlUnsignedVectorC1Eii=0x08656300 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceVersion __asm__("d_09ce36fc");
extern const CHBTraceInfo traceError __asm__("d_09ce3708");
extern const char sDefault[] __asm__("s_095b2c40");
extern const char sSummaryContIsVersionForOneDeviceNOK[] __asm__("s_095b2c48");
extern const char sSummaryContIsVersionForOneDeviceNOKReturnsFalse[] __asm__("s_095b2c78");
extern const char sSetModuleToErrorHWUpdate[] __asm__("s_095b2cc0");
extern const char sPrefix[] __asm__("s_095b2cf8");
extern const char sApp[] __asm__("s_095b2cb4");
extern const char sBolo[] __asm__("s_095b2cb8");

void CASWDLSummaryContainer::checkDevices(CASWDLDownloadState *, const CSwdlDeviceVector &devices)
{
    CSwdlLock lock(m_mutex);
    CSwdlString text;
    int count = devices.count();
    for (int i = 0; i < count; i++) {
        if (devices.isIncomplete(i, 0, 0))
            CSwdlString name;
    }
}

CASWDLUpdateResult::CASWDLUpdateResult() : m_errors(1, 1), m_details(1, 1)
{
    m_isApplication = 1;
    m_deviceIndex = 0;
    m_hardware = 0;
    m_installed = 0;
    m_target = 0;
    m_available = 0;
    m_updated = 0;
    m_expectedLanguage = -1;
    m_expectedLanguageName = CSwdlString(sDefault);
    m_language = -1;
    m_languageName = CSwdlString(sDefault);
    m_isCancelled = 0;
    m_isSkipped = 0;
}

int CASWDLSummaryContainer::isVersionForOneDeviceNOK()
{
    CHBTrace trace(&traceVersion);
    CSwdlLock lock(m_mutex);
    unsigned count = m_results.count();
    CSwdlString text;
    CSwdlString device;
    for (unsigned i = 0; i < count; i++) {
        const CASWDLUpdateResult &result = m_results[i];
        device = result.m_device;
        if (!device.isEmpty() && !(result.m_errors.count() > 0)) {
            unsigned installed;
            unsigned target;
            unsigned available;
            int state = result.state(installed, target, available, 0);
            if (trace.isEnabled(64))
                trace.debug(sSummaryContIsVersionForOneDeviceNOK, device.c_str(), result.m_deviceIndex, state);
            if (state == 2)
                return 1;
        }
    }
    trace.info(sSummaryContIsVersionForOneDeviceNOKReturnsFalse, count);
    return 0;
}

CASWDLUpdateResult *CASWDLSummaryContainer::find(const CSwdlString &device, const CSwdlString &module, const int deviceIndex,
                                                 const int isApplication)
{
    CSwdlLock lock(m_mutex);
    if (device.isEmpty() || module.isEmpty())
        return 0;
    CSwdlString deviceName(device);
    deviceName = deviceName.toLower();
    CSwdlString moduleName(module);
    moduleName = moduleName.toLower();
    int count = m_results.count();
    for (int i = 0; i < count; i++) {
        CASWDLUpdateResult result = m_results[i];
        int found;
        if ((found = (result.m_device.toLower() == deviceName && result.m_module.toLower() == moduleName
                      && result.m_isApplication == isApplication && result.m_deviceIndex == deviceIndex)))
            return &m_results[i];
    }
    return 0;
}

void CASWDLSummaryContainer::setModuleToError(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module,
                                              const int deviceIndex, const unsigned char hardware, const int isApplication, int error, int detail)
{
    CHBTrace trace(&traceError);
    CSwdlLock lock(m_mutex);
    CASWDLUpdateResult *result = find(device, module, deviceIndex, isApplication);
    if (result) {
        result->m_errors.append(error);
        result->m_details.append(detail);
    } else {
        CASWDLUpdateResult entry;
        entry.m_device = device;
        entry.m_module = module;
        entry.m_deviceIndex = deviceIndex;
        entry.m_hardware = hardware;
        entry.m_isApplication = isApplication;
        entry.m_errors.append(error);
        entry.m_details.append(detail);
        if (trace.isEnabled(64))
            trace.debug(sSetModuleToErrorHWUpdate, sPrefix, entry.m_device.c_str(), entry.m_module.c_str(), entry.m_deviceIndex, entry.m_hardware,
                        entry.m_isApplication ? sApp : sBolo, entry.m_installed, entry.m_updated);
        m_results.append(entry);
    }
    state->notify(23, device);
}
