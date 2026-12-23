#include <stdlib.h>
#include <string.h>
#include "res_env.h"

extern pthread_key_t env_key __asm__("d_08070dc8");
extern unsigned int env_flags __asm__("d_08070110");
extern pthread_mutex_t env_mutex __asm__("d_0806e4a0");
extern int env_sync_mode __asm__("d_0806f0a4");
extern int env_option __asm__("d_0806f0a8");
extern unsigned long long env_limit __asm__("d_0806c898");
extern char env_acios_db[0x400] __asm__("d_0806c8a0");
extern char env_dbc_utility[0x800] __asm__("d_0806cca0");
extern char env_persistency_dir[0x800] __asm__("d_0806d4a0");
extern char env_checkpoint_dir[0x800] __asm__("d_0806dca0");
extern char env_repair_devices[0x800] __asm__("d_0806e8a4");
extern char env_key_name[100] __asm__("d_0806f0ac");
extern char env_persistent_types[0x800] __asm__("d_0806f110") __attribute__((aligned(4)));
extern char env_script[0x800] __asm__("d_0806f910");

int res_env_message(int code, const char *text)
{
    char line[0x200];
    res_env_t *env;

    memset(line, 0, sizeof(line));
    env = pthread_getspecific(env_key);
    if (env == NULL)
        return -1;
    snprintf(line, sizeof(line) - 1, "%03d %s", code, text);
    return res_comm_send_line(&env->comm, line);
}

int res_env_attach(res_env_t *env)
{
    return pthread_setspecific(env_key, env);
}

int res_env_is_aborted(res_env_t *env)
{
    return env->aborted;
}

int res_env_aborted(void)
{
    res_env_t *env = pthread_getspecific(env_key);

    return env->aborted;
}

void res_env_shutdown(void *arg)
{
    pthread_setspecific(env_key, NULL);
    LVM_TRACE(LVM_LOG_ERROR, 95, "thread key reset\n");
}

void res_env_startup(void)
{
    pthread_key_create(&env_key, res_env_shutdown);
}

int res_env_abort(void *arg)
{
    res_env_t *env = arg;

    if (env != NULL)
        env->aborted = 1;
    return 0;
}

int res_env_init(res_env_t *env)
{
    int ret = 0;

    if (env != NULL) {
        memset(env, 0, sizeof(*env));
        ret = res_comm_init(&env->comm);
        if (ret == 0)
            res_comm_set_callback(&env->comm, res_env_abort, env);
    }
    return ret;
}

int res_env_clear_abort(void)
{
    res_env_t *env = pthread_getspecific(env_key);

    env->aborted = 0;
    return 0;
}

res_comm_t *res_env_get_comm(res_env_t *env)
{
    return &env->comm;
}

int res_env_deinit(res_env_t *env)
{
    if (env != NULL) {
        res_comm_deinit(&env->comm);
        memset(env, 0, sizeof(*env));
    }
    return 0;
}

res_env_t *res_environ_get(void)
{
    res_env_t *env = pthread_getspecific(env_key);

    if (env == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 194, "RES ABEND, INVALID CONTEXT, THREAD %x\n", pthread_self());
        exit(-1);
    }
    return env;
}

void res_env_set_flags(unsigned int flags)
{
    res_env_t *env = res_environ_get();

    env->flags |= flags;
}

void res_env_clear_flags(unsigned int flags)
{
    res_env_t *env = res_environ_get();

    env->flags &= ~flags;
}

unsigned int res_env_test_global(unsigned int flags)
{
    return env_flags & flags;
}

unsigned int res_env_set_global(unsigned int flags)
{
    unsigned int ret;

    pthread_mutex_lock(&env_mutex);
    ret = env_flags |= flags;
    pthread_mutex_unlock(&env_mutex);
    return ret;
}

unsigned int res_env_clear_global(unsigned int flags)
{
    unsigned int ret;

    pthread_mutex_lock(&env_mutex);
    ret = env_flags &= ~flags;
    pthread_mutex_unlock(&env_mutex);
    return ret;
}

void res_env_set_sync_mode(int mode)
{
    env_sync_mode = mode;
}

int res_env_get_sync_mode(void)
{
    return env_sync_mode;
}

void res_env_set_repair_devices(const char *list)
{
    snprintf(env_repair_devices, sizeof(env_repair_devices) - 1, ",%s,", list);
}

void res_env_set_dbc_utility(const char *path)
{
    memset(env_dbc_utility, 0, sizeof(env_dbc_utility));
    strncpy(env_dbc_utility, path, sizeof(env_dbc_utility) - 1);
}

const char *res_env_get_dbc_utility(void)
{
    return env_dbc_utility;
}

int res_env_get_repair_storagedev(const char *name)
{
    char entry[0x40];

    memset(entry, 0, sizeof(entry));
    if (name == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 291, "passed NULL");
        return 0;
    }
    if (env_repair_devices[0] == '\0')
        return 0;
    snprintf(entry, sizeof(entry) - 1, ",%s,", name);
    return strstr(env_repair_devices, entry) != NULL ? -1 : 0;
}

const char *res_env_get_checkpoint_dir(void)
{
    return env_checkpoint_dir;
}

int res_env_set_persistent_types(const char *list)
{
    strcpy(env_persistent_types, ",");
    strncat(env_persistent_types, list, sizeof(env_persistent_types) - 3);
    strcat(env_persistent_types, ",");
    return 0;
}

int res_env_is_persistent_type(const char *type)
{
    char entry[0x40];

    memset(entry, 0, sizeof(entry));
    if (type == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 339, "passed NULL\n");
        return 0;
    }
    snprintf(entry, sizeof(entry) - 1, ",%s,", type);
    return strstr(env_persistent_types, entry) != NULL ? -1 : 0;
}

