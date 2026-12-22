#ifndef CHBTIMER_H
#define CHBTIMER_H

#pragma interface

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    bool operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct CHBTimerEvent {
    int m_0[5];
    const CHBTimer *m_timer;
};

#endif
