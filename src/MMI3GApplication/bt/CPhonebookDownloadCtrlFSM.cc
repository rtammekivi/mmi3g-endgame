/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN25CPhonebookDownloadCtrlFSMC1EP32CPhonebookDownloadCtrlFSMContext=0x0921d92c _ZN15CHBEventHandlerC2Ev=0x0808581c _ZN33CPhonebookDownloadCtrlFSMTriggersC2Ev=0x0921d7a4 _ZN8CHBTimerC1EP15CHBEventHandler=0x08094968 _ZN12CSimIdentityC1Ev=0x084be93c _ZN15CConnectionInfoC1Ev=0x09221914 _ZTV25CPhonebookDownloadCtrlFSM=0x099e4f74 */
#include "CPhonebookDownloadCtrlFSM.h"

CPhonebookDownloadCtrlFSM::CPhonebookDownloadCtrlFSM(CPhonebookDownloadCtrlFSMContext *context)
    : m_context(context), m_state(31), m_inAction(0), m_timer(this), m_timeout(10000), m_196(0), m_200(0), m_204(0),
      m_208(0), m_228(0)
{
    m_history[0] = 29;
    m_history[1] = 28;
    m_history[2] = 31;
    m_history[3] = 31;
    m_history[4] = 31;
    m_history[5] = 31;
    m_history[6] = 31;
    m_history[7] = 31;
    m_history[8] = 31;
    m_history[9] = 31;
    m_history[10] = 31;
    m_history[11] = 31;
    m_history[12] = 13;
    m_history[13] = 31;
    m_history[14] = 31;
    m_history[15] = 31;
    m_history[16] = 31;
    m_history[17] = 31;
    m_history[18] = 31;
    m_history[19] = 31;
    m_history[20] = 31;
    m_history[21] = 31;
    m_history[22] = 31;
    m_history[23] = 31;
    m_history[24] = 31;
    m_history[25] = 31;
    m_history[26] = 31;
    m_history[27] = 31;
    m_history[28] = 31;
    m_history[29] = 31;
    m_history[30] = 31;
    m_history[31] = 31;
    initialize();
}
