/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d076bc __asm__("d_09d076bc");
extern const CHBTraceInfo d_09d076a4 __asm__("d_09d076a4");
extern const char s_0970b194[] __asm__("s_0970b194");
extern const char s_0970b1ac[] __asm__("s_0970b1ac");
extern const char s_0970b1f8[] __asm__("s_0970b1f8");

void CProfileManagerClient::responseLockDatabaseResult(const int &result)
{
    CHBTrace trace(&d_09d076bc);
    if (result == 0) {
        m_ctrl->getFSM().lockTablesFinished();
    } else {
        trace.info(s_0970b194, result);
        m_ctrl->getFSM().disconnect();
        m_ctrl->getFSM().lockTablesFinished();
    }
}

void CProfileManagerClient::responseDeviceConnectedResult(const int &result, int simNew, int meNew, int simOld, int meOld)
{
    CHBTrace trace(&d_09d076a4);
    if (result == 0) {
        m_simNew = simNew;
        m_simOld = simOld;
        m_meNew = meNew;
        m_meOld = meOld;
        trace.info(s_0970b1ac, simNew, simOld, meNew, meOld);
        m_ctrl->getFSM().responseConnected();
    } else {
        trace.info(s_0970b1f8, result);
        m_ctrl->getFSM().disconnect();
    }
}
