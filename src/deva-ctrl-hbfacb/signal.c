#include <stdlib.h>
#include <sys/slog.h>
#include "hbfacb.h"
#include "hbslog.h"

void signalHandler(int sig)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", sig);
    endProcess(0);
}

void endProcess(int status)
{
    hbSlogProcessTerminate();
    exit(status);
}
