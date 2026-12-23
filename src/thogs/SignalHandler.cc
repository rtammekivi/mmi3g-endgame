/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-builtin -fcheck-new */
/* asmtree-syms: _ZN13SignalHandlerC2Ev=0x08042afc _ZN13SignalHandlerC1Ev=0x08042b68 _ZN13SignalHandlerD2Ev=0x08042bd4 _ZN13SignalHandlerD1Ev=0x08042bf0 _ZN13SignalHandler6caughtEiP9_siginfo_tPv=0x08042c0c _ZN13SignalHandler6caughtEiP7siginfoPv=0x08042c0c */
#include <stdio.h>
#include "SignalHandler.h"

SignalHandler::SignalHandler()
{
    struct sigaction action;

    sigemptyset(&action.sa_mask);
    action.sa_flags = SA_SIGINFO;
    action.sa_sigaction = caught;
    sigaction(SIGHUP, &action, NULL);
    sigaction(SIGILL, &action, NULL);
    sigaction(SIGFPE, &action, NULL);
    sigaction(SIGBUS, &action, NULL);
    sigaction(SIGSEGV, &action, NULL);
    sigaction(SIGUSR1, &action, NULL);
    sigaction(SIGUSR2, &action, NULL);
}

SignalHandler::~SignalHandler()
{
    printf("thogs: exit\n");
}

void SignalHandler::caught(int signo, siginfo_t *info, void *other)
{
    printf("thogs: Caught signal \"%d\" from pid %d\n", signo, info->si_pid);
}
