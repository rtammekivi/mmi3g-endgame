/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CHBWorkerThreadD2Ev=0x08c78280 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN18CSwdlSortedStringsD1Ev=0x0860ca4c _ZN20CASWDLFileCopyThreadD0Ev=0x0863c894 _ZN20CASWDLFileCopyThreadD1Ev=0x0863c988 _ZN24CASWDLFileCopyInfoVectorD1Ev=0x08640ccc _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV20CASWDLFileCopyThread=0x095afd0c _ZdlPv=0x0807e414 */
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");

CASWDLFileCopyThread::~CASWDLFileCopyThread()
{
    CHBTrace trace(&traceFileCopyThread);
    if (!m_copy->m_doneRaised) {
        m_copy->m_finished = 1;
        m_copy->stop(0);
        m_copy->m_done.raise();
    }
}
