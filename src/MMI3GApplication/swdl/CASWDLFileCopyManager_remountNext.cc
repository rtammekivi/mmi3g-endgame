/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 */
#include "CASWDLFileCopyManager.h"

CSwdlString parentDirectory(const CSwdlString &path) __asm__("FUN_0863ba08");

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sRemount[] __asm__("s_095b108c");
extern const char sAlreadyRemounted[] __asm__("s_095b10ac");
extern const char sRemountDone[] __asm__("s_095b10cc");

int CASWDLFileCopyManager::remountNext()
{
    CHBTrace trace(&traceFileCopyManager);
    while (m_remountIndex < m_copyInfos.count()) {
        CHBString directory(parentDirectory(CSwdlString(m_copyInfos[m_remountIndex].targetPath())).toHBString());
        if (indexOf(m_remounted, directory) == -1) {
            if (trace.isEnabled(64))
                trace.debug(sRemount, m_remountMode, m_copyInfos[m_remountIndex].targetPath().c_str(), m_remountIndex, 0);
            CSPHddMgrIntClientBase *client = this;
            bool mode;
            if (m_remountMode == 0)
                mode = true;
            else
                mode = false;
            isRemountStarted(client, mode, m_copyInfos[m_remountIndex].targetPath(), 0);
            m_remountIndex++;
            m_remounted.append(directory);
            return 1;
        }
        if (trace.isEnabled(64))
            trace.debug(sAlreadyRemounted, m_copyInfos[m_remountIndex].targetPath().c_str(), directory.c_str());
        m_remountIndex++;
    }
    if (trace.isEnabled(64))
        trace.debug(sRemountDone, m_remountIndex, m_copyInfos.count());
    return 0;
}
