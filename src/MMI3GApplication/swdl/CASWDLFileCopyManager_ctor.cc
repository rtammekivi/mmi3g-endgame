/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlTimerC1EP17CSwdlTimerHandlerRK9CHBString=0x086ed008 _ZN14CSwdlSemaphoreC1Eii=0x080847d8 _ZN17CSwdlEventHandlerC2Ev=0x0861d94c _ZN17CSwdlTimerHandlerC2Ev=0x0808581c _ZN21CASWDLFileCopyManagerC1Ev=0x086432d0 _ZN22CSPHddMgrIntClientBaseC2EPv=0x09032aec _ZN23CSPSwdlConfigClientBaseC2EPv=0x08607ddc _ZN24CASWDLFileCopyInfoVectorC1Ev=0x08640d80 _ZN7CHBListI20CASWDLDeviceVersionsEC1Ev=0x0860cd3c _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListIS_I17CASWDLCheckResultEEC1Ev=0x086432b0 _ZN7CHBListIS_I9CHBStringEEC1Ev=0x08498710 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV21CASWDLFileCopyManager=0x095b084c _Znwj=0x0807e738 */
#include "CASWDLFileCopyManager.h"

void *operator new(unsigned size) throw();

extern const char sSoftwareDownloadSelection[] __asm__("s_095b0d3c");
extern const char sHddMgrInt[] __asm__("s_095b0d58");
extern const char sFileCopyManager[] __asm__("s_095b0d64");
extern const char sSourceFile[] __asm__("s_095b09e4");

CASWDLFileCopyManager::CASWDLFileCopyManager()
    : CSPSwdlConfigClientBase((void *)sSoftwareDownloadSelection), CSPHddMgrIntClientBase((void *)sHddMgrInt), m_infos(0), m_copyThread(CSwdlNoThread),
      m_checkThread(CSwdlNoThread), m_remountThread(CSwdlNoThread), m_64(0), m_68(0),
      m_stopping(0), m_70(0), m_74(0), m_78(0), m_remountIndex(0), m_remountMode(0), m_2c4(0), m_2c8(0),
      m_timer(this, CHBString(sFileCopyManager)), m_copy(0), m_semaphore(1, 0)
{
    m_infos = new CASWDLFileCopyInfoVector;
    if (!m_infos)
        hbAssertFailed(132, sSourceFile);
    CSPHddMgrIntClientBase::request(0xc0000005, true);
}
