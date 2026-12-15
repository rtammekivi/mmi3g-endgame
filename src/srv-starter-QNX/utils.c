#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/slog.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "srv-starter.h"

void utils_trace(int level, int event, const char *s)
{
    char *copy;

    if (s != NULL && *s != '\0') {
        copy = strdup(s);
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, event, copy);
        free(copy);
    } else {
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, event, "n/a");
    }
}

void utils_blockSignal(int sig, int block)
{
    sigset_t set;

    sigemptyset(&set);
    sigaddset(&set, sig);
    if (SignalProcmask(0, 0, block != 0, &set, NULL) == -1) {
        utils_error(_SLOG_ERROR, "SignalProcmask failed: %s", strerror(errno));
    }
}
