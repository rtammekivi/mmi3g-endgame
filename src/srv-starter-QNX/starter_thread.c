#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/slog.h>
#include "srv-starter.h"

extern struct starter_info *info __asm__("d_0804e5ec");

void controlProcesses(void)
{
    package_tab *pkgtab = sconfig_packageTab();
    process_tab *ptab = sconfig_processTab();
    interface_tab *itab = sconfig_interfaceTab();
    ctrl_entry *entry = sconfig_ctrlList();

    while (entry != NULL && entry->process != -1) {
        ctrl_entry *next = entry->next;

        if (entry->request == 4) {
            if (ptab->tab[entry->process].state == 0 || ptab->tab[entry->process].state == 7) {
                startProcess(&ptab->tab[entry->process]);
                if (config.verbose > 5) {
                    utils_debug("controlProcesses: %s started", ptab->tab[entry->process].name);
                }
            }
            if (ptab->tab[entry->process].state == 4) {
                pkgtab->tab[entry->package].running++;
                RemoveFromCtrlProcList(entry->process);
            }
        }
        if (entry->request == 7) {
            if (ptab->tab[entry->process].state == 1 || ptab->tab[entry->process].state == 4) {
                if (stopProcess(&ptab->tab[entry->process])) {
                    process_t *process;
                    unsigned i;

                    pkgtab->tab[entry->package].running = 0;
                    process = &ptab->tab[entry->process];
                    for (i = 0; i < process->providesCount; i++) {
                        itab->tab[process->provides[i]].state = 2;
                        itab->tab[process->provides[i]].checkState = 2;
                    }
                }
                RemoveFromCtrlProcList(entry->process);
            }
        }
        entry = next;
    }
}

static __inline__ struct timespec *checkTimeout(struct timespec *ts)
{
    struct timespec *timeout = NULL;    int interval = 0;
    int watching = 0;    interface_tab *itab = sconfig_interfaceTab();    watch_entry *entry = sconfig_watchList();

    if (itab->count != 0) {
        while (entry != NULL && entry->interface != -1) {
            interface_t *interface = &itab->tab[entry->interface];

            if (interface->checkState == 1 && interface->state != 1) {
                if ((interval == 0 && interface->checkInterval != 0) || interface->checkInterval < interval) {
                    interval = interface->checkInterval;
                }
                watching = 1;
            }
            entry = entry->next;
        }
    }
    if (interval > 0) {
        nsec2timespec(ts, interval * 1000000);
        timeout = ts;
        if (config.verbose > 5) {
            utils_debug("Interface Check Interval %d", interval);
        }
    }
    if (!watching) {
        switchNotify(0);
    }
    return timeout;
}

static __inline__ int timedWait(siginfo_t *pInfo)
{
    struct timespec ts;
    sigset_t set;
    int waitResult; int result; struct timespec *timeout; timeout = checkTimeout(&ts); result = NOTIFY_NO_CHANGE;

    if (pInfo != NULL) {
        sigemptyset(&set);
        sigaddset(&set, SIGCHLD);
        memset(pInfo, 0, sizeof(*pInfo));
        waitResult = sigtimedwait(&set, pInfo, timeout);
        if (config.verbose > 4) {
            utils_debug("timedWait: waitResult=%d,  si_signo=%d, si_code=%d", waitResult, pInfo->si_signo,
                        pInfo->si_code);
        }
        if (waitResult == SIGCHLD) {
            if (info->pid == pInfo->si_pid) {
                info->triggered = 0;
                if (config.verbose > 4) {
                    utils_debug("timedWait: observed Child interrupted, retriggered, value = %d",
                                pInfo->si_value.sival_int);
                }
                if (pInfo->si_value.sival_int != 0) {
                    result = pInfo->si_code;
                }
            } else {
                result = NOTIFY_CHILD_DEATH;
            }
        } else {
            result = NOTIFY_TIMEOUT_IF_WATCH;
            if (waitResult != -1) {
                result = pInfo->si_code;
            }
        }
    }
    return result;
}

void *starterThread(void *arg)
{
    struct sigaction act;
    siginfo_t siginfo;
    int reason;

    utils_blockSignal(SIGTERM, 1);
    utils_blockSignal(SIGCHLD, 0);
    act.sa_handler = childHandler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = SA_SIGINFO;
    sigaction(SIGCHLD, &act, NULL);
    controlPackages();
    while (info->running) {
        reason = timedWait(&siginfo);
        switch (reason) {
        case NOTIFY_PATHSPACE_CHANGED:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_PATHSPACE_CHANGED\n", reason);
            }
            controlInterfaces();
            controlProcesses();
            controlPackages();
            break;
        case NOTIFY_CHILD_DEATH:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_CHILD_DEATH\n", reason);
            }
            childInterrupted(&siginfo);
            controlPackages();
            break;
        case NOTIFY_DAEMON_DEATH:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_DAEMON_DEATH\n", reason);
            }
            childInterrupted(&siginfo);
            controlInterfaces();
            controlProcesses();
            controlPackages();
            break;
        case NOTIFY_REQUEST_PACKAGES:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_REQUEST_PACKAGES\n", reason);
            }
            controlPackages();
            controlProcesses();
            controlInterfaces();
            break;
        case NOTIFY_TIMEOUT_IF_WATCH:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_TIMEOUT_IF_WATCH\n", reason);
            }
            controlInterfaces();
            controlProcesses();
            controlPackages();
            break;
        case NOTIFY_NO_CHANGE:
            if (config.verbose > 5) {
                utils_debug("timedWait: [%d] NOTIFY_NO_CHANGE\n", reason);
            }
            break;
        default:
            utils_error(_SLOG_ERROR, "timedWait: [%d] - unkown result", reason);
            break;
        }
    }
    return NULL;
}
