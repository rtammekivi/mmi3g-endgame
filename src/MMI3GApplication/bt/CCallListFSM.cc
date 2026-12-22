/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
class CHBTimer {
public:
    int m_0[5];
};

struct CHBTimerEvent {
    int m_0[5];
    int m_timer;
};

class CCallListFSM {
public:
    void processEvent(const CHBTimerEvent &event) __asm__("FUN_0921bd18");
    void onTimerDisconnectTimeout() __asm__("FUN_0921bbec");
    void onTimerNoExtendedReleaseCauseUpdate() __asm__("FUN_0921baa4");
    void onTimerNameResolutionTimeout() __asm__("FUN_0921b978");

private:
    char m_0[116];
    CHBTimer m_disconnectTimer;
    CHBTimer m_releaseCauseTimer;
    CHBTimer m_nameResolutionTimer;
};

int hbTimerEquals(int id, const CHBTimer *timer) __asm__("FUN_080949b0");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const char sCCallListFSMCpp[] __asm__("s_099e46b0");
extern const char sCCallListFSMProcessEventConstCHBTimerEventReceivedInvalidTimer[] __asm__("s_099e4a44");

void CCallListFSM::processEvent(const CHBTimerEvent &event)
{
    int timer = event.m_timer;
    if (hbTimerEquals(timer, &m_disconnectTimer))
        onTimerDisconnectTimeout();
    else if (hbTimerEquals(timer, &m_releaseCauseTimer))
        onTimerNoExtendedReleaseCauseUpdate();
    else if (hbTimerEquals(timer, &m_nameResolutionTimer))
        onTimerNameResolutionTimeout();
    else
        hbErrorMsg(1629, sCCallListFSMCpp, sCCallListFSMProcessEventConstCHBTimerEventReceivedInvalidTimer);
}
