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

void startmgr_init(struct starter_info *pInfo)
{
    pthread_attr_t attr;

    info = pInfo;
    info->tid = 0;
    info->pid = getpid();
    info->triggered = 0;
    info->running = 1;
    info->pathspaceNotify = 0;
    info->daemonDeathNotify = 0;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&info->tid, &attr, starterThread, info) != 0) {
        utils_error(_SLOG_CRITICAL, "pthread_create error!  ERRNO=%d: '%s'", errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
    pthread_attr_destroy(&attr);
}

int startmgr_updateInterfaces(char *states)
{
    int changed = 0;
    interface_tab *itab = sconfig_interfaceTab();
    unsigned i;

    for (i = 0; i < itab->count; i++) {
        if (itab->tab[i].state == 1) {
            if (states != NULL && states[i] != 1) {
                states[i] = 1;
                changed = 1;
            }
        } else {
            if (states != NULL && states[i] != 0) {
                states[i] = 0;
                changed = 1;
            }
        }
    }
    return changed;
}

int startmgr_interfacesAvail(char *wanted)
{
    int avail = 1;
    interface_tab *itab = sconfig_interfaceTab();
    unsigned i;

    for (i = 0; i < itab->count && avail; i++) {
        if (wanted != NULL && wanted[i] && itab->tab[i].state != 1) {
            avail = 0;
        }
    }
    return avail;
}

int startmgr_updatePackage(starter_ocb *ocb, int index)
{
    int changed = 0;
    package_tab *ptab = sconfig_packageTab();
    unsigned i;

    for (i = 0; i < ptab->count; i++) {
        if (ocb != NULL && ocb->package[index] == i) {
            if (ptab->tab[i].state == 2) {
                if (ocb->packageRunning[index] != 1) {
                    ocb->packageRunning[index] = 1;
                    changed = 1;
                }
            } else {
                if (ocb->packageRunning[index] != 0) {
                    ocb->packageRunning[index] = 0;
                    changed = 1;
                }
            }
        }
    }
    return changed;
}

int startmgr_running(void)
{
    return info->running;
}

void startmgr_shutdown(void)
{
    if (info->running) {
        info->running = 0;
        resmgr_interfaceAvail();
        utils_trace(0x30000020, 143, "SrvStarter_shutdown");
        resmgr_packageChanged(3);
    }
}

void startmgr_retrigger(int reason)
{
    if (info->triggered != reason || reason != NOTIFY_PATHSPACE_CHANGED) {
        info->triggered = reason == NOTIFY_PATHSPACE_CHANGED;
        SignalKill(0, info->pid, info->tid, SIGCHLD, reason, reason);
        if (config.verbose > 5) {
            utils_debug("Retrigger Starter Thread reason %d", reason);
        }
    } else {
        if (config.verbose > 5) {
            utils_debug("%s", "No Retrigger of Starter Thread");
        }
    }
}

int startmgr_requestPackages(int command, const int *packages, unsigned count)
{
    int failed = packages == NULL;
    package_tab *ptab = sconfig_packageTab();
    unsigned i;

    if (packages != NULL) {
        for (i = 0; i < count; i++) {
            unsigned package = packages[i];

            if (package < ptab->count) {
                switch (command) {
                case 2:
                case 3:
                    ptab->tab[package].request = command;
                    if (config.verbose > 5) {
                        utils_debug("startmgr_requestPackages: [%d] '%s' request: [%d] '%s'", package,
                                    ptab->tab[package].name, command, command == 2 ? "RUN" : "STOP");
                    }
                    break;
                default:
                    utils_error(_SLOG_CRITICAL,
                                "startmgr_requestPackages: invalid comand [%d] received for package: %d", command,
                                package);
                }
            } else {
                failed = 1;
            }
        }
        startmgr_retrigger(NOTIFY_REQUEST_PACKAGES);
    }
    return failed;
}

int startmgr_daemonDeathPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    if (config.verbose > 5) {
        utils_debug("%s", "Received daemon death Notify");
    }
    startmgr_retrigger(NOTIFY_CHILD_DEATH);
    return 0;
}

