#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/slog.h>
#include "hddmgr.h"

int hddMgrConfigure(int argc, char *argv[]) __asm__("FUN_08050444");
int hddMgrAttach(void) __asm__("FUN_080438a8");
int hddMgrRun(void *signals) __asm__("FUN_080448a4");

int hddMgrDaemon = 1;
int hddMgrEnable = 11;
int hddMgrTraceLevel = 0;
unsigned char hddMgrVerbosity = 5;
static int hddMgrSignals[] = { SIGTERM, SIGINT, SIGQUIT, SIGABRT, SIGSEGV, SIGALRM, SIGCHLD, 0 };
int hddMgrOpenCount = 0;

int main(int argc, char *argv[])
{
    int ret = 1;
    const char *how;

    hddMgrLogWarning(0, "Starting srv-hddmgr [ver. %u.%u.%u]. pid: %u", 1, 0, 24, getpid());
    loadTimestamp();
    if (hddMgrInit() == 0 && hddMgrConfigure(argc, argv) == 0 && hddMgrAttach() == 0 &&
        (ret = hddMgrRun(hddMgrSignals)) != 1)
        how = "normally";
    else
        how = "ABNORMALLY";
    hddMgrLogError(0, "srv-hddmgr terminated %s , pid: %u.", how, getpid());
    return ret;
}

void hddMgrEndProcess(int status)
{
    slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=%x", getpid());
    exit(status);
}

