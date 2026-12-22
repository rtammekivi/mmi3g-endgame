/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN8CHBTimerdlEPv=0x0807e414 _ZN8CHBTimerC1EP14CHBTimerClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN16CGDTCPTimerEventC1EP18CGDTCPTimerManageri=0x0843f618 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceTimerManager __asm__("d_09cdc288");
extern const char fileTimerManager[] __asm__("s_0951a894");
extern const char msgAlreadyStarted[] __asm__("s_0951a8ac");
extern const char msgTimerNull[] __asm__("s_0951a8e0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CGDTCPTimerManager;

class CHBTimerClient {
public:
    virtual ~CHBTimerClient();
    virtual void onTimer();

private:
    char m_4[12];
};

class CGDTCPTimerEvent : public CHBTimerClient {
public:
    CGDTCPTimerEvent(CGDTCPTimerManager *manager, int id);

private:
    CGDTCPTimerManager *m_manager;
    int m_id;
};

class CHBTimer {
public:
    CHBTimer(CHBTimerClient *client);
    ~CHBTimer();
    void operator delete(void *p);
    void start(int interval, int count) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

struct CTimerEntry {
    int m_id;
    CHBTimer *m_timer;
};

struct CTimerEventEntry {
    int m_id;
    CGDTCPTimerEvent *m_event;
};

class CTimerMap {
public:
    int find(const int &id) __asm__("FUN_0843fd20");
    CTimerEntry &at(int i) __asm__("FUN_0843f930");
    int insert(const int &id, CHBTimer *const &timer) __asm__("FUN_084400d8");
    void remove(int first, int last) __asm__("FUN_084404fc");

private:
    int m_0[7];
};

class CTimerEventMap {
public:
    int find(const int &id) __asm__("FUN_0843fe20");
    CTimerEventEntry &at(int i) __asm__("FUN_0843f97c");
    int insert(const int &id, CGDTCPTimerEvent *const &event) __asm__("FUN_08440388");
    void remove(int first, int last) __asm__("FUN_08440574");

private:
    int m_0[7];
};

class CGDTCPTimerManager {
public:
    void startTimer(unsigned id, int interval) __asm__("FUN_084403c4");
    void stopTimer(unsigned id) __asm__("FUN_084405ec");

private:
    int m_0;
    CTimerMap m_timers;
    CTimerEventMap m_events;
};

void CGDTCPTimerManager::startTimer(unsigned id, int interval)
{
    CHBTrace trace(&traceTimerManager);
    int i = m_timers.find(id);
    CHBTimer *timer = 0;
    CGDTCPTimerEvent *event = 0;
    if (i == -1) {
        event = new CGDTCPTimerEvent(this, id);
        timer = new CHBTimer(event);
        if (!m_timers.insert(id, timer))
            hbAssertFailed(97, fileTimerManager);
        if (!m_events.insert(id, event))
            hbAssertFailed(101, fileTimerManager);
    } else {
        trace.warning(msgAlreadyStarted, id);
        timer = m_timers.at(i).m_timer;
    }
    if (timer)
        timer->start(interval, 1);
    else
        trace.warning(msgTimerNull, id);
}

void CGDTCPTimerManager::stopTimer(unsigned id)
{
    int i = m_timers.find(id);
    if (i != -1) {
        delete m_timers.at(i).m_timer;
        m_timers.remove(i, i);
    }
    i = m_events.find(id);
    if (i != -1) {
        delete m_events.at(i).m_event;
        m_events.remove(i, i);
    }
}
