/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN10CSwdlTimerC1EP17CSwdlTimerHandlerRK9CHBString=0x086ed008 _ZN17CSwdlTimerHandlerC2Ev=0x0808581c _ZN21CASWDLLimitedLifetimeC1EP9CSwdlStub=0x0863b440 _ZN25CSPHPersistenceClientBaseC2EPv=0x08718948 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV21CASWDLLimitedLifetime=0x095af2bc */
#include "CASWDLLimitedLifetime.h"

extern const char sPersistencePresCtrl[] __asm__("s_095af78c");
extern const char sSwdlLtdLifetimeRead[] __asm__("s_095af7a0");
extern const char sSwdlLtdLifetimeWriteInt[] __asm__("s_095af7b4");
extern const char sSwdlLtdLifetimeWriteString[] __asm__("s_095af7cc");

CASWDLLimitedLifetime::CASWDLLimitedLifetime(CSwdlStub *stub)
    : CSPHPersistenceClientBase((void *)sPersistencePresCtrl), m_readTimer(this, CHBString(sSwdlLtdLifetimeRead)),
      m_writeIntTimer(this, CHBString(sSwdlLtdLifetimeWriteInt)), m_writeStringTimer(this, CHBString(sSwdlLtdLifetimeWriteString)),
      m_stub(stub), m_countdown(0), m_newCountdown(0), m_countdownRead(0), m_versionRead(0), m_7c(0), m_resultPending(0)
{
}
