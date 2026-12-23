#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <process.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_env.h"
#include "tool.h"
#include "tool_shmem.h"

int tools_shmem_destroy(const char *name, void *mem)
{
    shm_unlink(name);
    munmap(mem, TOOL_SHMEM_SIZE);
    return 0;
}

int tools_shmem_create(const char *name, void **mem)
{
    int ret = -1;
    void *p = NULL;
    int fd;

    if (mem == NULL)
        return -1;
    fd = shm_open(name, O_RDWR | O_CREAT, 0777);
    if (fd != -1)
        ret = ftruncate(fd, TOOL_SHMEM_SIZE);
    else
        LVM_TRACE(LVM_LOG_ERROR, 79, "Error opening shmem, fd = %d, errno %d\n", fd, errno);
    if (ret == 0) {
        p = mmap(NULL, TOOL_SHMEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        memset(p, 0, TOOL_SHMEM_SIZE);
    } else {
        LVM_TRACE(LVM_LOG_ERROR, 91, "Ftruncate error, status = %d, errno %d\n", ret, errno);
    }
    if (p == NULL)
        close(fd);
    *mem = p;
    if (ret == 0)
        ret = fd;
    return ret;
}

pid_t tool_spawn(const char *cmd)
{
    char buf[0x200];
    pid_t pid;

    if (cmd == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 117, "NULL == cmd\n");
        return -1;
    }
    strncpy(buf, cmd, sizeof(buf) - 2);
    LVM_TRACE(LVM_LOG_INFO, 123, "invoking child process: [%s]\n", buf);
    pid = vfork();
    if (pid < 0) {
        LVM_TRACE(LVM_LOG_ERROR, 129, "vfork() returns with %d\n", errno);
        return -1;
    }
    if (pid == 0) {
        setpgrp();
        if (execl("/bin/sh", "/bin/sh", "-c", buf, NULL) != 0) {
            LVM_TRACE(LVM_LOG_ERROR, 139, "Could not spawn child process, errno %d\n", errno);
            _exit(127);
        }
    }
    if (pid > 0)
        LVM_TRACE(LVM_LOG_INFO, 146, "invocation of %s has pid %d\n", buf, pid);
    return pid;
}

void *tools_copy_status_thread(void *arg)
{
    tool_copy_env_t *p_env = arg;
    int count = 0;
    int last = 0;
    unsigned int last_percent = 0;

    LVM_TRACE(LVM_LOG_ERROR, 160, "copy status thread started, forwarding progress info\n");
    if (p_env == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 164, "NULL == p_env\n");
        return NULL;
    }
    res_env_attach(p_env->env);
    while (p_env->done == 0) {
        unsigned long long done = p_env->progress->done;
        unsigned long long total = p_env->progress->total;

        lvm_delay(100);
        if (res_env_is_aborted(p_env->env)) {
            LVM_TRACE(LVM_LOG_ERROR, 185, "copy operation aborted, raising SIGINT in child process %d\n", p_env->pid);
            if (kill(-p_env->pid, SIGINT) >= 0)
                return NULL;
            LVM_TRACE(LVM_LOG_ERROR, 190, "Could not kill copy process, errno %d\n", errno);
            sleep(2);
        }
        if (++count >= 10) {
            int rate = done - last;

            LVM_TRACE(LVM_LOG_ERROR, 203, "%llu/%llu done, %ld KByte/s\n", done, total, rate);
            if (total > 0) {
                unsigned long long percent = total / 100;

                if (percent > 0)
                    percent = done / percent;
                if ((p_env->flags & 4) == 0) {
                    if (percent != last_percent) {
                        if (percent - last_percent <= 99) {
                            unsigned int i;

                            for (i = last_percent; i < percent; i++)
                                res_env_process_next(p_env->process);
                        }
                        last_percent = percent;
                    }
                }
            }
            last = done;
            count = 0;
        }
    }
    LVM_TRACE(LVM_LOG_INFO, 238, "copy status thread done\n");
    return NULL;
}

int tool_delete_checkpoints(void)
{
    const char *dir;
    int ret = 0;

    dir = res_env_get_checkpoint_dir();
    if (dir != NULL)
        ret = tool_forced_delete_directory(dir);
    return ret;
}

char *tool_get_checkpoint_name_path(const char *path)
{
    char *full = NULL;
    char *name;
    char *dir;
    char *p;
    char *c;
    int sum = 0;

    if (access(res_env_get_checkpoint_dir(), X_OK) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 273, "Checkpoint directory %s does not exist, creating\n", res_env_get_checkpoint_dir());
        dir = strdup(res_env_get_checkpoint_dir());
        if (dir != NULL) {
            LVM_TRACE(LVM_LOG_ERROR, 279, "Creating parent directory of %s\n", dir);
            mkdir(dirname(dir), 0777);
            free(dir);
        }
        mkdir(res_env_get_checkpoint_dir(), 0777);
    }
    p = strdup(path);
    if (p != NULL) {
        for (c = p; *c != '\0'; c++) {
            sum += *c;
            if (*c == '/')
                *c = 'O';
            if (*c == '.')
                *c = 'o';
        }
        full = lvm_join_path(res_env_get_checkpoint_dir(), p);
        free(p);
    }
    if (full != NULL) {
        name = malloc(0x100);
        if (name != NULL) {
            if (snprintf(name, 0xfe, "%shash_0x%02X.checkpoint", full, sum & 0xff) > 0xff) {
                LVM_TRACE(LVM_LOG_ERROR, 322, "ERROR, Path exceeds maximum\n");
                sleep(2);
            }
        }
        free(full);
        return name;
    }
    return NULL;
}

int tool_has_checkpoint(const char *path)
{
    char *name;
    int ret = 0;

    name = tool_get_checkpoint_name_path(path);
    if (name != NULL) {
        if (access(name, R_OK | W_OK) == 0)
            ret = -1;
        free(name);
    }
    return ret;
}
