#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "dev-nvram.h"
#include "hblog.h"

int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

void terminate(int status)
{
    nvram_t *nvram;

    for (nvram = nvram_list; nvram != NULL; nvram = nvram->next) {
        TRACE_DEBUG("unlink '%s'", nvram->path);
        if (unlink(nvram->path) != 0)
            TRACE_ERROR("unlink %s failed: %s", nvram->path, strerror(errno));
    }
    hb_process_terminated();
    exit(status);
}

void signal_handler(int signo)
{
    TRACE_INFO("got signal (%d)", signo);
}
