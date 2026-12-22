/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDownloadCtrlDataContainer.h"

const char *languageName(int language) __asm__("FUN_086df084");
extern const char sText[] __asm__("s_095b2f64");
extern const char sSeparator[] __asm__("s_095b2f68");
extern const char sIGNORE0Default0[] __asm__("s_095b2f6c");
extern const char sTodo[] __asm__("s_095b2f88");
extern const char sNo[] __asm__("s_095b2f90");
extern const char sBootloader[] __asm__("s_095b2f94");
extern const char sColumn[] __asm__("s_095b2fa4");
extern const char sText2[] __asm__("s_095b2fa8");
extern const char sText3[] __asm__("s_095b2fac");
extern const char sText4[] __asm__("s_095b2fb0");
extern const char sApplication[] __asm__("s_095b2fb4");

void CSwdlDeviceVector::writeVersions(CSwdlStringVector &lines) const
{
    CSwdlLock lock(m_mutex);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlStringVector failed = container->failedDevices();
    int hasFailed = failed.count() > 0;
    for (int i = 0; i < count(); i++) {
        const CSwdlDevice &device = at(i);
        if (!hasFailed && container->isSkipped(device.name(), device.index())) {
            CSwdlString line;
            line << sText << device.name() << sSeparator << device.index() << sIGNORE0Default0;
            lines.append(line);
            continue;
        }
        const CSwdlModuleVector &modules = device.modules();
        for (int j = 0; j < modules.count(); j++) {
            const CSwdlModule &module = modules[j];
            CSwdlString mode(module.m_isBootloaderCurrent == 0 ? sTodo : sNo);
            unsigned version;
            if (!module.m_isBootloaderCurrent)
                version = module.m_targetBootloader;
            else
                version = module.m_bootloader;
            CSwdlString line;
            line << sText << device.name() << sSeparator << device.index() << sSeparator << module.name() << sSeparator
                 << module.hardware() << sSeparator << languageName(device.language()) << sSeparator << sBootloader << mode
                 << sColumn << module.m_bootloader << sColumn << languageText(device) << sColumn << version << sText2;
            line = line.replaced(sText3, sColumn);
            appendVersion(lines, line, device);
            mode = module.m_isApplicationCurrent == 0 ? sTodo : sNo;
            unsigned applicationVersion;
            if (!module.m_isApplicationCurrent)
                applicationVersion = module.m_targetApplication;
            else
                applicationVersion = module.m_application;
            line = sText4;
            line << sText << device.name() << sSeparator << device.index() << sSeparator << module.name() << sSeparator
                 << module.hardware() << sSeparator << languageName(device.language()) << sSeparator << sApplication << mode
                 << sColumn << module.m_application << sColumn << languageText(device) << sColumn << applicationVersion << sText2;
            line = line.replaced(sText3, sColumn);
            appendVersion(lines, line, device);
        }
    }
}