int startmgr_pathspacePulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    if (config.verbose > 5) {
        utils_debug("%s", "Received pathspace Notify");
    }
    startmgr_retrigger(NOTIFY_PATHSPACE_CHANGED);
    return 0;
}

int processInterfacesUp(int process)
{
    interface_tab *itab = sconfig_interfaceTab();
    process_tab *ptab = sconfig_processTab();
    unsigned up = 0;
    unsigned count = ptab->tab[process].providesCount;
    unsigned i;

    for (i = 0; i < count; i++) {
        up += itab->tab[ptab->tab[process].provides[i]].state == 1;
    }
    if (config.verbose > 5) {
        utils_debug("cntIF(%d) == upIF(%d) ProcState: %d (provProcess=%d)", count, up, ptab->tab[process].state,
                    process);
    }
    return count == up;
}

int stopProcess(process_t *processToStop)
{
    int stopped = 0;

    if (processToStop != NULL) {
        if (processToStop->pid != -1) {
            if (processToStop->shutdown == 1) {
                SignalKill(0, processToStop->pid, 0, SIGTERM, 0, 0);
                processToStop->state = 7;
                processToStop->startCount = 0;
                stopped = 1;
            } else if (processToStop->shutdown == 2) {
                SignalKill(0, processToStop->pid, 0, SIGKILL, 0, 0);
                processToStop->state = 7;
                processToStop->startCount = 0;
                stopped = 1;
            }
        } else {
            processToStop->state = 7;
            processToStop->startCount = 0;
            stopped = 1;
        }
        return stopped;
    }
    utils_error(_SLOG_CRITICAL, "stopProcess: processToStop pointer invalid (%p)", processToStop);
    return 0;
}

void shutdownSystem(void)
{
    unsigned i;
    process_tab *ptab = sconfig_processTab();

    status_print("shutdownSystem");
    for (i = 0; i < ptab->count; i++) {
        stopProcess(&ptab->tab[i]);
    }
    startmgr_shutdown();
}

void doAction(action_t *action)
{
    if (action != NULL) {
        switch (action->action) {
        case 0:
            if (config.verbose > 4) {
                utils_debug("%s", "doAction: ACTION_NO_ACTION");
            }
            break;
        case 1:
            if (config.verbose > 4) {
                utils_debug("doAction: ACTION_CHANGE_WORKING_DIR to: %s", action->param);
            }
            utils_chdir(action->param);
            break;
        case 2:
            if (config.verbose > 4) {
                utils_debug("doAction: ACTION_REDIRECT_STDIO to: %s", action->param);
            }
            utils_redirectStdio(action->param);
            break;
        case 3:
            if (config.verbose > 4) {
                utils_debug("%s", "doAction: ACTION_GOTO_BACKGROUND");
            }
            utils_daemonize();
            break;
        default:
            utils_error(_SLOG_CRITICAL, "Invalid action");
            exit(EXIT_FAILURE);
        }
    }
}

void switchDaemonDeathNotify(int on)
{
    if (config.verbose > 5) {
        utils_debug("switchDaemonDeathNotify %d", on != 0);
    }
    if (info->daemonDeathNotify != on) {
        if (procmgr_event_notify(on ? PROCMGR_EVENT_DAEMON_DEATH : 0, &info->resmgr.deathEvent) != 0) {
            utils_error(_SLOG_CRITICAL, "Daemon Death Notify failed! ERRNO=%d: '%s'", errno, strerror(errno));
            exit(EXIT_FAILURE);
        }
        info->daemonDeathNotify = on;
    }
}

void switchPathspaceNotify(int on)
{
    if (config.verbose > 5) {
        utils_debug("switchPathspaceNotify %d", on != 0);
    }
    if (info->pathspaceNotify != on) {
        if (procmgr_event_notify(on ? PROCMGR_EVENT_PATHSPACE : 0, &info->resmgr.pathspaceEvent) < 0) {
            utils_error(_SLOG_CRITICAL, "Namespace Notify failed! ERRNO=%d: '%s'", errno, strerror(errno));
            exit(EXIT_FAILURE);
        }
        info->pathspaceNotify = on;
    }
}

