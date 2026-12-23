/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlRequestGuardC1ERK9CHBString=0x0862383c _ZN17CSwdlRequestGuardD1Ev=0x08623850 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiRequestSetRelease __asm__("d_09ce32dc");
extern const char sRequestSetRelease[] __asm__("s_095a951c");

static inline void setReleasePath(CASWDLMetaInfoReader &reader, const CSwdlString &path)
{
    reader.setPath(path);
}

void CSWDLDevCtrl::requestSetRelease(const CHBString &release)
{
    CHBTrace trace(&tiRequestSetRelease);
    CSwdlRequestGuard guard(sRequestSetRelease);
    CSPHSWDownloadStubDebug::requestSetRelease(release);
    m_useServer = 0;
    int i;
    for (i = 0; i < m_releaseNames.count(); i++) {
        if (m_releaseNames[i] == release)
            break;
    }
    {
        const CHBString &name = m_releasePaths[i];
        CSwdlString path(name);
        m_reader.setPath(path);
    }
    readMetaInfo();
}
