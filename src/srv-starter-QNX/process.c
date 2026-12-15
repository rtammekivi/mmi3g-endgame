#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sched.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/slog.h>
#include <sys/procmgr.h>
#include "srv-starter.h"

extern const char unknown[] __asm__("s_08049888");

void utils_chdir(const char *dir)
{
    if (chdir(dir) < 0) {
        utils_error(_SLOG_CRITICAL, "chdir to '%s' failed! ERRNO=%d: '%s'", dir ? dir : unknown, errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void utils_redirectStdio(const char *path)
{
    int in = freopen(path, "r", stdin) != NULL;
    int out = freopen(path, "w", stdout) != NULL;
    int err = freopen(path, "w", stderr) != NULL;

    if (!in) {
        utils_error(_SLOG_ERROR, "redirectStdIn from '%s' failed! ERRNO=%d: '%s'", path ? path : unknown, errno,
                    strerror(errno));
    }
    if (!out) {
        utils_error(_SLOG_ERROR, "redirectStdOut to '%s' failed! ERRNO=%d: '%s'", path ? path : unknown, errno,
                    strerror(errno));
    }
    if (!err) {
        utils_error(_SLOG_ERROR, "redirectStdErr to '%s' failed! ERRNO=%d: '%s'", path ? path : unknown, errno,
                    strerror(errno));
    }
}

void utils_daemonize(void)
{
    procmgr_daemon(0, PROCMGR_DAEMON_NOCHDIR | PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL |
                   PROCMGR_DAEMON_KEEPUMASK);
}

int utils_fileExists(const char *path)
{
    struct stat st;

    return stat(path, &st) >= 0;
}

void utils_setPriority(int priority)
{
    struct sched_param param;
    int policy = SCHED_FIFO;

    if (pthread_getschedparam(pthread_self(), &policy, &param) == 0) {
        param.sched_priority = priority;
        if (pthread_setschedparam(pthread_self(), policy, &param) != 0) {
            utils_error(_SLOG_ERROR, "pthread_setschedparam to %d failed! ERRNO=%d: '%s'", priority, errno,
                        strerror(errno));
        }
    } else {
        utils_error(_SLOG_ERROR, "pthread_getschedparam failed");
    }
}