int res_env_set_checkpoint_dir(const char *path)
{
    memset(env_checkpoint_dir, 0, sizeof(env_checkpoint_dir));
    strncpy(env_checkpoint_dir, path, sizeof(env_checkpoint_dir) - 1);
    return 0;
}

int res_env_set_script(const char *path)
{
    memset(env_script, 0, sizeof(env_script));
    strncpy(env_script, path, sizeof(env_script) - 1);
    return 0;
}

int res_env_set_persistency_dir(const char *path)
{
    memset(env_persistency_dir, 0, sizeof(env_persistency_dir));
    strncpy(env_persistency_dir, path, sizeof(env_persistency_dir) - 1);
    return 0;
}

int res_env_set_acios_db(const char *name)
{
    strncpy(env_acios_db, name, sizeof(env_acios_db) - 1);
    return 0;
}

const char *res_env_get_acios_db(void)
{
    return env_acios_db;
}

const char *res_env_get_key(void)
{
    if (env_key_name[0] == '\0')
        return NULL;
    return env_key_name;
}

int res_env_set_key(const char *key)
{
    strncpy(env_key_name, key, sizeof(env_key_name) - 1);
    return 0;
}

int res_env_set_limit(unsigned long long limit)
{
    return env_limit = limit;
}

unsigned long long res_env_get_limit(void)
{
    return env_limit;
}

const char *res_env_get_persistency_dir(void)
{
    return env_persistency_dir;
}

const char *res_env_get_script(void)
{
    return env_script;
}

int res_env_get_option(void)
{
    return env_option;
}

int res_env_set_option(int option)
{
    env_option = option;
    return 0;
}

unsigned int res_env_test_flags(unsigned int flags)
{
    res_env_t *env = res_environ_get();

    return env->flags & flags;
}

int res_env_process_init(res_process_t *process, const char *name, int steps)
{
    memset(process, 0, sizeof(*process));
    strncpy(process->name, name, sizeof(process->name) - 1);
    process->steps = steps;
    process->step = 0;
    process->reserved = 0;
    return 0;
}

int res_env_install_reset(res_process_t *process)
{
    res_env_t *env = res_environ_get();

    env->installing = 0;
    env->done = 0;
    env->copied = 0;
    env->quiet = 0;
    return 0;
}

void res_env_install_quiet(res_process_t *process)
{
    res_env_t *env = res_environ_get();

    env->quiet = -1;
}

int res_env_install_begin(res_process_t *process, unsigned long long total, unsigned long long size)
{
    res_env_t *env = res_environ_get();

    if (!env->installing) {
        env->installing = -1;
        env->done = 0;
        env->total = total;
    }
    env->copied = 0;
    env->size = size;
    return 0;
}

int res_env_install_commit(void)
{
    res_env_t *env = res_environ_get();

    env->done += env->copied;
    return 0;
}

int res_env_install_skip(res_process_t *process, unsigned long long size)
{
    res_env_t *env = res_environ_get();

    env->done += size;
    env->copied = 0;
    env->size = 0;
    return 0;
}

int res_env_process_start(res_process_t *process, const char *text)
{
    char line[0x50];

    memset(line, 0, sizeof(line));
    if (text != NULL) {
        int ret = res_env_message(206, text);
    }
    snprintf(line, sizeof(line) - 1, "START PROCESS %s, %d STEPS", process->name, process->steps);
    return res_env_message(203, line);
}

int res_env_install_progress(res_process_t *process)
{
    char line[0x50];
    res_env_t *env;
    unsigned long long part;
    unsigned long long percent;

    memset(line, 0, sizeof(line));
    env = res_environ_get();
    part = env->size / 100;
    env->copied = part * process->step;
    percent = (env->done + env->copied) / (env->total / 100);
    snprintf(line, sizeof(line) - 1, "INSTALLATION %llu PERCENT COMPLETE", percent);
    if (!env->quiet) {
        int ret = res_env_message(400, line);
    }
    snprintf(line, sizeof(line) - 1, "%llu,%llu,%llu,,,", percent, env->total, env->done + env->copied);
    if (!env->quiet) {
        int ret = res_env_message(210, line);
    }
    return 0;
}

int res_env_process_next(res_process_t *process)
{
    char line[0x50];
    res_env_t *env;

    memset(line, 0, sizeof(line));
    env = res_environ_get();
    if (process->step < process->steps)
        process->step++;
    if (strcmp("FILECOPY", process->name) == 0 && env->installing)
        res_env_install_progress(process);
    snprintf(line, sizeof(line) - 1, "PROCESS PROGRESS %s,%d of %d", process->name, process->step, process->steps);
    res_env_message(202, line);
    return 0;
}

int res_env_process_step(res_process_t *process, int step)
{
    char line[0x50];

    memset(line, 0, sizeof(line));
    process->step = step;
    snprintf(line, sizeof(line) - 1, "PROCESS PROGRESS %s,%d of %d", process->name, process->step, process->steps);
    return res_env_message(202, line);
}

int res_env_process_stop(res_process_t *process, int code)
{
    char line[0x50];

    memset(line, 0, sizeof(line));
    if (process->step != process->steps && process->steps > 0) {
        process->step = process->steps - 1;
        int next = res_env_process_next(process);
    }
    snprintf(line, sizeof(line) - 1, "END PROCESS %s", process->name);
    {
        int ret = res_env_message(204, line);
    }
    if (code != 0) {
        snprintf(line, sizeof(line) - 1, "Process stopped with error code %d", code);
        res_env_message(400, line);
    }
    return 0;
}
