/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d076ec __asm__("d_09d076ec");
extern const char s_0970b874[] __asm__("s_0970b874");
extern const char s_0970b894[] __asm__("s_0970b894");
extern const char s_0970b8c4[] __asm__("s_0970b8c4");
extern const char s_0970b8d0[] __asm__("s_0970b8d0");
extern const char s_0970b8dc[] __asm__("s_0970b8dc");
extern const char s_0970b8e0[] __asm__("s_0970b8e0");
extern const char s_0970b8ec[] __asm__("s_0970b8ec");
extern const char s_0970b8f8[] __asm__("s_0970b8f8");
extern const char s_0970b904[] __asm__("s_0970b904");
extern const char s_0970b920[] __asm__("s_0970b920");
extern const char s_0970b934[] __asm__("s_0970b934");
extern const char s_0970b954[] __asm__("s_0970b954");

void CPhonebookDownloadCtrlActionHandlerImpl::errorStateTimedOut()
{
    CHBTrace trace(&d_09d076ec);
    trace.error(s_0970b874);
    trace.error(s_0970b894);
    trace.error(s_0970b8c4, m_ctrl->getFSM().getStateName());
    trace.error(s_0970b8f8,
        m_ctrl->getClient() == 0 ? s_0970b8d0
        : m_ctrl->getClient() == &m_ctrl->getNad() ? s_0970b8dc
        : m_ctrl->getClient() == &m_ctrl->getBluephone() ? s_0970b8e0 : s_0970b8ec);
    if (m_ctrl->getNad().getData()->m_availabilityValidity == PHONEBOOK_DATA_VALID)
        trace.error(s_0970b904, m_ctrl->getNad().getData()->getAvailability());
    else
        trace.error(s_0970b920);
    if (m_ctrl->getBluephone().getData()->m_availabilityValidity == PHONEBOOK_DATA_VALID)
        trace.error(s_0970b934, m_ctrl->getBluephone().getData()->getAvailability());
    else
        trace.error(s_0970b954);
    trace.error(s_0970b874);
}
