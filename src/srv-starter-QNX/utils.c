#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <alloca.h>
#include <errno.h>
#include <signal.h>
#include <sched.h>
#include <spawn.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <sys/procmgr.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "srv-starter.h"

#define ALLOCA(s) ((s) ? alloca(s) : NULL)

void utils_debug(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    if (config.dbg != NULL) {
        fprintf(config.dbg, "srvstarter debug: ");
        if (fmt != NULL) {
            vfprintf(config.dbg, fmt, ap);
        }
        fprintf(config.dbg, "\n");
    } else {
        vslogf(_SLOGC_3RDPARTY_START, _SLOG_DEBUG1, fmt, ap);
    }
    va_end(ap);
}

void utils_error(int severity, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    if (config.err != NULL) {
        fprintf(config.err, "srvstarter error: ");
        if (fmt != NULL) {
            vfprintf(config.err, fmt, ap);
        }
        fprintf(config.err, "\n");
    } else {
        vslogf(_SLOGC_3RDPARTY_START, severity, fmt, ap);
    }
    va_end(ap);
}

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

int utils_joinProcess(int pid)
{
    int status = 0;
    int ret;
    int exitCode;

    do {
        ret = waitpid(pid, &status, WEXITED);
    } while (ret == -1 && errno == EINTR);
    if (ret >= 0) {
        if (config.verbose > 5) {
            utils_debug("utils_joinProcess: 0 <= %d", ret);
        }
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            if (config.verbose > 5) {
                utils_debug("%s", "utils_joinProcess: exitCode=EXIT_SUCCESS");
            }
            exitCode = 0;
        } else {
            if (config.verbose > 5) {
                utils_debug("%s", "utils_joinProcess: exitCode=EXIT_FAILURE");
            }
            exitCode = 1;
        }
    } else {
        if (config.verbose > 5) {
            utils_debug("%s", "utils_joinProcess: exitCode=-1");
        }
        exitCode = -1;
    }
    return exitCode;
}

static __inline__ int countArgs(const char *s, int len)
{
    int n = 3;

    if (s != NULL) {
        while (len-- > 0) {
            n += s[len] == ' ';
        }
    }
    return n;
}

int utils_spawnProcess(const char *name, const char *args, char **env, int prio, int silent, int background, int detached)
{
    struct inheritance inherit;
    int pid = -1;
    int nameLen;
    int argsLen;
    int argc = 0;
    int i;
    int size;
    int ret;
    char *nameCopy;
    char *argsCopy;
    char **argv;
    int fd_map[3] = {silent ? -1 : 0, silent ? -1 : 1, 2};

    if (name != NULL && args != NULL) {
        nameLen = strlen(name);
        argsLen = strlen(args);
        nameCopy = ALLOCA(nameLen + 1);
        argsCopy = ALLOCA(argsLen + 1);
        size = countArgs(args, argsLen) * sizeof(char *);
        argv = ALLOCA(size);
        if (nameCopy != NULL && argsCopy != NULL && argv != NULL) {
            strcpy(nameCopy, name);
            argv[argc++] = nameCopy;
            if (argsLen != 0) {
                strcpy(argsCopy, args);
                argv[argc++] = argsCopy;
                for (i = 0; i < argsLen; i++) {
                    if (argsCopy[i] == ' ') {
                        argsCopy[i] = '\0';
                        argv[argc++] = &argsCopy[i + 1];
                    }
                }
            }
            argv[argc] = NULL;
            memset(&inherit, 0, sizeof(inherit));
            inherit.flags = detached ? SPAWN_NOZOMBIE : 0;
            if (prio > 0) {
                SchedGet(0, 0, &inherit.param);
                inherit.param.sched_priority = prio;
                inherit.flags |= SPAWN_EXPLICIT_SCHED;
            }
            pid = spawnp(name, 3, fd_map, &inherit, argv, env);
            if (background == 0 && pid != -1) {
                if (config.verbose > 5) {
                    utils_debug("%s", "utils_spawnProcess: wait for foreground process to complete");
                }
                ret = utils_joinProcess(pid);
                if (ret == 0) {
                    if (config.verbose > 4) {
                        utils_debug("utils_spawnProcess: process %d terminated cleanly", pid);
                    }
                } else if (ret == 1) {
                    if (config.verbose > 4) {
                        utils_debug("utils_spawnProcess: process %d terminated abnormally", pid);
                    }
                } else {
                    utils_error(_SLOG_ERROR, "%s", "utils_spawnProcess: utils_joinProcess() failed");
                }
            }
        }
    }
    if (pid == -1) {
        utils_error(_SLOG_ERROR, "Spawning child process %s failed! ERRNO=%d: '%s'", name ? name : "???", errno,
                    strerror(errno));
    } else if (config.verbose > 3) {
        utils_debug("Child process '%s' started", name);
    }
    return pid;
}

void utils_chdir(const char *dir)
{
    if (chdir(dir) < 0) {
        utils_error(_SLOG_CRITICAL, "chdir to '%s' failed! ERRNO=%d: '%s'", dir ? dir : "???", errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void utils_redirectStdio(const char *path)
{
    int in = freopen(path, "r", stdin) != NULL;
    int out = freopen(path, "w", stdout) != NULL;
    int err = freopen(path, "w", stderr) != NULL;

    if (!in) {
        utils_error(_SLOG_ERROR, "redirectStdIn from '%s' failed! ERRNO=%d: '%s'", path ? path : "???", errno,
                    strerror(errno));
    }
    if (!out) {
        utils_error(_SLOG_ERROR, "redirectStdOut to '%s' failed! ERRNO=%d: '%s'", path ? path : "???", errno,
                    strerror(errno));
    }
    if (!err) {
        utils_error(_SLOG_ERROR, "redirectStdErr to '%s' failed! ERRNO=%d: '%s'", path ? path : "???", errno,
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
