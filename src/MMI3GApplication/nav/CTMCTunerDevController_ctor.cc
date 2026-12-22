/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CTMCTunerDevController=0x094097b8 _ZN22CTMCTunerDevControllerC1Ev=0x081b4630 _ZN9CHBObjectC2Ev=0x08075388 _ZN15CMoipDaemonStubC2Ev=0x08c5551c _ZN20CSNCTMCTunerListenerC2Ev=0x08e4ad38 _ZN16CTMCRingListenerC2Ev=0x081b460c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN11CSDTPLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CTMCTunerDevController.h"

short currentThreadId() __asm__("FUN_08083014");

extern const char proxyName[] __asm__("s_09409948");
extern const char loggerName[] __asm__("s_09409960");
extern short ringThreadId __asm__("d_09a328e8");

CTMCTunerDevController::CTMCTunerDevController()
    : m_proxy(getTMCTunerProxy(proxyName)), m_timer(this), m_state(1), m_logger(CHBString(loggerName), 116)
{
    ringThreadId = currentThreadId();
    attach();
    m_timer.start(500, -1);
    m_proxy->requestNotification(0xc0000000, this);
    m_proxy->requestNotification(0xc0000001, this);
    m_proxy->requestNotification(0xc0000002, this);
    m_proxy->requestNotification(0xc0000003, this);
    m_proxy->requestNotification(0xc0000004, this);
    m_proxy->requestNotification(0xc0000005, this);
}
