/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#pragma interface

struct sigset_t {
    int m_bits[2];
};

struct siginfo_t {
    int m_signal;
    int m_code;
    int m_error;
    int m_value;
    int m_16[6];
};

int sigemptyset(sigset_t *set) __asm__("FUN_08049184");
int sigaddset(sigset_t *set, int signal) __asm__("FUN_0804a208");
int SignalProcmask(int process, int thread, int how, const sigset_t *set, sigset_t *old) __asm__("FUN_08049ce4");
int SignalWaitinfo(const sigset_t *set, siginfo_t *info) __asm__("FUN_0804a588");
int pthread_self() __asm__("FUN_0804c3f0");
int pthread_mutex_lock(int *mutex) __asm__("FUN_0804c770");
int pthread_mutex_unlock(int *mutex) __asm__("FUN_0804bd28");
int *errnoLocation() __asm__("FUN_0804acc0");
void *fillMemory(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");

enum { SIGNAL_INT = 2, SIGNAL_QUIT = 3, SIGNAL_TERM = 15, SIGNAL_CHILD = 18, SIGNAL_POWER = 19 };

class CHBSignalObserver {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void interrupted();
    virtual void quit();
    virtual void powerFail();
    virtual void failed(int error);
};

struct CHBChildWaiter {
    int wait(CHBSignalObserver *observer) __asm__("FUN_0807fcf4");

    unsigned m_count;
    volatile int *m_children;
    int m_thread;
    int m_mutex[2];
    volatile int m_running;
};

int CHBChildWaiter::wait(CHBSignalObserver *observer)
{
    int failed = 0;
    int index = -2;
    sigset_t set;
    sigset_t old;
    if (sigemptyset(&set) || sigaddset(&set, SIGNAL_CHILD) || sigaddset(&set, SIGNAL_POWER)
        || sigaddset(&set, SIGNAL_INT) || sigaddset(&set, SIGNAL_TERM) || sigaddset(&set, SIGNAL_QUIT)
        || SignalProcmask(0, 0, 0, &set, &old) == -1)
        failed = 1;
    int blocked = failed ^ 1;
    if (failed) {
        if (observer)
            observer->failed(*errnoLocation());
    }
    m_thread = pthread_self();
    m_running = 1;
    while (!failed && m_running) {
        siginfo_t info;
        fillMemory(&info, 0, sizeof(info));
        int error = pthread_mutex_unlock(m_mutex);
        int rejected = error != 0;
        int observed = observer != 0;
        if (rejected & observed)
            observer->failed(error);
        failed = error != 0;
        if (!failed) {
            error = SignalWaitinfo(&set, &info);
            if (error < 0) {
                if (observer)
                    observer->failed(-error);
            } else {
                error = 0;
            }
            failed = error != 0;
            if (!failed) {
                error = pthread_mutex_lock(m_mutex);
                if (error == 0) {
                    if (info.m_signal == SIGNAL_CHILD) {
                        if (info.m_code - 1 <= 2u) {
                            for (unsigned i = 0; i < m_count; i++) {
                                if (m_children[i] != -1 && m_children[i] == info.m_value) {
                                    m_running = 0;
                                    index = i;
                                    i = m_count;
                                }
                            }
                        }
                        if (info.m_code == 0)
                            m_running = 0;
                    } else if (observer) {
                        if (info.m_signal == SIGNAL_INT)
                            observer->interrupted();
                        else if (info.m_signal == SIGNAL_POWER)
                            observer->powerFail();
                        else {
                            int terminated = info.m_signal == SIGNAL_TERM;
                            int aborted = info.m_signal == SIGNAL_QUIT;
                            if (terminated | aborted)
                                observer->quit();
                        }
                    }
                } else {
                    if (observer)
                        observer->failed(error);
                    failed = 1;
                }
            }
        }
    }
    m_thread = 0;
    if (blocked && SignalProcmask(0, 0, 2, &old, 0) == -1 && observer)
        observer->failed(*errnoLocation());
    return index;
}
