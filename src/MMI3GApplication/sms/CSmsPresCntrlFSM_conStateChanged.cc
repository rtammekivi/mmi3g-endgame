/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CSmsPresentationController.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatalError(int line, const char *file, const char *message) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceSmsPresCntrlFSM __asm__("d_09d05f88");
extern const char *const stateNames[] __asm__("d_096f1c2c");
extern const char sFile[] __asm__("s_096f1944");
extern const char sEventReceived[] __asm__("s_096f1a64");
extern const char sEvent[] __asm__("s_096f1aa8");
extern const char sIllegalCall[] __asm__("s_096f19ac");
extern const char sClass[] __asm__("s_096f19e0");
extern const char sCaller[] __asm__("s_096f1ab8");
extern const char sTransition[] __asm__("s_096f19f4");
extern const char sConnected[] __asm__("s_096f1904");
extern const char sNotConnected[] __asm__("s_096f18f4");
extern const char sSmsPresCntrl[] __asm__("s_096f18e4");
extern const char sNotProcessed[] __asm__("s_096f1a1c");

void CSmsPresCntrlFSM::onEventConStateChanged()
{
    CHBTrace trace(&traceSmsPresCntrlFSM);
    trace.info(sEventReceived, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(502, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(505, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (m_deviceConnected && m_serviceConnected && isInState(NotConnected)) {
                trace.info(sTransition, sNotConnected, sConnected, sSmsPresCntrl);
                exitState(NotConnected);
                m_actions->connected();
                enterState(Connected);
                m_initial[SmsPresCntrl] = Connected;
            } else if (!(m_deviceConnected && m_serviceConnected) && isInState(Connected)) {
                trace.info(sTransition, sConnected, sNotConnected, sSmsPresCntrl);
                exitState(Connected);
                m_actions->disconnected();
                enterState(NotConnected);
                m_initial[SmsPresCntrl] = NotConnected;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(sNotProcessed, stateNames[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
