#include <stdlib.h>
#include <signal.h>
#include <inttypes.h>
#include <sys/neutrino.h>
#include "trace.h"
#include "options.h"
#include "stats.h"
#include "hal.h"
#include "channel.h"
#include "handler.h"

#define NOW() ((unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT))

typedef struct signal_name {
    int id;
    const char *name;
} signal_name_t;

extern signal_name_t signals[] __asm__("d_08051d5c");

int statisticsInit(unsigned startTime) __asm__("FUN_0804b720");
void statisticsTrace(void) __asm__("FUN_0804bb80");
void ipcExit(int status) __asm__("FUN_08047080");
void ipcSignal(int id) __asm__("FUN_08047680");
int main(int argc, char **argv) __asm__("FUN_080471a0");

void ipcExit(int status)
{
    handlerExit();
    channelDestroy();
    statisticsTrace();
    TRACE_INFO("dev-ipc: Exit (%s)", status == 0 ? "SUCCESS" : "FAILURE");
    traceDestroy(trace);
    exit(status);
}

int main(int argc, char **argv)
{
    unsigned start = NOW();
    unsigned i;

    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        perror("dev-ipc: Can't set I/O privileges\n");
        return 0;
    }
    optionsInit();
    optionsParse(argc, argv);
    trace = traceCreate(0x4e22, optionsGet()->instance * 10 + 1000, optionsGet()->print);
    if (trace == NULL) {
        perror("dev-ipc: Can't create trace instance\n");
        exit(1);
    }
    traceSetLevel(trace, optionsGet()->level);
    optionsPrint();
    if (!statisticsInit(start))
        exit(1);
    for (i = 0; signals[i].id != 0; i++) {
        if (signal(signals[i].id, SIG_IGN) == SIG_ERR)
            TRACE_ERROR("dev-ipc: Can't set signal handler %s", signals[i].name);
    }
    for (i = 0; signals[i].id != 0; i++) {
        if (signal(signals[i].id, ipcSignal) == SIG_ERR)
            TRACE_ERROR("dev-ipc: Can't set signal handler %s", signals[i].name);
    }
    if (!halInit()) {
        TRACE_ERROR("dev-ipc: Can't initialize hardware");
        exit(1);
    }
    if (!channelCreate()) {
        TRACE_ERROR("dev-ipc: Can't initialize resource manager");
        channelDestroy();
        exit(1);
    }
    if (!handlerInit()) {
        TRACE_ERROR("dev-ipc: Can't initialize handler threads");
        ipcExit(1);
    }
    stats.attachTime = NOW() - stats.startTime;
    if (!resmgrRun())
        ipcExit(1);
    ipcExit(0);
    return 0;
}

void ipcSignal(int id)
{
    const char *name = "?";
    unsigned i;

    for (i = 0; signals[i].id != 0; i++) {
        if (signals[i].id == id)
            name = signals[i].name;
    }
    TRACE_WARNING("dev-ipc: Got hit with signal %d (%s)", id, name);
    if (id == SIGBUS || id == SIGSEGV) {
        if (signal(id, SIG_DFL) == SIG_ERR)
            TRACE_ERROR("dev-ipc: Can't disable signal handler %s to get a dump", name);
        handlerExit();
    } else {
        if (id == SIGALRM)
            ipcExit(0);
        else
            ipcExit(0);
    }
}

