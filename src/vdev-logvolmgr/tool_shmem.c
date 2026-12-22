#include <errno.h>
#include <fcntl.h>
#include <process.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include "lvm.h"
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

int tool_delete_checkpoints(void)
{
    const char *dir;
    int ret = 0;

    dir = res_env_get_checkpoint_dir();
    if (dir != NULL)
        ret = tool_forced_delete_directory(dir);
    return ret;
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
