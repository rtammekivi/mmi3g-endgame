/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 */

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sCHBFunctionPropMotherArrayCpp[] __asm__("s_093d80a8");

class CHBFunctionBase {
public:
    virtual ~CHBFunctionBase();
};

struct CHBFunctionEntry {
    unsigned short m_functionId;
    CHBFunctionBase *m_function;
};

class CHBFunctionMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_0808ffc0");
    CHBFunctionEntry &at(int index) __asm__("FUN_0808ee14");
    int remove(const unsigned short &functionId) __asm__("FUN_08090004");

private:
    int m_data[7];
};

struct CHBFunctionBlock {
    char m_pad[32];
    CHBFunctionMap m_functions;
};

struct CHBArrayWindowRequest {
    unsigned short m_windowId;
    int m_client;
};

struct CHBArrayWindowEntry {
    int m_key;
    CHBArrayWindowRequest *m_request;
};

class CHBArrayWindowMap {
public:
    int count() const { return m_count; }

    CHBArrayWindowEntry &at(int index) __asm__("FUN_08096c14");
    int remove(const unsigned short &windowId) __asm__("FUN_080973d0");

private:
    int m_count;
    int m_data[6];
};

class CHBWindowIdList {
public:
    void insert(int index, int count, const unsigned short *ids) __asm__("FUN_08064668");

private:
    int m_data[4];
};

class CHBTimer {
public:
    ~CHBTimer();

    int isRunning() const { return m_id != 0; }

    void stop() __asm__("FUN_08094a38");

private:
    int m_data[3];
    int m_id;
};

struct CHBWindowTimer {
    int m_window;
    CHBTimer m_timer;
};

class CHBWindowTimerList {
public:
    int count() const { return m_count; }

    CHBWindowTimer *&at(int index) __asm__("FUN_08096b1c");
    void remove(int first, int last) __asm__("FUN_08096c60");

private:
    int m_count;
    int m_data[3];
};

struct CHBTimerEvent {
    char m_pad[20];
    int m_timerId;
};

int hbTimerOwns(int id, CHBTimer *timer) __asm__("FUN_080949b0");

class CHBFunctionPropMotherArray {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual CHBFunctionBlock *block();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void windowTimedOut(int window);

    void timerExpired(const CHBTimerEvent *event) __asm__("FUN_08096cc0");
    void removeWindow(unsigned short windowId) __asm__("FUN_08097a50");
    void removeAll() __asm__("FUN_08097af4");
    void cancel(int all) __asm__("FUN_08097e0c");

private:
    int m_4[3];
    CHBWindowIdList m_freeIds;
    CHBArrayWindowMap m_windows;
    CHBWindowTimerList m_timers;
};

void CHBFunctionPropMotherArray::timerExpired(const CHBTimerEvent *event)
{
    int id = event->m_timerId;

    for (int i = 0; i < m_timers.count(); i++) {
        CHBWindowTimer *timer = m_timers.at(i);
        if (timer && hbTimerOwns(id, &timer->m_timer)) {
            windowTimedOut(timer->m_window);
            m_timers.remove(i, i);
            delete timer;
            return;
        }
    }
}

void CHBFunctionPropMotherArray::removeWindow(unsigned short windowId)
{
    if (!block()) {
        hbAssertFailed(347, sCHBFunctionPropMotherArrayCpp);
        return;
    }
    int index = block()->m_functions.find(windowId);
    if (index != -1) {
        CHBFunctionBase *function = block()->m_functions.at(index).m_function;
        if (function) {
            block()->m_functions.remove(windowId);
            delete function;
            m_windows.remove(windowId);
        }
    }
}

void CHBFunctionPropMotherArray::removeAll()
{
    for (int i = m_windows.count() - 1; i >= 0; i--) {
        CHBArrayWindowRequest *request = m_windows.at(i).m_request;
        if (request) {
            removeWindow(request->m_windowId);
            m_freeIds.insert(0, 1, &request->m_windowId);
            delete request;
        }
    }
    for (int i = m_timers.count() - 1; i >= 0; i--) {
        CHBWindowTimer *timer = m_timers.at(i);
        if (timer && timer->m_timer.isRunning())
            timer->m_timer.stop();
        m_timers.remove(i, i);
        delete timer;
    }
}

void CHBFunctionPropMotherArray::cancel(int all)
{
    for (int i = m_windows.count() - 1; i >= 0; i--) {
        CHBArrayWindowRequest *request = m_windows.at(i).m_request;
        if (!request)
            continue;
        if (!(unsigned short)request->m_client)
            if (!all)
                continue;
        {
            m_freeIds.insert(0, 1, &request->m_windowId);
            removeWindow(request->m_windowId);
            delete request;
        }
    }
    for (int i = m_timers.count() - 1; i >= 0; i--) {
        CHBWindowTimer *timer = m_timers.at(i);
        if (timer && timer->m_timer.isRunning())
            timer->m_timer.stop();
        delete timer;
        m_timers.remove(i, i);
    }
}
