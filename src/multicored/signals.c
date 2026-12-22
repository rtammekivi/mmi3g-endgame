#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"
#include "starter.h"

extern int signal_last __asm__("d_080603d0");
extern sigset_t signal_wait_mask __asm__("d_080603c8");
extern sigset_t signal_block_mask __asm__("d_080603bc");

unsigned long long mc_time_ns(void) __asm__("FUN_080465c0");
void sig_handler(int signo, siginfo_t *info) __asm__("FUN_0804b7e0");
void signals_init(void) __asm__("FUN_0804b9e0");
int signals_unblock(void) __asm__("FUN_0804bb00");

void sig_handler(int signo, siginfo_t *info)
{
    starter_t *st = starters.first;
    int status = -1;
    int pid;
    unsigned int signals;

    signal_last = signo;
    switch (signo) {
    case SIGINT:
    case SIGTERM:
        mc_exiting = 1;
        break;
    case SIGUSR2:
        if (mc_features & 3) {
            mc_signals |= 0x1000;
            if (mc_features & 4)
                mc_signals |= 0x6000;
        }
        break;
    case SIGCHLD:
        pid = info->si_pid;
        for (; st != NULL; st = st->next) {
            if (st->pid == pid) {
                if ((st->flags & 0x110) == 0x110) {
                    ClockTime_r(st->clock_id, NULL, &st->cpu_time);
                    st->exit_time = mc_time_ns();
                }
                break;
            }
        }
        if (waitpid(pid, &status, WNOHANG) > 0) {
            if (st == NULL) {
                mc_signals |= 0x8000;
            } else if (st->pid == pid) {
                mc_signals |= 0x2000;
                if (info->si_signo == SIGCHLD && info->si_code != 0x7f) {
                    st->exit_code = info->si_code;
                    st->exit_status = info->si_status;
                }
            }
        } else {
            write(2, "sig_handler\n", 12);
        }
        break;
    case SIGUSR1:
        mc_signals |= 0x8000;
        break;
    }
}

void signals_init(void)
{
    struct sigaction sa;

    signal_last = 0;
    sigfillset(&signal_wait_mask);
    sigfillset(&signal_block_mask);
    sigdelset(&signal_wait_mask, SIGINT);
    sigdelset(&signal_wait_mask, SIGTERM);
    sigdelset(&signal_wait_mask, SIGCHLD);
    sigdelset(&signal_wait_mask, SIGABRT);
    sigdelset(&signal_wait_mask, SIGUSR1);
    sigdelset(&signal_wait_mask, 21);
    sigdelset(&signal_wait_mask, SIGUSR2);
    sa.sa_mask = signal_wait_mask;
    sa.sa_handler = (void (*)(int))sig_handler;
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sa.sa_flags = SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(21, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    {
        struct sigevent event = { SIGEV_SIGNAL, { SIGUSR2 } };
        procmgr_event_notify(2, &event);
    }
    if (sigprocmask(SIG_SETMASK, &signal_block_mask, NULL) == -1) {
        mc_print(0, "sigprocmask: %s\n", strerror(errno));
        exit(-1);
    }
}

int signals_unblock(void)
{
    if (sigprocmask(SIG_SETMASK, &signal_wait_mask, NULL) == -1) {
        mc_print(0, "sigprocmask: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}
