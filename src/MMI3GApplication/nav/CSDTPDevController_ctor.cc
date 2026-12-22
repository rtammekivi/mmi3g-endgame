/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV18CSDTPDevController=0x09409c4c _ZN18CSDTPDevControllerC1Ev=0x081b5bf8 _ZN9CHBObjectC2Ev=0x08075388 _ZN15CMoipDaemonStubC2Ev=0x08c5551c _ZN14CSNCSDTPClientC2Ev=0x08e4c3c4 _ZN17CSDTPRingListenerC2Ev=0x081b5bd4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN11CSDTPLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSDTPDevController.h"

short currentThreadId() __asm__("FUN_08083014");

extern const char proxyName[] __asm__("s_09409e9c");
extern const char loggerName[] __asm__("s_09409eb0");
extern short ringThreadId __asm__("d_09a328f0");

CSDTPDevController::CSDTPDevController()
    : m_proxy(getSDTPProxy(proxyName)), m_timer(this), m_state(1), m_logger(CHBString(loggerName), 116)
{
    ringThreadId = currentThreadId();
    attach();
    m_timer.start(5000, -1);
    m_proxy->registerUpdate(0xc0000000, this);
    m_proxy->registerUpdate(0xc0000001, this);
    m_proxy->registerUpdate(0xc0000002, this);
    m_proxy->registerUpdate(0x80000004, this);
    m_proxy->registerUpdate(0x80000000, this);
    m_proxy->registerUpdate(0x80000002, this);
    m_proxy->registerUpdate(0x80000001, this);
    m_proxy->registerUpdate(0x80000003, this);
}