void switchNotify(int pathspace)
{
    if (config.observe) {
        if (pathspace) {
            switchDaemonDeathNotify(pathspace == 0);
            switchPathspaceNotify(pathspace == 1);
        } else {
            switchPathspaceNotify(0);
            switchDaemonDeathNotify(1);
        }
    } else {
        switchPathspaceNotify(pathspace);
    }
}

void childHandler(int sig)
{
}

int AddIFtoWatchlist(int interface, int process)
{
    interface_tab *itab = sconfig_interfaceTab();
    int found;
    unsigned n;
    watch_entry *entry;
    watch_entry *list = sconfig_watchList();

    found = 0;
    entry = list;

    while (entry != NULL && entry->interface != -1 && !found) {
        if (entry->interface == interface) {
            found = 1;
        }
        entry = entry->next;
    }
    if (entry != NULL && !found) {
        entry->interface = interface;
        entry->process = process;
        entry->lastCheck = 0;
        itab->tab[interface].checkState = 1;
        if (config.verbose > 5) {
            utils_debug("AddIFtoWatchlist: Add IF: %d sucessfully to list", interface);
        }
        n = sconfig_incWatchCount();
        if (config.verbose > 5) {
            utils_debug("AddIFtoWatchlist: increase number of watch entries to %d", n);
        }
        return 1;
    }
    if (config.verbose > 2) {
        utils_debug("AddIFtoWatchlist: IF %d already existing in IFwatchList", interface);
    }
    return 0;
}

void AddToCtrlProcList(int process, int package, int request)
{
    unsigned n = 0;
    int found = 0;
    ctrl_entry *entry = sconfig_ctrlList();
    unsigned maxEntries = sconfig_processCount();

    while (entry != NULL && entry->process != -1 && !found) {
        if (entry->process == process) {
            found = 1;
            if (entry->request != request) {
                if (config.verbose > 2) {
                    utils_debug("AddToCtrlProcList: proc: %d, requested state changed from %d to: %d", process,
                                entry->request, request);
                }
                entry->request = request;
            }
        }
        entry = entry->next;
        n++;
    }
    if (maxEntries < n) {
        utils_error(_SLOG_CRITICAL, "AddToCtrlProcList: list overflow: maxEntries < n ! (%d < %d)", maxEntries, n);
        exit(EXIT_FAILURE);
    }
    if (entry != NULL && !found) {
        entry->process = process;
        entry->request = request;
        entry->package = package;
        if (config.verbose > 5) {
            utils_debug("AddToCtrlProcList: Add proc: %d, request state %d add to list", process, request);
        }
        n = sconfig_incCtrlCount();
        if (config.verbose > 5) {
            utils_debug("AddToCtrlProcList: increase number of watch entries to %d", n);
        }
    }
}

static __inline__ int requirementsRunning(package_tab *ptab, int package)
{
    int running = 1;
    int i;

    for (i = 0; ptab->tab[package].requires[i] != -1 && running; i++) {
        running = ptab->tab[ptab->tab[package].requires[i]].state == 2;
    }
    return running;
}

