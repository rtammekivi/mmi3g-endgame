/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-builtin -fcheck-new */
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
