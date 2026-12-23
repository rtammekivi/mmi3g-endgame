#ifndef TOOL_SHMEM_H
#define TOOL_SHMEM_H

#include <sys/types.h>
#include "res_env.h"

#define TOOL_SHMEM_SIZE 0x200

typedef struct tool_copy_progress {
    unsigned long long total;
    unsigned long long done;
} tool_copy_progress_t;

typedef struct tool_copy_env {
    int done;
    int f04;
    tool_copy_progress_t *progress;
    pid_t pid;
    int flags;
    res_env_t *env;
    int f18;
    res_process_t *process;
} tool_copy_env_t;

int tools_shmem_destroy(const char *name, void *mem) __asm__("FUN_08061ec0");
int tools_shmem_create(const char *name, void **mem) __asm__("FUN_08061f00");
pid_t tool_spawn(const char *cmd) __asm__("FUN_08062020");
void *tools_copy_status_thread(void *arg) __asm__("FUN_08062220");
int tool_delete_checkpoints(void) __asm__("FUN_08062500");
char *tool_get_checkpoint_name_path(const char *path) __asm__("FUN_08062540");
int tool_has_checkpoint(const char *path) __asm__("FUN_080627a0");

#endif
