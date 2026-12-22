/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_enterState[] __asm__("s_094263d8");

class CNdlState {
public:
    int getState() __asm__("FUN_08237f74");
    void enterState(int state) __asm__("FUN_08237fa8");

private:
    void *m_owner;
    int m_state;
};

void CNdlState::enterState(int state)
{
    if (state != getState()) {
        navTrace(ndlTrace, s_enterState, state, getState());
        m_state = state;
    }
}
