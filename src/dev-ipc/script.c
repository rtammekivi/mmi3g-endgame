#include <stdlib.h>
#include "script.h"
#include "thread.h"
#include "trace.h"

extern char numberBuf[] __asm__("d_08052320");

int scriptInt(const char *args) __asm__("FUN_0804b2a0");
unsigned scriptHex(const char *args) __asm__("FUN_0804b3a0");
char *scriptString(const char *args, char *buf) __asm__("FUN_0804b420");
void commandWait(const char *name, const char *args, void *data) __asm__("FUN_0804b4a0");
void commandVerbose(const char *name, const char *args, void *data) __asm__("FUN_0804b5a0");
void commandTrace(const char *name, const char *args, void *data) __asm__("FUN_0804b660");

void scriptDestroy(script_t *script)
{
    command_t *command;
    command_t *current;

    if (script != NULL) {
        if (script->file != NULL)
            fclose(script->file);
        command = script->commands;
        while (command != NULL) {
            current = command;
            command = command->next;
            free(current);
        }
        free(script->line);
        free(script);
    }
}

char *scriptLine(script_t *script)
{
    char *line = NULL;

    if (script != NULL)
        line = script->line;
    return line;
}

int scriptAdd(script_t *script, const char *name, script_func_t func, void *data)
{
    int ret = -1;
    command_t *command;
    command_t *last;

    if (script != NULL) {
        command = calloc(1, sizeof(*command));
        if (command != NULL) {
            if (name != NULL)
                strcpy(command->name, name);
            command->func = func;
            command->data = data;
            command->next = NULL;
            if (script->commands == NULL) {
                script->commands = command;
            } else {
                last = script->commands;
                while (last->next != NULL)
                    last = last->next;
                last->next = command;
            }
            ret = 0;
        }
    }
    return ret;
}

script_t *scriptCreate(unsigned size)
{
    script_t *script = malloc(sizeof(*script));

    if (script != NULL) {
        script->line = malloc(size);
        if (script->line == NULL) {
            free(script);
            script = NULL;
        } else {
            script->file = NULL;
            script->size = size;
            script->commands = NULL;
            script->state = 0;
            scriptAdd(script, "wait", commandWait, NULL);
            scriptAdd(script, "verbose", commandVerbose, NULL);
            scriptAdd(script, "trace", commandTrace, NULL);
        }
    }
    return script;
}

static unsigned char commandRun(script_t *script, char *name, char *args)
{
    command_t *command;
    unsigned char ret = 0;

    if (script != NULL && name != NULL && args != NULL) {
        command = script->commands;
        while (command != NULL) {
            if (strcmp(name, command->name) == 0) {
                command->func(name, args, command->data);
                ret = 1;
                break;
            }
            command = command->next;
        }
        if (ret == 0)
            TRACE_ERROR("Unknown script command '%s'", name);
    }
    return ret;
}

int scriptExecute(script_t *script, script_func_t func)
{
    int ret = 0;
    char *line;
    char *args;
    char *name;
    char *end;
    unsigned i;

    if (script != NULL) {
        line = script->line;
        for (i = 0; i < strlen(line); i++) {
            if (line[i] != ' ') {
                line += i;
                break;
            }
        }
        end = strchr(line, '#');
        if (end != NULL)
            *end = 0;
        if (*line != 0 && *line != '\n') {
            args = strchr(line, '(');
            if (args != NULL) {
                name = line;
                *args = 0;
                args++;
                end = strchr(args, ')');
                if (end != NULL) {
                    *end = ',';
                    if (strchr(line, ' ') != NULL) {
                        for (i = 0; i < strlen(line); i++) {
                            if (line[i] != ' ') {
                                name = line + i;
                                break;
                            }
                        }
                        for (i = 0; i < strlen(name); i++) {
                            if (name[i] == ' ') {
                                name[i] = 0;
                                break;
                            }
                        }
                    }
                    if (strchr(args, ' ') != NULL) {
                        for (i = 0; i < strlen(args); i++) {
                            if (args[i] != ' ') {
                                args += i;
                                break;
                            }
                        }
                    }
                    if (func == NULL) {
                        ret = commandRun(script, name, args);
                    } else {
                        func(name, args, NULL);
                        ret = 1;
                    }
                }
            }
        } else {
            ret = 1;
        }
    }
    return ret;
}

void scriptRun(script_t *script, const char *name)
{
    if (script != NULL && name != NULL) {
        script->file = fopen(name, "r");
        if (script->file != NULL) {
            TRACE_DEBUG1("Execute script file '%s'", name);
            script->state = SCRIPT_RUNNING;
            do {
                if (fgets(script->line, script->size, script->file) == NULL)
                    break;
                if (scriptExecute(script, NULL) == 0)
                    break;
            } while (script->state == SCRIPT_RUNNING);
            fclose(script->file);
            script->file = NULL;
            script->state = SCRIPT_TERMINATED;
            TRACE_DEBUG1("Script file '%s' terminated", name);
        } else {
            TRACE_DEBUG1("Script file '%s' not found", name);
        }
    }
}

int scriptInt(const char *args)
{
    int value = 0;
    char *text;
    char *p;

    if (args != NULL) {
        strcpy(numberBuf, args);
        text = numberBuf;
    } else {
        text = NULL;
    }
    p = strtok(text, ",");
    if (p != NULL)
        sscanf(p, "%i", &value);
    else if (args != NULL)
        sscanf(args, "%i", &value);
    return value;
}

int scriptNumber(const char *args)
{
    unsigned value = 0;
    char *text;
    char *p;

    if (args != NULL) {
        strcpy(numberBuf, args);
        text = numberBuf;
    } else {
        text = NULL;
    }
    p = strtok(text, ",");
    if (p != NULL)
        sscanf(p, "%u", &value);
    else if (args != NULL)
        sscanf(args, "%u", &value);
    return value;
}

unsigned scriptHex(const char *args)
{
    unsigned value = 0;
    char *text;
    char *p;

    if (args != NULL) {
        strcpy(numberBuf, args);
        text = numberBuf;
    } else {
        text = NULL;
    }
    p = strtok(text, ",");
    if (p != NULL)
        sscanf(p, "%x", &value);
    else if (args != NULL)
        sscanf(args, "%x", &value);
    return value;
}

char *scriptString(const char *args, char *buf)
{
    char *text;
    char *p;

    if (args != NULL) {
        strcpy(numberBuf, args);
        text = numberBuf;
    } else {
        text = NULL;
    }
    p = strtok(text, ",");
    if (p != NULL)
        sscanf(p, "%s", buf);
    else if (args != NULL)
        sscanf(args, "%s", buf);
    return buf;
}

void commandWait(const char *name, const char *args, void *data)
{
    unsigned ms = scriptNumber(args);

    TRACE_DEBUG1("Wait %u ms", ms);
    threadSleep(ms * 1000);
}

void commandVerbose(const char *name, const char *args, void *data)
{
    int level = scriptInt(args);

    traceSetLevel(trace, level);
    TRACE_DEBUG1("Verbose level %u", level);
}

void commandTrace(const char *name, const char *args, void *data)
{
    TRACE_DEBUG1("%s", args);
}
