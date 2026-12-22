#ifndef SCRIPT_H
#define SCRIPT_H

#include <stdio.h>

typedef void (*script_func_t)(const char *name, const char *args, void *data);

typedef struct command {
    char name[52];
    script_func_t func;
    void *data;
    struct command *next;
} command_t;

typedef enum script_state {
    SCRIPT_NONE,
    SCRIPT_RUNNING,
    SCRIPT_STOPPING,
    SCRIPT_TERMINATED
} script_state_t;

typedef struct script {
    FILE *file;
    char *line;
    unsigned size;
    command_t *commands;
    script_state_t state;
} script_t;

void scriptDestroy(script_t *script) __asm__("FUN_0804abc0");
char *scriptLine(script_t *script) __asm__("FUN_0804ac40");
int scriptAdd(script_t *script, const char *name, script_func_t func, void *data) __asm__("FUN_0804aca0");
script_t *scriptCreate(unsigned size) __asm__("FUN_0804ad20");
int scriptExecute(script_t *script, script_func_t func) __asm__("FUN_0804adc0");
void scriptRun(script_t *script, const char *name) __asm__("FUN_0804b0a0");
int scriptNumber(const char *args) __asm__("FUN_0804b320");

#endif
