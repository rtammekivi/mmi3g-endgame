#ifndef CPERSISTENCYTIMER_H
#define CPERSISTENCYTIMER_H

#pragma interface

class CHBTimerEvent {
public:
    const void *timer() const { return m_timer; }

private:
    int m_0[5];
    const void *m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent *event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

int isSameTimer(const void *timer, const CHBTimer &other) __asm__("FUN_080949b0");

#endif
