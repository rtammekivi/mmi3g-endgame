#ifndef STARTER_H
#define STARTER_H

#include <pthread.h>

typedef struct starter {
    int pid;
    int f4;
    char *f8;
    char **argv;
    char **env;
    char **after;
    char **names;
    char *console;
    char *cwd;
    int f24[2];
    unsigned int flags;
    int f30;
    unsigned int start_time;
    unsigned long long launch_time;
    unsigned long long exit_time;
    int clock_id;
    int f4c;
    unsigned long long cpu_time;
    unsigned long long start_cpu_time;
    int exit_code;
    int exit_status;
    int f68;
    struct starter *next;
    int f70;
    int f74;
} starter_t;

typedef struct starter_ctl {
    int f0[20];
    int f50;
    int f54;
    unsigned int next_start;
    int f5c;
    unsigned long long f60;
    unsigned long long f68;
    double f70;
    starter_t starter;
    pthread_cond_t cond;
    pthread_mutex_t mutex;
    starter_t *first;
} starter_ctl_t;

extern starter_ctl_t starters __asm__("d_08060400");

starter_t *starter_create(starter_t *st) __asm__("FUN_0804dd60");
int starter_ctl_init(starter_ctl_t *cfg) __asm__("FUN_0804de20");
void starter_free(starter_t *st) __asm__("FUN_0804dea0");
void starter_dump(void) __asm__("FUN_0804e0a0");
starter_t *starter_find(const char *name, int *pos) __asm__("FUN_0804e1c0");
void starter_sort(void) __asm__("FUN_0804e2e0");
char *starter_command(int pid) __asm__("FUN_0804e520");
char *starter_getenv(const char *name, int *len, char **env) __asm__("FUN_0804e580");
int starter_expand(char **argv) __asm__("FUN_0804e640");
int starter_run_dyna(starter_t *st) __asm__("FUN_0804e8a0");
int starter_run(starter_t *st) __asm__("FUN_0804ecc0");
int starter_start_pending(void) __asm__("FUN_0804f080");

#endif