void controlPackages(void)
{
    unsigned i;
    package_tab *ptab = sconfig_packageTab();

    for (i = 0; i < ptab->count; i++) {
        if (ptab->tab[i].state != ptab->tab[i].request) {
            if (ptab->tab[i].request == 2) {
                if (ptab->tab[i].state == 0 || ptab->tab[i].state == 3) {
                    int running;

                    if (config.verbose > 4) {
                        utils_debug("controlPackages: Package '%s': check req. IFs now!", ptab->tab[i].name);
                    }
                    running = requirementsRunning(ptab, i);
                    if (running) {
                        int j;

                        utils_trace(0x30000020, 120, ptab->tab[i].name);
                        if (config.verbose > 4) {
                            utils_debug("controlPackages: Package '%s' request state: running ", ptab->tab[i].name);
                        }
                        if (config.verbose > 4) {
                            utils_debug("controlPackages: Package '%s': do entry action", ptab->tab[i].name);
                        }
                        doAction(&ptab->tab[i].entry);
                        for (j = 0; ptab->tab[i].processes[j] != -1; j++) {
                            AddToCtrlProcList(ptab->tab[i].processes[j], i, 4);
                        }
                        ptab->tab[i].state = 1;
                        resmgr_packageChanged(1);
                        if (config.verbose > 2) {
                            utils_debug("controlPackages: Package %s started\n", ptab->tab[i].name);
                        }
                        utils_trace(0x30000020, 117, ptab->tab[i].name);
                    }
                }
                if (ptab->tab[i].state == 1 && ptab->tab[i].running == ptab->tab[i].processCount) {
                    doAction(&ptab->tab[i].exit);
                    ptab->tab[i].state = 2;
                    resmgr_packageChanged(2);
                    if (config.verbose > 2) {
                        utils_debug("controlPackages: Package %s running\n", ptab->tab[i].name);
                    }
                    utils_trace(0x30000020, 118, ptab->tab[i].name);
                }
            }
            if (ptab->tab[i].request == 3) {
                if (ptab->tab[i].state == 1 || ptab->tab[i].state == 2) {
                    int j;

                    utils_trace(0x30000020, 121, ptab->tab[i].name);
                    for (j = 0; ptab->tab[i].processes[j] != -1; j++) {
                        AddToCtrlProcList(ptab->tab[i].processes[j], i, 7);
                    }
                    ptab->tab[i].state = 3;
                    resmgr_packageChanged(3);
                    if (config.verbose > 2) {
                        utils_debug("Package %s stopped", ptab->tab[i].name);
                    }
                    utils_trace(0x30000020, 119, ptab->tab[i].name);
                }
            }
        }
    }
}

void RemoveFromCtrlProcList(int process)
{
    ctrl_entry *list = sconfig_ctrlList();
    ctrl_entry *freeList = sconfig_ctrlFree();
    ctrl_entry *entry = list;
    ctrl_entry *prev = list;
    int found = 0;
    unsigned n;

    while (entry != NULL && entry->process != -1 && !found) {
        if (entry->process == process) {
            found = 1;
            entry->process = -1;
            entry->package = -1;
            entry->request = 10;
            if (entry == list) {
                sconfig_setCtrlList(entry->next);
            } else {
                prev->next = entry->next;
            }
            entry->next = freeList->next;
            freeList->next = entry;
            freeList = entry;
            sconfig_setCtrlFree(freeList);
            if (config.verbose > 5) {
                utils_debug("RemoveFromCtrlProcList: removed proc: %d sucessfully from list", process);
            }
            n = sconfig_decCtrlCount();
            if (config.verbose > 5) {
                utils_debug("RemoveFromCtrlProcList: decrease number of watch entries to %d", n);
            }
        }
        prev = entry;
        entry = entry->next;
    }
    if (!found) {
        utils_error(_SLOG_CRITICAL, "RemoveFromCtrlProcList: process %d not found in list", process);
    }
}

void removeIFfromWatch(unsigned count)
{
    int found = 0;
    watch_entry *list;
    watch_entry *freeList;
    watch_entry *prev;
    watch_entry *entry;
    unsigned i;
    unsigned n;

    for (i = 0; i < count; i++) {
        list = sconfig_watchList();
        entry = list;
        prev = list;
        freeList = sconfig_watchFree();
        while (entry != NULL && entry->interface != -1 && !found) {
            if (entry->interface == -2) {
                found = 1;
                entry->interface = -1;
                entry->process = -1;
                entry->lastCheck = 0;
                if (entry == list) {
                    sconfig_setWatchList(entry->next);
                } else {
                    prev->next = entry->next;
                }
                entry->next = freeList->next;
                freeList->next = entry;
                freeList = entry;
                sconfig_setWatchFree(freeList);
                if (config.verbose > 5) {
                    utils_debug("%s", "removeIFfromWatch: removed IF sucessfully from list");
                }
                n = sconfig_decWatchCount();
                if (config.verbose > 5) {
                    utils_debug("removeIFfromWatch: decrease number of IF entries to %d", n);
                }
            }
            prev = entry;
            entry = entry->next;
        }
    }
    if (!found) {
        utils_error(_SLOG_CRITICAL, "removeIFfromWatch: IF not found in list");
    }
}

