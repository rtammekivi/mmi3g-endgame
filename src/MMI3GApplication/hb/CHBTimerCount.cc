/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerC2EP16CHBTimerListener=0x08094920 */
#include "CHBThread.h"

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    CHBTimerListener *m_listener;
    int m_interval;
    int m_count;
    int m_id;
};

extern CHBMutex s_timerLock __asm__("d_09a6b89c");
extern unsigned s_timerCount __asm__("d_09a31898");
extern unsigned s_highestTimerCount __asm__("d_09a3189c");

CHBTimer::CHBTimer(CHBTimerListener *listener) : m_listener(listener), m_interval(0), m_count(0), m_id(0)
{
    s_timerLock.lock();
    s_timerCount++;
    if (s_timerCount > s_highestTimerCount)
        s_highestTimerCount = s_timerCount;
    s_timerLock.unlock();
}
