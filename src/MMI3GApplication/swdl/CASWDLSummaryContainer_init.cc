/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CASWDLUpdateResultC1Ev=0x08656320 _ZN18CASWDLUpdateResultD1Ev=0x08656048 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceInit __asm__("d_09ce3720");
int scanText(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");
extern const char sText[] __asm__("s_095b2d80");
extern const char sIGNORE[] __asm__("s_095b2da4");
extern const char sSourceFile[] __asm__("s_095b2c24");
extern const char sDefault[] __asm__("s_095b2c40");
extern const char sText2[] __asm__("s_095b2dac");
extern const char sApplication[] __asm__("s_095b2de0");
extern const char sBootloader[] __asm__("s_095b2dec");
extern const char sNo[] __asm__("s_095b2df8");
extern const char sInitSummaryHXUpdate[] __asm__("s_095b2dfc");
extern const char sSWDLSummaryContainer[] __asm__("s_095b2cf8");
extern const char sApp[] __asm__("s_095b2cb4");
extern const char sBolo[] __asm__("s_095b2cb8");

void CASWDLSummaryContainer::addSkipped(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module,
                                        const int deviceIndex, const unsigned char hardware, const int isApplication)
{
    CSwdlLock lock(m_mutex);
    if (device.isEmpty() || module.isEmpty())
        return;
    CASWDLUpdateResult entry;
    entry.m_device = device;
    entry.m_module = module;
    entry.m_deviceIndex = deviceIndex;
    entry.m_hardware = hardware;
    entry.m_isApplication = isApplication;
    entry.m_isSkipped = 1;
    m_results.append(entry);
    state->notify(23, device);
}

void CASWDLSummaryContainer::clear()
{
    CSwdlLock lock(m_mutex);
    m_results.clear();
    m_results.squeeze();
}

void CASWDLSummaryContainer::initSummary(const CHBList<CHBString> &entries)
{
    CHBTrace trace(&traceInit);
    CSwdlLock lock(m_mutex);
    clear();
    for (int i = 0; i < entries.count(); i++) {
        const CHBString &text = entries[i];
        if (text.at(0) == '[') {
            char device[32];
            char module[32];
            char variant[32];
            char type[32];
            char language[32];
            char target[32];
            unsigned deviceIndex;
            unsigned hardware = 0;
            unsigned installed = 0;
            unsigned available = 0;
            language[0] = 0;
            target[0] = 0;
            if (scanText(text.c_str(), sText, device, &deviceIndex, target, &installed, language, &available) == 6) {
                if (compareText(target, sIGNORE) != 0)
                    hbAssertFailed(543, sSourceFile);
                if (installed != 0)
                    hbAssertFailed(544, sSourceFile);
                if (available != 0)
                    hbAssertFailed(545, sSourceFile);
                if (compareText(language, sDefault) != 0)
                    hbAssertFailed(546, sSourceFile);
            } else {
                scanText(text.c_str(), sText2, device, &deviceIndex, module, &hardware, variant, type, target, &installed, language, &available);
                if (compareText(type, sApplication) == 0 || compareText(type, sBootloader) == 0) {
                    CASWDLUpdateResult entry;
                    entry.m_device = CSwdlString(device);
                    entry.m_module = CSwdlString(module);
                    entry.m_deviceIndex = deviceIndex;
                    entry.m_hardware = hardware;
                    entry.m_isApplication = compareText(type, sApplication) == 0;
                    entry.m_installed = installed;
                    entry.m_target = compareText(target, sNo) == 0 ? 0 : available;
                    entry.m_available = 0;
                    entry.m_updated = compareText(target, sNo) != 0;
                    if (compareText(language, sDefault) != 0)
                        hbAssertFailed(570, sSourceFile);
                    if (compareText(variant, sDefault) != 0)
                        hbAssertFailed(571, sSourceFile);
                    entry.m_expectedLanguage = 0;
                    entry.m_language = 0;
                    entry.m_isCancelled = 0;
                    entry.m_isSkipped = 0;
                    if (trace.isEnabled(64))
                        trace.debug(sInitSummaryHXUpdate, sSWDLSummaryContainer, entry.m_device.c_str(), entry.m_module.c_str(), entry.m_deviceIndex, entry.m_hardware,
                                    entry.m_isApplication ? sApp : sBolo, entry.m_installed, entry.m_updated, entry.m_target);
                    m_results.append(entry);
                }
            }
        }
    }
}

void CASWDLSummaryContainer::skipModule(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module, const int deviceIndex,
                                        const unsigned char hardware)
{
    CSwdlLock lock(m_mutex);
    if (device.isEmpty() || module.isEmpty())
        return;
    CSwdlString deviceName(device);
    deviceName = deviceName.toLower();
    CSwdlString moduleName(module);
    moduleName = moduleName.toLower();
    int hasApplication = 0;
    int hasBootloader = 0;
    for (int i = m_results.count() - 1; i >= 0; i--) {
        const CASWDLUpdateResult &result = m_results[i];
        int found;
        if ((found = (result.m_device.toLower() == deviceName && result.m_module.toLower() == moduleName && result.m_deviceIndex == deviceIndex))) {
            if (result.m_isApplication)
                hasApplication = 1;
            else
                hasBootloader = 1;
            m_results.remove(i);
        }
    }
    if (hasApplication)
        addSkipped(state, device, module, deviceIndex, hardware, 1);
    if (hasBootloader)
        addSkipped(state, device, module, deviceIndex, hardware, 0);
}
