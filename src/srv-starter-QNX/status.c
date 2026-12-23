#include <stdio.h>
#include <string.h>
#include "srv-starter.h"

#define STATUS_SIZE 0x10000
#define STATUS_LINE 0x400
#define PRINT(dst, args...)                                                                                            \
    do {                                                                                                               \
        char *pos = dst + (len > STATUS_SIZE - STATUS_LINE ? STATUS_SIZE - STATUS_LINE : len);                         \
        len += sprintf(pos, args);                                                                                     \
    } while (0)
#define ADD(args...) PRINT(out, args)

const char *processStates[] = {
    "IDLE", "STARTING", "RESTARTING", "STARTED_ERROR", "RUN", "TERMINATED_NORMAL", "TERMINATED_ERROR", "STOP",
    "SHUTDOWN", "DONE", "INVALID"
};
const char *interfaceStates[] = { "IDLE", "AVAIL", "NOT_AVAIL", "INVALID" };
const char *packageStates[] = { "IDLE", "STARTING", "RUN", "STOP", "INVALID" };
const char *actions[] = { "NONE", "CHANGE WORKING DIRECTORY to", "REDIRECT STDIO to", "GOTO BACKGROUND" };
const char *shutdownModes[] = { "IGNORE (let run)", "send SIGTERM", "send SIGKILL" };
const char *terminateModes[] = {
    "IGNORE (don't restart)", "IGNORE (keep interfaces)", "RESTART WHEN NO ERROR", "RESTART ON ERROR", "RESTART ALWAYS",
    "SHUTDOWN SYSTEM"
};
const char *processTypes[] = {
    "BACKGROUND", "BACKGROUND (silent)", "FOREGROUND", "FOREGROUND (silent)", "DAEMON MODE", "DAEMON MODE (silent)",
    "DETACHED DAEMON MODE", "DETACHED DAEMON MODE (silent)"
};

