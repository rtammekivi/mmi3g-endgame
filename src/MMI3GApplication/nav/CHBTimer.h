#ifndef CHBTIMER_H
#define CHBTIMER_H

class CHBTimerListener;

class CHBTimer {
public:
    explicit CHBTimer(CHBTimerListener *listener);
    bool operator==(const CHBTimer &other) const __asm__("FUN_080949b0");
    void start(int milliseconds, int repeats) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

struct CNavTimerEvent {
    int m_0[5];
    CHBTimer *m_timer;
};

#endif