void controlInterfaces(void)
{
    unsigned count = 0;
    interface_tab *itab = sconfig_interfaceTab();
    process_tab *ptab = sconfig_processTab();
    watch_entry *entry = sconfig_watchList();

    while (entry != NULL && entry->interface != -1 && count == 0) {
        int interface = entry->interface;

        if (utils_fileExists(itab->tab[interface].name)) {
            int process;

            entry->interface = -2;
            count++;
            itab->tab[interface].state = 1;
            resmgr_interfaceAvail();
            if (config.verbose > 2) {
                utils_debug("%s available\n", itab->tab[interface].name);
            }
            utils_trace(0x30000020, 114, itab->tab[interface].name);
            process = itab->tab[interface].process;
            if (ptab->tab[process].state == 1 || ptab->tab[process].state == 2) {
                if (ptab->tab[process].providesCount == 0) {
                    utils_error(_SLOG_ERROR, "controlInterfaces: number of interfaces to be checked is 0 !!\n");
                }
                if (ptab->tab[process].providesCount == 1) {
                    ptab->tab[process].state = 4;
                    if (config.verbose > 2) {
                        utils_debug("controlInterfaces: Process %s running", ptab->tab[process].name);
                    }
                    utils_trace(0x30000020, 124, ptab->tab[process].name);
                } else if (processInterfacesUp(process)) {
                    ptab->tab[process].state = 4;
                    if (config.verbose > 2) {
                        utils_debug("controlInterfaces: Process %s running", ptab->tab[process].name);
                    }
                    utils_trace(0x30000020, 124, ptab->tab[process].name);
                }
            }
        }
        entry = entry->next;
    }
    if (count != 0) {
        removeIFfromWatch(count);
    }
}

void destroyEnvironment(char **env)
{
    char **p;

    if (env != NULL) {
        for (p = env; *p != NULL; p++) {
            if (config.verbose > 5) {
                utils_debug("destroyEnvironment: delete '%s' ", *p);
            }
            free(*p);
        }
        free(env);
    }
}

char **generateEnvironment(process_t *process, char **current)
{
    char buf[512];
    char **dst;
    environment_tab *etab = sconfig_environmentTab();
    char **src = environ;
    char **env;
    unsigned environCount = 0;
    unsigned count;
    unsigned i;
    size_t size;

    if (process == NULL) {
        return NULL;
    }
    while (*src != NULL) {
        environCount++;
        src++;
    }
    count = process->environmentCount;
    size = (environCount + count) * sizeof(char *) + sizeof(char *);
    dst = malloc(size);
    if (dst == NULL) {
        utils_error(_SLOG_CRITICAL,
                    "generateEnvironment: not able to allocate %d bytes of memory for generateEnvironment!", size);
    } else if (config.verbose > 5) {
        utils_debug("generateEnvironment: successfully allocated %d bytes of memory for generateEnvironment!", size);
    }
    env = dst;
    if (dst != NULL && env != NULL) {
        src = environ;
        for (i = 0; i < environCount; i++) {
            *dst = strdup(*src);
            if (config.verbose > 4) {
                utils_debug("generateEnvironment: environ copied: %s ", *dst);
            }
            dst++;
            src++;
        }
        for (i = 0; i < count; i++) {
            int found = 0;
            environment_t *entry = &etab->tab[process->environment[i]];
            unsigned j;

            for (j = 0; j < environCount; j++) {
                char *label = strtok(strdup(env[j]), "=");

                if (label != NULL) {
                    if (config.verbose > 5) {
                        utils_debug("generateEnvironment: verfify label '%s' with envirnoment '%s'", entry->label,
                                    label);
                    }
                    if (strcmp(label, entry->label) == 0) {
                        if (config.verbose > 5) {
                            utils_debug("generateEnvironment: label '%s' found in current environment '%s' - value "
                                        "will be added",
                                        entry->label, env[j]);
                        }
                        found = 1;
                        snprintf(buf, sizeof(buf), "%s=%s", entry->label, entry->value);
                        if (config.verbose > 5) {
                            utils_debug("generateEnvironment: substitute value '%s' as new value of label '%s'",
                                        entry->value, entry->label);
                        }
                        free(env[j]);
                        env[j] = strdup(buf);
                        if (config.verbose > 4) {
                            utils_debug("generateEnvironment: label '%s' updated to: '%s'", entry->label, env[j]);
                        }
                    }
                } else {
                    utils_error(_SLOG_CRITICAL, "Syntax error parsing environment! System env: '%s'", env[j]);
                }
                free(label);
            }
            if (!found) {
                snprintf(buf, sizeof(buf), "%s=%s", entry->label, entry->value);
                *dst = strdup(buf);
                if (config.verbose > 4) {
                    utils_debug("generateEnvironment: environ added:  %s ", *dst);
                }
                dst++;
            }
        }
        *dst = NULL;
        return env;
    }
    return NULL;
}