void status_create(char *buf, int package)
{
    unsigned i;
    unsigned packageCount = sconfig_packageCount();
    unsigned processCount = sconfig_processCount();
    unsigned interfaceCount = sconfig_interfaceCount();
    unsigned environmentCount = sconfig_environmentCount();
    unsigned watchCount = sconfig_watchCount();
    package_tab *packages = sconfig_packageTab();
    process_tab *processes = sconfig_processTab();
    interface_tab *interfaces = sconfig_interfaceTab();
    environment_tab *environments = sconfig_environmentTab();
    watch_entry *watch = sconfig_watchList();
    int len = 0;
    char *out = buf;
    ctrl_entry *ctrl = sconfig_ctrlList();
    unsigned first;
    unsigned last;
    int j;
    int k;
    int m;
    int n;
    int proc;

    if (buf != NULL) {
        buf[0] = '\0';
        if (package == -1) {
            PRINT(buf, "\nSRV-STARTER - Process launch manager (version core %d.%d.%d)\n", 1, 2, 250);
            if (config.verbose) {
                ADD("%s\n", sconfig_version());
                ADD("XML Configuration ID:     0x%X\n", sconfig_configId());
                ADD("Max ProcessRestart count: %d\n", sconfig_restartMax());
                ADD("Process count:     %d\n", sconfig_processCount());
                ADD("Interface count:   %d\n", sconfig_interfaceCount());
                ADD("Package count:     %d\n", sconfig_packageCount());
                ADD("Environment count: %d\n", sconfig_environmentCount());
            }
        }
        if (package == -1) {
            last = packages->count;
            first = 0;
        } else {
            last = package + 1;
            first = package;
        }
        if (config.verbose) {
            ADD("\n\n### Detail information begin ###");
            for (i = first; i < last; i++) {
                ADD("\n************** PACKAGE #%d **************\n", i);
                ADD("Package Name:       %s\n", packages->tab[i].name);
                ADD("Package State:      %s\n", packageStates[packages->tab[i].state]);
                ADD("Requested State:    %s\n", packageStates[packages->tab[i].request]);
                ADD("Entry Action:       %s %s\n", actions[packages->tab[i].entry.action],
                    packages->tab[i].entry.param);
                ADD("Exit Action:        %s %s\n", actions[packages->tab[i].exit.action], packages->tab[i].exit.param);
                j = 0;
                ADD("Requires Package:   ");
                if (packages->tab[i].requiresCount != 0) {
                    for (; packages->tab[i].requires[j] != -1; j++) {
                        n = packages->tab[i].requires[j];
                        ADD("[%d] %s; ", n, packages->tab[n].name);
                    }
                    ADD("\n");
                } else {
                    ADD("NONE\n");
                }
                for (j = 0; packages->tab[i].processes[j] != -1; j++) {
                    proc = packages->tab[i].processes[j];
                    ADD("\nProcess:            %s\n", processes->tab[proc].name);
                    ADD("Start arguments:    \"%s\"\n", processes->tab[proc].args);
                    ADD("Restart arguments:  \"%s\"\n", processes->tab[proc].resArgs);
                    ADD("Start priority:     %u\n", processes->tab[proc].prio ? processes->tab[proc].prio : 10);
                    ADD("Process state:      %s\n", processStates[processes->tab[proc].state]);
                    ADD("Start count:        %d\n", processes->tab[proc].startCount);
                    ADD("PID:                %d\n", processes->tab[proc].pid);
                    ADD("Process type        %s\n", processTypes[processes->tab[proc].startParam]);
                    ADD("On termination:     %s\n", terminateModes[processes->tab[proc].onTerminate]);
                    ADD("On shutdown:        %s\n", shutdownModes[processes->tab[proc].shutdown]);
                    for (k = 0; processes->tab[proc].environment[k] != -1; k++) {
                        m = processes->tab[proc].environment[k];
                        ADD("Environment:        [%d] '%s': %s = %s\n", m, environments->tab[m].name,
                            environments->tab[m].label, environments->tab[m].value);
                    }
                    for (k = 0; processes->tab[proc].requires[k] != -1; k++) {
                        int m = processes->tab[proc].requires[k];
                        ADD("Requiered Interface: [%d] %s is %s; poll interval = %dms\n", m, interfaces->tab[m].name,
                            interfaceStates[interfaces->tab[m].state], interfaces->tab[m].checkInterval);
                    }
                    for (k = 0; processes->tab[proc].provides[k] != -1; k++) {
                        int m = processes->tab[proc].provides[k];
                        ADD("Supplied Interface: [%d] %s is %s; poll interval = %dms; estUptime: %dms\n", m,
                            interfaces->tab[m].name, interfaceStates[interfaces->tab[m].state],
                            interfaces->tab[m].checkInterval, interfaces->tab[m].restarts);
                    }
                }
            }
            ADD("### Detail information end ###\n\n");
        }
        ADD("\n### Overview packages ###\n");
        for (i = 0; i < packageCount; i++) {
            ADD("Package [%02d]: %s '%s'\n", i, packageStates[packages->tab[i].state], packages->tab[i].name);
        }
        ADD("\n### Overview processes ###\n");
        for (i = 0; i < processCount; i++) {
            ADD("Process [%02d]: %s '%s'\n", i, processStates[processes->tab[i].state], processes->tab[i].name);
        }
        ADD("\n### Overview interfaces ###\n");
        for (i = 0; i < interfaceCount; i++) {
            ADD("Interface [%02d]: %s '%s'\n", i, interfaceStates[interfaces->tab[i].state], interfaces->tab[i].name);
        }
        ADD("\n### Overview environment ###\n");
        for (i = 0; i < environmentCount; i++) {
            ADD("Environment [%02d]: '%s%s'\n", i, environments->tab[i].label, environments->tab[i].value);
        }
        if (config.verbose > 1) {
            i = 0;
            ADD("\n### Overview IFwatchList ###\n");
            ADD("root: %p\n", watch);
            for (; watch != NULL; watch = watch->next) {
                ADD("pos [%d]: 0x%p; next: 0x%p; %s: IF: %d '%s'\n", i, watch, watch->next,
                    i + 1 <= watchCount ? "valid" : "not valid", watch->interface,
                    watch->interface == -1 ? "INVALID_INTERFACE" : interfaces->tab[watch->interface].name);
                i++;
            }
            ADD("top: %p\n", sconfig_watchFree());
            ADD("\n### Overview ProcCtrlList ###\n");
            ADD("root: %p\n", ctrl);
            for (i = 0; ctrl != NULL; ctrl = ctrl->next) {
                ADD("pos [%d]: 0x%p, pNext: 0x%p; Proc: %d '%s', reqState: %s, notifyPack: %s\n", i, ctrl, ctrl->next,
                    ctrl->process, ctrl->process == -1 ? "INVALID_PROCESS" : processes->tab[ctrl->process].name,
                    ctrl->request == 10 ? "PROCESS_REQUEST_INVALID" : processStates[ctrl->request],
                    ctrl->package == -1 ? "INVALID_PACKAGE" : packages->tab[ctrl->package].name);
                i++;
            }
            ADD("top: %p\n", sconfig_ctrlFree());
        }
        ADD("\n");
    }
}

void status_print(const char *requester)
{
    char buf[STATUS_SIZE];

    status_create(buf, -1);
    if (config.status) {
        printf("\n%s\n*#*#*# SrvStarter: final status print requested by: %s *#*#*#\n\n", buf, requester);
    } else if (config.verbose > 1) {
        utils_debug("\n%s\n*#*#*# SrvStarter: final status print requested by: %s *#*#*#\n", buf, requester);
    }
}
