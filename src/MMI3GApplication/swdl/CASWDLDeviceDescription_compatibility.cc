/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainer.h"

extern const CHBTraceInfo traceCompatibility __asm__("d_09ce372c");
extern const char sUpdateCompatibilityInfoInternalIsNotUpdated[] __asm__("s_095b30f0");
extern const char sText[] __asm__("s_095b3064");
extern const char sSeparator[] __asm__("s_095b3074");
extern const char sDefault[] __asm__("s_095b312c");
extern const char sApplication[] __asm__("s_095b302c");
extern const char sBootloader[] __asm__("s_095b3038");
extern const char sText2[] __asm__("s_095b3068");
extern const char sUpdateCompatibilityInfoInternalSectionIs[] __asm__("s_095b3138");
extern const char sDummy[] __asm__("s_095b3168");
extern const char sInstalledVersion[] __asm__("s_095b3170");
extern const char sValue[] __asm__("s_095b3184");
extern const char sInstalledComponent[] __asm__("s_095b31b8");
extern const char sRequiredVersion[] __asm__("s_095b31cc");
extern const char sRequiredComponent[] __asm__("s_095b31dc");

void CSwdlDevice::updateCompatibilityInfoInternal(const CSwdlString &device, const CSwdlModule &module, int isApplication)
{
    CHBTrace trace(&traceCompatibility);
    int isCurrent = isApplication ? module.m_isApplicationCurrent : module.m_isBootloaderCurrent;
    if (isCurrent) {
        trace.info(sUpdateCompatibilityInfoInternalIsNotUpdated, device.c_str(), module.name().c_str(), isApplication, isCurrent);
        return;
    }
    CASWDLDependencyContainer *dependencies = CASWDownloadCtrlDataContainer::instance()->dependencies();
    CSwdlString section(sText);
    section << device << sSeparator << module.name() << sSeparator << module.hardware() << sDefault
            << (isApplication ? sApplication : sBootloader) << sText2;
    trace.info(sUpdateCompatibilityInfoInternalSectionIs, section.c_str());
    const CSwdlMetaInfo *info = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    int i = 0;
    CSwdlString key;
    CSwdlString installedVersion(sDummy);
    CSwdlString installedComponent(sDummy);
    CSwdlString requiringModule(sDummy);
    CSwdlString requiredComponent(sDummy);
    CSwdlString requiredVersion(sDummy);
    do {
        if (!installedVersion.isEmpty() && !installedComponent.isEmpty()) {
            key = indexedKey(sInstalledVersion, i);
            installedVersion = info->value(section, key);
            trace.info(sValue, device.c_str(), module.name().c_str(), isApplication, key.c_str(), installedVersion.c_str());
            key = indexedKey(sInstalledComponent, i);
            installedComponent = info->value(section, key);
            trace.info(sValue, device.c_str(), module.name().c_str(), isApplication, key.c_str(), installedComponent.c_str());
            if (!installedVersion.isEmpty() && !installedComponent.isEmpty())
                dependencies->addInstalled(installedComponent.toHBString(), installedVersion.toHBString());
        }
        if (!requiringModule.isEmpty() && !requiredComponent.isEmpty() && !requiredVersion.isEmpty()) {
            key = indexedKey(sRequiredVersion, i);
            requiredVersion = info->value(section, key);
            key = indexedKey(sRequiredComponent, i);
            requiredComponent = info->value(section, key);
            requiringModule = device + sSeparator + module.name();
            if (!requiringModule.isEmpty() && !requiredComponent.isEmpty() && !requiredVersion.isEmpty())
                dependencies->addInstalledRequirement(requiringModule.toHBString(), requiredComponent.toHBString(),
                                                      requiredVersion.toHBString());
        }
        i++;
    } while ((!installedComponent.isEmpty() && !installedVersion.isEmpty())
             || (!requiringModule.isEmpty() && !requiredComponent.isEmpty() && !requiredVersion.isEmpty()));
}
