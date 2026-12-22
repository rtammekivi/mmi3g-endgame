/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBMutexC1Ev=0x08081b74 _ZN8CHBMutexD1Ev=0x08081b8c _ZN7CHBWDogC1EP10CHBChanneliP23CHBThreadWatchdogClientij=0x08096354 sigemptyset=0x08049184 sigaddset=0x0804a208 sigaction=0x0804b580 pthread_kill=0x0804aef0 SignalProcmask_r=0x0804c8f8 pthread_getschedparam=0x0804a4fc pthread_setschedparam=0x0804aba8 */
#include "CHBThread.h"

struct CHBSignalSet {
    int m_bits[2];
};

struct CHBSignalAction {
    void (*m_handler)(int signal);
    int m_flags;
    CHBSignalSet m_mask;
};

struct CHBSchedulerParameters {
    int m_priority;
    int m_4[9];
};

struct CHBSystemPage {
    char m_0[32];
    unsigned short m_timeOffset;
};

union CHBClock {
    unsigned long long m_nanoseconds;
    int m_words[2];
};

struct CHBSystemTime {
    int m_0[4];
    CHBClock m_clock;
};

extern "C" {
int sigemptyset(CHBSignalSet *set);
int sigaddset(CHBSignalSet *set, int signal);
int sigaction(int signal, const CHBSignalAction *action, CHBSignalAction *old);
int pthread_kill(int thread, int signal);
int SignalProcmask_r(int process, int thread, int how, const CHBSignalSet *set, CHBSignalSet *old);
int pthread_getschedparam(int thread, int *policy, CHBSchedulerParameters *parameters);
int pthread_setschedparam(int thread, int policy, const CHBSchedulerParameters *parameters);
}

enum { WATCHDOG_SIGNAL = 16, UNBLOCK = 1, HIGHEST_PRIORITY = 63 };

enum { WATCHDOG_EXPIRED = 1, WATCHDOG_WARNING = 2 };

struct CHBWatchdogMessage {
    CHBWatchdogMessage(int type) : m_type(type), m_threadId(0) {}

    int m_type;
    unsigned short m_threadId;
};

void hbSendWatchdogMessage(CHBThreadWatchdogClient *client, const void *message, int size) __asm__("FUN_08095ffc");
void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08082e60");
void hbWatchdogSignal(int signal) __asm__("FUN_08095b40");
int hbThreadHandle(CHBThread *thread) __asm__("FUN_08083fd8");
void hbWatchdogExpired() __asm__("FUN_08096610");
int hbPulseArm(CHBChannel *channel, int pulse, int milliseconds, void (*handler)(), void *owner) __asm__("FUN_0807f718");
void hbFatalSystemError(int channel, const char *text) __asm__("FUN_08082540") __attribute__((noreturn));
extern int s_signalInstalled __asm__("d_09a318a8");
extern CHBSignalAction s_previousAction __asm__("d_09a6b8ec");
extern const CHBSystemPage *const g_systemPage __asm__("d_09a610f4");
extern const char watchdogFile[] __asm__("s_093d7fb8");
extern const char messageExceeded[] __asm__("s_093d7f90");
extern const char messageSetWatchdog[] __asm__("s_093d7fc4");

int hbInstallWatchdogSignal()
{
    int result = 0;
    if (s_signalInstalled == 0) {
        CHBSignalAction action;
        action.m_handler = hbWatchdogSignal;
        action.m_flags = 0;
        if (sigemptyset(&action.m_mask) == 0 && sigaction(WATCHDOG_SIGNAL, &action, &s_previousAction) != -1)
            result = 1;
        s_signalInstalled = result;
    }
    return result;
}

int hbRemoveWatchdogSignal()
{
    if (s_signalInstalled != 0) {
        int removed = sigaction(WATCHDOG_SIGNAL, &s_previousAction, 0) != -1;
        s_signalInstalled = removed ^ 1;
    }
    return 1;
}

void CHBThreadWatchdogClient::interrupt(CHBWDog *watchdog)
{
    int thread = hbThreadHandle(m_thread);
    CHBSignalSet set;
    if (sigemptyset(&set) == 0 && sigaddset(&set, WATCHDOG_SIGNAL) == 0 && pthread_kill(thread, WATCHDOG_SIGNAL) == 0
        && SignalProcmask_r(0, thread, UNBLOCK, &set, 0) == 0) {
        CHBSchedulerParameters parameters;
        int policy;
        if (pthread_getschedparam(thread, &policy, &parameters) == 0) {
            parameters.m_priority = HIGHEST_PRIORITY;
            pthread_setschedparam(thread, policy, &parameters);
        }
    }
}

void CHBThreadWatchdogClient::warn(CHBWDog *watchdog)
{
    if (m_action != -1) {
        CHBWatchdogMessage message(WATCHDOG_WARNING);
        message.m_threadId = m_thread->m_id;
        hbSendWatchdogMessage(this, &message, sizeof(message));
    }
}

void CHBThreadWatchdogClient::expire(CHBWDog *watchdog)
{
    if (m_action != -1) {
        hbLog(0, 1, messageExceeded, m_thread->m_id, m_thread->name());
        CHBWatchdogMessage message(WATCHDOG_EXPIRED);
        message.m_threadId = m_thread->m_id;
        hbSendWatchdogMessage(this, &message, sizeof(message));
        interrupt(watchdog);
    }
}

CHBWDog::CHBWDog(CHBChannel *channel, int pulse, CHBThreadWatchdogClient *client, int interval, unsigned percent)
    : m_channel(channel), m_pulse(pulse), m_interval(interval), m_warningInterval(interval), m_expired(0), m_current(0),
      m_suspended(1), m_stopped(1), m_client(client)
{
    if (m_pulse == INVALID_PULSE)
        hbAssertFailed(147, watchdogFile);
    if (percent == 0 || percent > 100)
        percent = 100;
    m_warningInterval = (unsigned)m_warningInterval * percent / 100;
    m_times[0] = m_times[1] = 0;
}

void CHBWDog::trigger()
{
    if (m_interval != 0) {
        int next = m_current ^ 1;
        unsigned long long *time = &m_times[next];
        const volatile CHBClock *clock = &((const CHBSystemTime *)((const char *)g_systemPage + g_systemPage->m_timeOffset))->m_clock;
        do
            *time = clock->m_nanoseconds;
        while (clock->m_words[1] != ((CHBClock *)time)->m_words[1]);
        m_current = next;
        m_suspended = 0;
        m_expired = 0;
        if (m_stopped != 0) {
            int interval = -1;
            m_lock.lock();
            if (m_channel != 0 && m_stopped != 0) {
                interval = m_warningInterval;
                m_stopped = 0;
            }
            m_lock.unlock();
            if (interval != -1) {
                if (!hbPulseArm(m_channel, m_pulse, interval, hbWatchdogExpired, this))
                    hbFatalSystemError(0, messageSetWatchdog);
            }
        }
    }
}
