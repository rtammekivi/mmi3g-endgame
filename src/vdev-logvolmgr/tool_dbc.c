#include <process.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "lvm.h"
#include "res_env.h"
#include "tool_dbc.h"

int tool_dbc_terminate(int pid)
{
    int status;

    kill(pid, SIGINT);
    return waitpid(pid, &status, WEXITED);
}

int tool_dbc_instantiate_file(const char *name)
{
    char path[0x100];
    int pid = -1;

    if (realpath(name, path) != NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 28, "source path (resolved) %s\n", path);
        pid = spawnl(P_NOWAIT, res_env_get_dbc_utility(), "vdev-fsys-dbc", path, NULL);
        LVM_TRACE(LVM_LOG_ERROR, 30, "invocation has pid %d\n", pid);
    }
    return pid;
}