int startProcess(process_t *process)
{
    char **env = NULL;
    interface_tab *itab = sconfig_interfaceTab();
    int avail = 1;
    int i;

    if (process != NULL) {
        for (i = 0; process->requires[i] != -1 && avail; i++) {
            avail = itab->tab[process->requires[i]].state == 1;
        }
        if (avail && process != NULL && process->pid == -1 && process->state != 3) {
            int silent;
            int background;
            int detached;

            silent = 0;
            if (process->startParam == 1 || process->startParam == 3 || process->startParam == 5 ||
                process->startParam == 7) {
                silent = 1;
            }
            background = process->startParam == 0 || process->startParam == 1 || process->startParam == 6 ||
                         process->startParam == 7;
            detached = process->startParam == 6 || process->startParam == 7;
            if (process->environmentCount != 0) {
                env = generateEnvironment(process, env);
            }
            if (process->providesCount != 0) {
                switchNotify(1);
            }
            process->startCount++;
            process->pid =
                utils_spawnProcess(process->name, process->startCount == 1 ? process->args : process->resArgs, env,
                                   process->prio, silent, background, detached);
            if (env != NULL) {
                destroyEnvironment(env);
            }
            if (process->pid != -1) {
                if (process->provides[0] != -1) {
                    process->state = process->startCount == 1 ? 1 : 2;
                    utils_trace(0x30000020, process->state == 1 ? 112 : 122, process->name);
                    for (i = 0; process->provides[i] != -1; i++) {
                        int interface = process->provides[i];

                        if (config.verbose > 5) {
                            __asm__ ("" : : "r" (i * 4));
                            utils_debug("startProcess: Process(%d) %s which provides interface '%s' is %s now",
                                        process->number, process->name, itab->tab[interface].name,
                                        process->state == 1 ? "STARTING" : "RESTARTING");
                        }
                        AddIFtoWatchlist(interface, process->number);
                        itab->tab[interface].process = process->number;
                        if (itab->tab[interface].checkInterval == 0) {
                            switchNotify(1);
                            __asm__ ("");
                        }
                        itab->tab[interface].checkState = 1;
                        utils_trace(0x30000020, 123, itab->tab[interface].name);
                    }
                } else {
                    process->state = 4;
                    utils_trace(0x30000020, 124, process->name);
                    if (config.verbose > 2) {
                        utils_debug("startProcess: Process %s running", process->name);
                    }
                }
            } else {
                process->state = 3;
            }
            return process->pid != -1;
        }
    }
    return 0;
}

static __inline__ int isDaemon(unsigned startParam)
{
    return startParam >= 4 && startParam <= 7;
}

