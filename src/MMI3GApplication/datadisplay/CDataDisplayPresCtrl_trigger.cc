/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceRequestTriggerNotification __asm__("d_09d01118");
extern const CHBTraceInfo traceRequestTriggerInit __asm__("d_09d01124");
extern const char s_0969cd20[] __asm__("s_0969cd20");
extern const char s_0969cd44[] __asm__("s_0969cd44");
extern const char s_096997b8[] __asm__("s_096997b8");
extern const char s_0969cd54[] __asm__("s_0969cd54");
extern const char s_0969cd70[] __asm__("s_0969cd70");

struct CDataDisplayState {
    int m_mainState;
    int m_initState;
};

class CDataDisplayPresCtrl {
public:
    void requestTriggerNotification() __asm__("FUN_088c5c64");
    void requestTriggerInit(const int &bResetMembers) __asm__("FUN_088c5ccc");
    void resetMembers() __asm__("FUN_088bfd2c");
    void onConnected() __asm__("FUN_088bcdfc");
    void startTimer(int id, int ms) __asm__("FUN_088bd5ac");
    int isAllNotified() __asm__("FUN_088bc784");
    void setMainState(int s) __asm__("FUN_088c3440");

    char m_pad0[0x21c];
    CDataDisplayState m_state;
};

void CDataDisplayPresCtrl::requestTriggerNotification()
{
    CHBTrace trace(&traceRequestTriggerNotification);
    trace.warning(s_0969cd20);
    resetMembers();
    onConnected();
}

void CDataDisplayPresCtrl::requestTriggerInit(const int &bResetMembers)
{
    CHBTrace trace(&traceRequestTriggerInit);
    trace.warning(s_0969cd54, bResetMembers ? s_0969cd44 : s_096997b8);
    int reset = bResetMembers;
    if (reset) {
        resetMembers();
        startTimer(0, 200);
    } else if (isAllNotified()) {
        m_state.m_mainState = 2;
        m_state.m_initState = 0;
        setMainState(1);
    } else {
        trace.warning(s_0969cd70);
    }
}
