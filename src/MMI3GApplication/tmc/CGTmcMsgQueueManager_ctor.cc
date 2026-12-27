/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN15CTmcMsgReceiverC2Ev=0x080e9ee8 _ZN15CTmcMsgReceiverD2Ev=0x080e9d88 _ZN14CGTmcComponentC2Ev=0x08075388 _ZN14CGTmcComponentD2Ev=0x080753b4 _ZN20CGTmcMsgQueueManagerC1Ev=0x080e9f0c _ZN20CGTmcMsgQueueManagerD1Ev=0x080e9e64 _ZN20CGTmcMsgQueueManagerD0Ev=0x080e9dc0 _ZTV20CGTmcMsgQueueManager=0x093e5b64 */
#include "CGTmcMsgQueueManager.h"

extern CGTmcMsgQueueManager *tmcMsgQueueManager __asm__("d_09a31920");
extern short tmcMainThread __asm__("d_09a3191c");

void onTmcMsgQueueEvent(CTmcMsgQueue *queue, int event, int error) __asm__("FUN_080eac6c");
int currentThread() __asm__("FUN_08083014");

CGTmcMsgQueueManager::CGTmcMsgQueueManager() : m_jobId(1), m_fsm(0), m_incoming(0), m_outgoing(0), m_timer(self())
{
    CTmcMsgReceiver::attach(self());
    tmcMsgQueueManager = self();
    CTmcMsgQueue *queue = CTmcMsgQueue::incoming();
    if (queue)
        queue->setCallback(onTmcMsgQueueEvent);
    tmcMainThread = currentThread();
    m_timer.start(10000, -1);
}

CGTmcMsgQueueManager::~CGTmcMsgQueueManager()
{
    CTmcMsgReceiver::detach(self());
    m_timer.stop();
}
