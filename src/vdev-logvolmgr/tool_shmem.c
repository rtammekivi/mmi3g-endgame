#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <process.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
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

int tool_do_qkcp(const char *from, const char *to, int f2, int f3, int flags)
{
    char cmd[0x300];
    struct stat st;
    int status;
    pthread_t thread;
    int ret;
    int shared;
    char *checkpoint;
    char *unclean;
    int attempts;
    int quiet;
    pid_t pid;

    memset(cmd, 0, sizeof(cmd) - 2);
    shared = 1;
    status = -1;
    ret = 0;
    if (from == NULL || to == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 383, "Invalid source or target parameter\n");
        return -1;
    }
    LVM_TRACE(LVM_LOG_ERROR, 387, "copy flags: %d\n", flags);
    tool_copy_env_t env = { 0 };
    res_process_t process;
    pthread_attr_t attr;
    char source[0x100];
    char target[0x100];
    char path[0x100];
    char options[0x100];

    env.flags = flags;
    env.f18 = f3;
    env.process = &process;
    env.env = res_environ_get();
    if (stat(from, &st) == 0 && !S_ISDIR(st.st_mode) && !(flags & 8)) {
        LVM_TRACE(LVM_LOG_NOTICE, 408, "copying [%s] to [%s] using cp\n", from, to);
        errno = 0;
        sprintf(cmd, "cp -fc %s %s", from, to);
        status = -3;
        pid = tool_spawn(cmd);
        if (pid >= 0)
            waitpid(pid, &status, 5);
        shared = 0;
        if (status != 0)
            ret = -18;
        env.fd = -1;
    }
    if (shared && ret == 0) {
        env.fd = tools_shmem_create("/mnt/lvm/shmem", (void **)&env.progress);
        if (env.fd != -1)
            ret = 0;
        else
            ret = -25;
    }
    if (ret == 0) {
        if (env.fd != -1) {
            if (pthread_attr_init(&attr) == -1)
                LVM_TRACE(LVM_LOG_ERROR, 457, "Could not initialise status thread attributes\n");
            if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) == -1) {
                LVM_TRACE(LVM_LOG_ERROR, 462, "Could not make status thread joinable\n");
                return -1;
            }
            quiet = flags & 4;
            if (!quiet) {
                res_env_process_init(&process, "FILECOPY", 100);
                res_env_process_start(&process, from);
            }
            if (pthread_create(&thread, &attr, tools_copy_status_thread, &env) == 0) {
                memset(path, 0, sizeof(path));
                strcpy(path, from);
                if (!res_env_test_global(4)) {
                    int len = strlen(path);

                    if (len > 0) {
                        len--;
                        if (path[len] == '*')
                            path[len] = '\0';
                    }
                }
                if (!res_env_test_global(4)) {
                    if (realpath(path, source) == NULL) {
                        LVM_TRACE(LVM_LOG_ERROR, 506, "Could not resolve to real source path name\n");
                        strcpy(source, from);
                    }
                } else {
                    strcpy(source, from);
                }
                if (realpath(to, target) == NULL) {
                    LVM_TRACE(LVM_LOG_ERROR, 517, "Could not resolve to target path name\n");
                    strcpy(target, to);
                }
                LVM_TRACE(LVM_LOG_INFO, 521, "Resolved source to %s\n", source);
                LVM_TRACE(LVM_LOG_INFO, 522, "Resolved target to %s\n", target);
                checkpoint = tool_get_checkpoint_name_path(target);
                if (checkpoint != NULL) {
                    int code;

                    unclean = lvm_join_path(target, "lvm.unclean");
                    memset(options, 0, sizeof(options));
                    attempts = 2;
                    if (res_env_test_global(0x800))
                        snprintf(options, sizeof(options) - 1, "-O 0x%p -S %s", res_env_get_option(), res_env_get_script());
                    if (unclean != NULL) {
                        FILE *fp = fopen(unclean, "wt+");

                        if (fp != NULL) {
                            LVM_TRACE(LVM_LOG_ERROR, 553, "Marking %s as unclean using %s\n", to, unclean);
                            fprintf(fp, "!! %s is unclean (%d) !!\n", to, time(NULL));
                            fclose(fp);
                        }
                    }
                    do {
                        if (tool_has_checkpoint(target)) {
                            LVM_TRACE(LVM_LOG_ERROR, 570, "Checkpoint file present at %s, running qkcp in recovery mode\n", checkpoint);
                            if (!res_env_test_global(4))
                                snprintf(cmd, 0x2fd, "qkcp %s -h /mnt/lvm/shmem -r -f %s %s %s", options, checkpoint, source, target);
                            else
                                snprintf(cmd, 0x2fd, "cp %s %s", source, target);
                        } else {
                            LVM_TRACE(LVM_LOG_ERROR, 580, "Checkpoint file not present at %s, running qkcp in normal mode\n", checkpoint);
                            if (!res_env_test_global(4))
                                snprintf(cmd, 0x2fd, "qkcp %s -h /mnt/lvm/shmem -f %s %s %s", options, checkpoint, source, target);
                            else
                                snprintf(cmd, 0x2fd, "cp %s %s", source, target);
                        }
                        LVM_TRACE(LVM_LOG_ERROR, 588, "execute: [%s]\n", cmd);
                        LVM_TRACE(LVM_LOG_ERROR, 589, "Starting qkcp, %d attempts left\n", attempts);
                        status = -3;
                        pid = tool_spawn(cmd);
                        if (pid > -1) {
                            int retries = 5;
                            pid_t waited;

                            env.pid = pid;
                            do {
                                waited = waitpid(pid, &status, 5);
                                LVM_TRACE(LVM_LOG_NOTICE, 605, "waitpid returns with %d\n", waited);
                            } while (waited == -1 && errno == EINTR && retries-- > 0);
                            LVM_TRACE(LVM_LOG_ERROR, 611, "WIFEXITED: %d, WIFSIGNALED: %d, WTERMSIG: %d\n", WIFEXITED(status),
                                WIFSIGNALED(status), WTERMSIG(status));
                        }
                        code = WEXITSTATUS(status);
                        if (WIFSIGNALED(status))
                            status = -2000;
                        LVM_TRACE(LVM_LOG_ERROR, 620, "qkcp/cp returns with %d (exitcode = %d)\n", status, code);
                        if (code == 14 || code == 3) {
                            LVM_TRACE(LVM_LOG_ERROR, 626, "Invalid checkpoint file, removing checkpoint file at %s\n", checkpoint);
                            unlink(checkpoint);
                        }
                        attempts--;
                    } while ((code == 14 || code == 3) && status != 0 && attempts > 0 && pid > -1);
                    env.done = -1;
                    if (status == 0) {
                        if (tool_has_checkpoint(target)) {
                            LVM_TRACE(LVM_LOG_ERROR, 645, "Transfer successfull, removing checkpoint file at %s\n", checkpoint);
                            unlink(checkpoint);
                        } else {
                            LVM_TRACE(LVM_LOG_ERROR, 652, "Checkpoint file at %s is gone\n", checkpoint);
                        }
                        if (unclean != NULL) {
                            LVM_TRACE(LVM_LOG_ERROR, 657, "Removing unclean file at %s\n", unclean);
                            unlink(unclean);
                        }
                    }
                    if (unclean != NULL)
                        free(unclean);
                    free(checkpoint);
                }
                env.done = -1;
                pthread_join(thread, NULL);
            }
            tools_shmem_destroy("/mnt/lvm/shmem", env.progress);
            close(env.fd);
            if (!quiet) {
                if (res_env_test_global(0x2000000) && status != 0)
                    res_env_install_quiet(&process);
                res_env_process_stop(&process, 0);
            }
            ret = status == 0 ? 0 : -18;
        }
    }
    if (ret != 0)
        LVM_TRACE(LVM_LOG_ERROR, 704, "file copy failed with res = %d, errno = %d\n", status, errno);
    return ret;
}
