#ifndef RES_ENV_H
#define RES_ENV_H

#include "lvm.h"
#include "res_comm.h"

typedef struct res_env {
    unsigned int flags;
    char installing;
    unsigned long long done;
    unsigned long long size;
    unsigned long long copied;
    unsigned long long total;
    char quiet;
    res_comm_t comm;
    int aborted;
} res_env_t;

typedef struct res_process {
    char name[0x50];
    int steps;
    int step;
    int reserved;
} res_process_t;

int res_env_message(int code, const char *text) __asm__("FUN_0804d120");
void res_env_attach(res_env_t *env) __asm__("FUN_0804d1a0");
int res_env_is_aborted(res_env_t *env) __asm__("FUN_0804d1c0");
int res_env_aborted(void) __asm__("FUN_0804d1e0");
void res_env_shutdown(void *arg) __asm__("FUN_0804d200");
void res_env_startup(void) __asm__("FUN_0804d260");
int res_env_abort(void *arg) __asm__("FUN_0804d280");
int res_env_init(res_env_t *env) __asm__("FUN_0804d2a0");
int res_env_clear_abort(void) __asm__("FUN_0804d320");
res_comm_t *res_env_get_comm(res_env_t *env) __asm__("FUN_0804d340");
int res_env_deinit(res_env_t *env) __asm__("FUN_0804d360");
res_env_t *res_environ_get(void) __asm__("FUN_0804d3a0");
void res_env_set_flags(unsigned int flags) __asm__("FUN_0804d440");
void res_env_clear_flags(unsigned int flags) __asm__("FUN_0804d4e0");
unsigned int res_env_test_global(unsigned int flags) __asm__("FUN_0804d580");
unsigned int res_env_set_global(unsigned int flags) __asm__("FUN_0804d5a0");
unsigned int res_env_clear_global(unsigned int flags) __asm__("FUN_0804d5e0");
void res_env_set_sync_mode(int mode) __asm__("FUN_0804d620");
int res_env_get_sync_mode(void) __asm__("FUN_0804d640");
void res_env_set_repair_devices(const char *list) __asm__("FUN_0804d660");
void res_env_set_dbc_utility(const char *path) __asm__("FUN_0804d680");
const char *res_env_get_dbc_utility(void) __asm__("FUN_0804d6c0");
int res_env_get_repair_storagedev(const char *name) __asm__("FUN_0804d6e0");
const char *res_env_get_checkpoint_dir(void) __asm__("FUN_0804d7e0");
int res_env_set_persistent_types(const char *list) __asm__("FUN_0804d800");
int res_env_is_persistent_type(const char *type) __asm__("FUN_0804d840");
int res_env_set_checkpoint_dir(const char *path) __asm__("FUN_0804d900");
int res_env_set_script(const char *path) __asm__("FUN_0804d940");
int res_env_set_persistency_dir(const char *path) __asm__("FUN_0804d980");
int res_env_set_acios_db(const char *name) __asm__("FUN_0804d9c0");
const char *res_env_get_acios_db(void) __asm__("FUN_0804d9e0");
const char *res_env_get_key(void) __asm__("FUN_0804da00");
int res_env_set_key(const char *key) __asm__("FUN_0804da20");
int res_env_set_limit(unsigned long long limit) __asm__("FUN_0804da40");
unsigned long long res_env_get_limit(void) __asm__("FUN_0804da60");
const char *res_env_get_persistency_dir(void) __asm__("FUN_0804da80");
const char *res_env_get_script(void) __asm__("FUN_0804daa0");
int res_env_get_option(void) __asm__("FUN_0804dac0");
int res_env_set_option(int option) __asm__("FUN_0804dae0");
unsigned int res_env_test_flags(unsigned int flags) __asm__("FUN_0804db00");
int res_env_process_init(res_process_t *process, const char *name, int steps) __asm__("FUN_0804dba0");
int res_env_install_reset(res_process_t *process) __asm__("FUN_0804dbe0");
void res_env_install_quiet(res_process_t *process) __asm__("FUN_0804dca0");
int res_env_install_begin(res_process_t *process, unsigned long long total, unsigned long long size) __asm__("FUN_0804dd40");
int res_env_install_commit(void) __asm__("FUN_0804de20");
int res_env_install_skip(res_process_t *process, unsigned long long size) __asm__("FUN_0804dee0");
int res_env_process_start(res_process_t *process, const char *text) __asm__("FUN_0804dfa0");
int res_env_install_progress(res_process_t *process) __asm__("FUN_0804e0a0");
int res_env_process_next(res_process_t *process) __asm__("FUN_0804e320");
int res_env_process_step(res_process_t *process, int step) __asm__("FUN_0804e4c0");
int res_env_process_stop(res_process_t *process, int code) __asm__("FUN_0804e580");

#endif
