/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListIiE6resizeEiRKi=0x0806de7c */

#include "CVCardCtrl.h"

extern const CHBTraceInfo d_09d075b4 __asm__("d_09d075b4");
extern const CHBTraceInfo d_09d075c0 __asm__("d_09d075c0");
extern const char s_0970a67c[] __asm__("s_0970a67c");
extern const char s_0970a6a8[] __asm__("s_0970a6a8");
extern const char s_0970a658[] __asm__("s_0970a658");

void CVCardCtrl::responseConnectService(const CHBString &address, const CHBString &name, const int &service, const int &result)
{
    CHBTrace trace(&d_09d075b4);
    if (result == 0) {
        if (trace.isEnabled(64))
            trace.debug(s_0970a67c, address.c_str(), name.c_str());
        sendVCards(m_ids);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_0970a6a8, result, address.c_str(), name.c_str());
        m_ids.resize(0, 0);
        responseSendVCards(1);
    }
}

void CVCardCtrl::responseDisconnectService(const CHBString &address, const int &service, const int &result)
{
    CHBTrace trace(&d_09d075c0);
    if (trace.isEnabled(64))
        trace.debug(s_0970a658, result, address.c_str());
    m_ids.resize(0, 0);
    responseSendVCards(m_state);
}
