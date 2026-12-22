#include <errno.h>
#include <fcntl.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <unistd.h>
#include "mc_log.h"
#include "starter.h"

extern char *mc_mount_path __asm__("d_0806036c");

unsigned long long mc_time_ns(void) __asm__("FUN_080465c0");

int starter_run_dyna(starter_t *st)
{
    char line[0x200];
    int len = 0;
    int i;
    int pid;
    int fd;

    if (st == NULL)
        return -1;
    if (st->console != NULL) {
        MC_DEBUG(0, 8, "console for dyna process already set, freeing it\n");
        free(st->console);
    }
    st->console = malloc(0x40);
    if (st->console == NULL) {
        MC_DEBUG(0, 8, "out of memory\n");
        return -1;
    }
    if (st->flags & 0x2000000) {
        st->flags ^= 0x2000000;
        if (starter_expand(st->argv) < 0)
            return -1;
    }
    len += snprintf(line + len, sizeof(line) - len, "starting (flags 0x%08x) %s", st->flags, st->argv[0]);
    for (i = 1; st->argv[i] != NULL; i++)
        if (st->argv[i] != NULL)
            len += snprintf(line + len, sizeof(line) - len, " %s", st->argv[i]);
    line[len++] = '\n';
    line[len] = '\0';
    mc_print(0, line);
    pid = vfork();
    if (pid == -1) {
        mc_print(0, "starting %s FAILED: %s\n", st->argv[0], strerror(errno));
        return -1;
    }
    if (pid == 0) {
        snprintf(st->console, 0x40, "%s/dyna/%08x", mc_mount_path, getpid());
        fd = open(st->console, O_RDWR);
        if (fd < 0)
            _exit(-1);
        if (dup2(fd, 0) != 0) {
            perror("dup 0");
            _exit(-1);
        }
        if (dup2(fd, 1) != 1) {
            perror("dup 1");
            _exit(-1);
        }
        if (dup2(fd, 2) != 2) {
            perror("dup 2");
            _exit(-1);
        }
        close(fd);
        if (st->cwd != NULL)
            chdir(st->cwd);
        if (execve(st->argv[0], st->argv, st->env) == -1) {
            perror("execve");
            _exit(-1);
        }
    } else {
        st->pid = pid;
        st->flags |= 0x1100;
        if (st->flags & 0x10) {
            st->clock_id = ClockId_r(pid, 0);
            if (st->clock_id < 0) {
                mc_print(0, "FAILED to get ClockID: %s\n", strerror(st->clock_id & 0x0fffffff));
                st->flags ^= 0x10;
                return -1;
            }
            ClockTime_r(st->clock_id, NULL, &st->start_cpu_time);
            st->launch_time = mc_time_ns();
            mc_print(0, "%s, pid %d, clock_id %d\n", st->argv[0], st->pid, st->clock_id);
        }
    }
    return 0;
}

int starter_run(starter_t *st)
{
    int fd;
    char line[0x200];
    int len = 0;
    int i;
    int pid;

    if (st == NULL)
        return -1;
    if (st->flags & 0x2000000) {
        st->flags ^= 0x2000000;
        if (starter_expand(st->argv) < 0)
            return -1;
    }
    fd = open(st->console, O_RDWR);
    if (fd < 0) {
        MC_PRINT(0, "opening console for %s, \"%s\" FAILED: %s\n", st->argv[0], st->console, strerror(errno));
        st->flags |= 0x1000;
        return -1;
    }
    len += snprintf(line + len, sizeof(line) - len, "starting (flags 0x%08x) %s", st->flags, st->argv[0]);
    for (i = 1; st->argv[i] != NULL; i++)
        if (st->argv[i] != NULL)
            len += snprintf(line + len, sizeof(line) - len, " %s", st->argv[i]);
    line[len++] = '\n';
    line[len] = '\0';
    mc_print(0, line);
    pid = vfork();
    if (pid == -1) {
        MC_PRINT(0, "starting %s, \"%s\" FAILED: %s\n", st->argv[0], st->console, strerror(errno));
        st->flags |= 0x1000;
        close(fd);
        return -1;
    }
    if (pid == 0) {
        if (dup2(fd, 0) != 0) {
            perror("dup 0");
            _exit(-1);
        }
        if (dup2(fd, 1) != 1) {
            perror("dup 1");
            _exit(-1);
        }
        if (dup2(fd, 2) != 2) {
            perror("dup 2");
            _exit(-1);
        }
        close(fd);
        if (st->cwd != NULL)
            chdir(st->cwd);
        if (execve(st->argv[0], st->argv, st->env) == -1) {
            perror("execve");
            _exit(-1);
        }
    } else {
        MC_DEBUG(1, 8, "-- started %s (pid=%d, fd=%d, %s) --\n", st->argv[0], pid, fd, st->console);
        st->pid = pid;
        st->flags |= 0x1100;
        if (st->flags & 0x10) {
            st->clock_id = ClockId_r(pid, 0);
            if (st->clock_id < 0) {
                mc_print(0, "FAILED to get ClockID: %s\n", strerror(st->clock_id & 0x0fffffff));
                st->flags ^= 0x10;
                return -1;
            }
        }
    }
    return 0;
}
