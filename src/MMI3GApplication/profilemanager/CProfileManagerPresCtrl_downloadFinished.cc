/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-cse-skip-blocks */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceCProfileManagerPresCtrlDownloadFinished5 __asm__("d_09cffbb0");
extern const char s_0968aebc[];
extern const char s_0968a5d0[];
extern const char s_0968aeb8[];
extern const char s_0968aef0[];

void CProfileManagerPresCtrl::downloadFinished5()
{
    CHBTrace trace(&traceCProfileManagerPresCtrlDownloadFinished5);
    trace.info(s_0968aebc, m_newDataLoaded ? s_0968a5d0 : s_0968aeb8);
    downloadFinished(0, 0, 0, m_newDataLoaded == 0);
    trace.info(s_0968aef0);
    setDownloadActive(0);
    if (newDataLoaded())
        dataLoaded();
    finalizeDownloadFinished(0);
}
