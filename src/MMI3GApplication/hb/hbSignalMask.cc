/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: sigemptyset=0x08049184 sigaddset=0x0804a208 SignalProcmask=0x08049ce4 sigismember=0x0804c230 SignalProcmask_r=0x0804c8f8 */
struct sigset_t {
    int m_bits[2];
};

extern "C" {
int sigemptyset(sigset_t *set);
int sigaddset(sigset_t *set, int signal);
int sigismember(const sigset_t *set, int signal);
int SignalProcmask(int process, int thread, int how, const sigset_t *set, sigset_t *old);
int SignalProcmask_r(int process, int thread, int how, const sigset_t *set, sigset_t *old);
}

enum { SIG_SETMASK = 2, SIGNAL_COUNT = 64 };

int hbChangeSignalMask(const int *signals, int count, int *previous, int how) __asm__("FUN_08080908");

int hbChangeSignalMask(const int *signals, int count, int *previous, int how)
{
    bool ok = false;
    sigset_t set;
    sigset_t old;
    if (!sigemptyset(&set) && !sigemptyset(&old))
        ok = true;
    while (count-- && ok)
        ok = sigaddset(&set, *signals++) == 0;
    if (ok)
        ok = SignalProcmask(0, 0, how, &set, &old) != -1;
    int found = 0;
    if (ok && previous) {
        for (int signal = 1; ok && signal <= SIGNAL_COUNT; signal++) {
            switch (sigismember(&old, signal)) {
            case -1:
                ok = false;
                SignalProcmask_r(0, 0, SIG_SETMASK, &old, 0);
                break;
            case 1:
                *previous++ = signal;
                found++;
                break;
            }
        }
    }
    return ok ? found : -1;
}
