#ifndef STARTER_H
#define STARTER_H

#include <pthread.h>

typedef struct starter {
    int pid;
    int f4;
    char *f8;
    char **argv;
    char **env;
    char **f14;
    char **names;
    char *f1c;
    int f20[3];
    unsigned int flags;
    int f30[4];
    unsigned long long exit_time;
    int clock_id;
    int f4c;
    unsigned long long cpu_time;
    int f58[2];
    int exit_code;
    int exit_status;
    int f68;
    struct starter *next;
    int f70;
    int f74;
} starter_t;

typedef struct starter_list {
    int f0;
    starter_t *first;
} starter_list_t;

extern starter_list_t starters __asm__("d_080604fc");

#endif