void terminateProcess(process_t *process, int exitCode)
{
    int restart = 0;
    int i;

    if (process == NULL) {
        return;
    }
    process->pid = -1;
    if (process->state != 7) {
        if (process->onTerminate == 1) {
            controlInterfaces();
        } else {
            process->state = exitCode == 0 ? 5 : 6;
            switch (process->onTerminate) {
            case 0:
                process->state = 9;
                break;
            case 2:
                restart = exitCode == 0;
                if (config.verbose > 1) {
                    utils_debug("process '%s' should 'Restart no error': restart=%s", process->name,
                                restart ? "TRUE" : "FALSE");
                }
                break;
            case 3:
                restart = exitCode != 0;
                if (config.verbose > 1) {
                    utils_debug("process '%s' should 'Restart on error': restart=%s", process->name,
                                restart ? "TRUE" : "FALSE");
                }
                break;
            case 4:
                restart = 1;
                if (config.verbose > 1) {
                    utils_debug("process '%s' should 'Restart always': restart=%s", process->name,
                                restart ? "TRUE" : "FALSE");
                }
                break;
            case 5:
                if (config.verbose != 0) {
                    utils_debug("Shut down System cause of terminated %s", process->name);
                }
                printf("Shut down System cause of terminated %s", process->name);
                shutdownSystem();
                break;
            default:
                utils_error(_SLOG_CRITICAL, "Invalid terminate action");
                exit(EXIT_FAILURE);
            }
        }
    }
    if (process->provides[0] != -1 && process->onTerminate != 1) {
        interface_tab *itab = sconfig_interfaceTab();

        for (i = 0; process->provides[i] != -1; i++) {
            itab->tab[process->provides[i]].state = 2;
            itab->tab[process->provides[i]].checkState = 2;
            utils_trace(0x30000020, 115, itab->tab[process->provides[i]].name);
        }
        resmgr_interfaceAvail();
    }
    if (restart) {
        if (sconfig_restartMax() > process->startCount) {
            startProcess(process);
            if (config.verbose > 1) {
                utils_debug("Restart terminated %s", process->name);
            }
        } else {
            if (config.verbose != 0) {
                utils_debug("Shut down System cause of %d restarts of %s\n", sconfig_restartMax(), process->name);
            }
            printf("Shut down System cause of %d restarts of %s\n", sconfig_restartMax(), process->name);
            shutdownSystem();
        }
    }
}

void childInterrupted(siginfo_t *pInfo)
{
    int found = 0;
    char path[1024];
    unsigned i;
    int pid;

    if (pInfo != NULL) {
        pid = pInfo->si_pid;
        if (info->pid == pid) {
            info->triggered = 0;
            if (config.verbose > 4) {
                utils_debug("Observed Child interrupted, retriggered, value = %d", pInfo->si_value.sival_int);
            }
            if (pInfo->si_value.sival_int != 0) {
                process_tab *ptab = sconfig_processTab();

                for (i = 0; i < ptab->count; i++) {
                    process_t *process = &ptab->tab[i];

                    if (process->pid != -1 && isDaemon(process->startParam)) {
                        sprintf(path, "/proc/%d", process->pid);
                        if (!utils_fileExists(path)) {
                            terminateProcess(&ptab->tab[i], -1);
                            if (config.verbose > 4) {
                                utils_debug("Daemon %s terminated", process->name);
                            }
                            utils_trace(0x30000020, 113, process->name);
                        }
                    }
                }
            }
        } else {
            process_tab *ptab = sconfig_processTab();

            for (i = 0; i < ptab->count && !found; i++) {
                process_t *process = &ptab->tab[i];

                if (process->pid == pid) {
                    int code;

                    found = 1;
                    code = utils_joinProcess(pid);
                    if (config.verbose > 4) {
                        utils_debug("%s terminated with code %d. Process state is now: %d\n", process->name, code,
                                    process->state);
                    }
                    terminateProcess(&ptab->tab[i], code);
                    utils_trace(0x30000020, 113, process->name);
                }
            }
            if (!found) {
                if (config.verbose > 5) {
                    utils_debug("%s", "Child went into daemon mode");
                }
            }
        }
    }
}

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
    struct timespec *timeout = NULL;
    int interval = 0;
    int watching = 0;
    interface_tab *itab = sconfig_interfaceTab();
    watch_entry *entry = sconfig_watchList();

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
    int waitResult;
    int result;
    struct timespec *timeout;
    timeout = checkTimeout(&ts);
    result = NOTIFY_NO_CHANGE;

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
