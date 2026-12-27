/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const char s_pathUnchanged[] __asm__("s_09570f90");
extern const char s_oldDbMoved[] __asm__("s_09570fec");
extern const char s_noAciosDbIni[] __asm__("s_09571044");
extern const char s_installNewDb[] __asm__("s_0957108c");
extern const char s_navMediaSize[] __asm__("s_095710ec");
extern const char s_noPath[] __asm__("d_09571130");

void CPNavUpdateCtrl::adjustPathToCheck(int pathIndex)
{
    CHBTrace trace(&traceWorker);
    if (pathIndex != -1 && pathIndex < m_foundPaths.count()) {
        if (m_foundPaths.at(pathIndex) == m_mediaPath) {
            if (trace.isEnabled(64))
                trace.debug(s_pathUnchanged);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_oldDbMoved, m_mediaPath.c_str(), m_foundPaths.at(pathIndex).c_str());
            m_errors.m_bits = 0;
            m_checkRetries = 2;
            m_mediaPath = m_foundPaths.at(pathIndex);
            changeInstalledPath(m_foundPaths.at(pathIndex));
            m_checker.abortCheck();
        }
        return;
    }
    if (!hasAciosDbIni()) {
        if (trace.isEnabled(64))
            trace.debug(s_noAciosDbIni);
        if (m_foundPaths.count()) {
            m_errors = CDBErrorBits();
            m_errors.m_bits = 0;
            m_checkRetries = 2;
            const CHBString &path = m_foundPaths.at(0);
            m_mediaPath = path;
            if (trace.isEnabled(64))
                trace.debug(s_installNewDb, m_mediaPath.c_str());
            m_checker.abortCheck();
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(s_navMediaSize, m_foundPaths.count());
    }
    m_mediaPath = s_noPath;
    m_checker.abortCheck();
}
