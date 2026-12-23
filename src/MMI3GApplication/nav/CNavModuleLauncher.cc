/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: atexit=0x0804bfac _ZN18CNavModuleLauncherC1Ev=0x08f4b760 _ZN18CNavModuleLauncherD1Ev=0x08f4adc8 _ZN17CNavModuleVersionD1Ev=0x08f4ad48 _ZN10CNavModuleD1Ev=0x08f4ad56 */
#include "CNavModuleLauncher.h"

extern const SNavVersionInfo versionInfos[] __asm__("d_0992a6e4");
extern const SNavModuleInfo moduleInfos[] __asm__("d_0992a3e4");
extern const char s_starting[] __asm__("s_0992a398");
extern const char s_format[] __asm__("s_0992a3d0");

CNavModuleLauncher::~CNavModuleLauncher()
{
}

void CNavModuleLauncher::start()
{
    unsigned int i;
    for (i = 0; i < 14; i++)
        addVersion(&versionInfos[i]);
    for (i = 0; i < 24; i++)
        addModule(&moduleInfos[i]);
    if (i > 0)
        m_modules[0].useMainThread();
    for (i = 1; i < m_moduleCount; i++) {
        CNavModule::Entry entry = m_modules[i].entry();
        if (entry)
            entry(0, 0);
        launcherLog(&launcherTrace, s_starting, m_modules[i].name());
        int thread = m_modules[i].startThread();
        if (entry)
            entry(1, thread);
    }
}

void CNavModuleVersions::trace() const
{
    for (unsigned int i = 0; i < m_count; i++) {
        launcherLog(&launcherTrace, s_format, m_versions[i].name(), m_versions[i].date(), m_versions[i].version());
    }
}
