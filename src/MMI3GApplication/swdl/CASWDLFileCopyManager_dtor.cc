/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CSwdlTimerD1Ev=0x086ed054 _ZN14CSwdlSemaphoreD1Ev=0x080847ec _ZN17CSwdlEventHandlerD2Ev=0x0861d908 _ZN17CSwdlTimerHandlerD2Ev=0x080857fc _ZN21CASWDLFileCopyManagerD0Ev=0x08642ee4 _ZN21CASWDLFileCopyManagerD1Ev=0x086430ec _ZN22CSPHddMgrIntClientBaseD2Ev=0x09032b58 _ZN23CSPSwdlConfigClientBaseD2Ev=0x08607e48 _ZN24CASWDLFileCopyInfoVectorD1Ev=0x08640ccc _ZN7CHBListI20CASWDLDeviceVersionsED1Ev=0x0860cce4 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListIS_I17CASWDLCheckResultEED1Ev=0x08642e50 _ZN7CHBListIS_I9CHBStringEED1Ev=0x08498a4c _ZN9CHBStringD1Ev=0x08077774 _ZTV21CASWDLFileCopyManager=0x095b084c _ZThn16_N21CASWDLFileCopyManagerD0Ev=0x08642ed8 _ZThn16_N21CASWDLFileCopyManagerD1Ev=0x086430e0 _ZThn32_N21CASWDLFileCopyManagerD0Ev=0x08642ecc _ZThn32_N21CASWDLFileCopyManagerD1Ev=0x086430d4 _ZThn48_N21CASWDLFileCopyManagerD0Ev=0x08642ec0 _ZThn48_N21CASWDLFileCopyManagerD1Ev=0x086430c8 _ZThn60_N21CASWDLFileCopyManagerD0Ev=0x08642eb4 _ZThn60_N21CASWDLFileCopyManagerD1Ev=0x086430bc _ZThn76_N21CASWDLFileCopyManagerD0Ev=0x08642ea8 _ZThn76_N21CASWDLFileCopyManagerD1Ev=0x086430b0 _ZdlPv=0x0807e414 */
#include "CASWDLFileCopyManager.h"

CASWDLFileCopyManager::~CASWDLFileCopyManager()
{
    unsubscribe();
    if (m_infos) {
        delete m_infos;
        m_infos = 0;
    }
    if (m_copy) {
        m_copy->m_finished = 1;
        m_copy->stop(0);
    }
    if (m_copyThread != CSwdlNoThread) {
        hbCancelThread(m_copyThread);
        m_copyThread = CSwdlNoThread;
    }
    if (m_checkThread != CSwdlNoThread) {
        hbCancelThread(m_checkThread);
        m_checkThread = CSwdlNoThread;
    }
    if (m_remountThread != CSwdlNoThread) {
        hbCancelThread(m_remountThread);
        m_remountThread = CSwdlNoThread;
    }
    if (m_copy) {
        delete m_copy;
        m_copy = 0;
    }
}

void CASWDLFileCopyManager::stopThreads()
{
    m_stopping = 1;
    hbSleep(1000);
    hbCancelThread(m_copyThread);
    m_copyThread = CSwdlNoThread;
    hbCancelThread(m_checkThread);
    m_checkThread = CSwdlNoThread;
    hbCancelThread(m_remountThread);
    m_remountThread = CSwdlNoThread;
    m_stopping = 0;
    unsubscribe();
}
