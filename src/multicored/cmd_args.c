#include <stdlib.h>
#include <string.h>
#include "cmd_args.h"
#include "mc_log.h"

int cmd_args_end(cmd_args_t *args, char c)
{
    return 0;
}

int cmd_args_store(cmd_args_t *args, char c)
{
    if (c == '\t' || c == ' ' || c == '\r' || c == '\n') {
        args->argv[args->argc][args->len] = '\0';
        args->state = args->start;
        args->argc++;
        args->len = 0;
    } else {
        args->argv[args->argc][args->len] = c;
        args->len++;
    }
    return 0;
}

int cmd_args_start(cmd_args_t *args, char c)
{
    args->state = args->store;
    return args->state(args, c);
}

char **cmd_args_free(cmd_args_t *args, int all)
{
    char **argv = NULL;
    int i = 0;

    if (args == NULL)
        return NULL;
    if (!all)
        argv = args->argv;
    if (args->argv != NULL && all) {
        for (i = 0; i < args->argc; i++)
            if (args->argv[i] != NULL)
                free(args->argv[i]);
        free(args->argv);
    }
    free(args);
    return argv;
}

cmd_args_t *cmd_args_create(char **argv, int count, int *sizes)
{
    cmd_args_t *args = malloc(sizeof(*args));
    int i = 0;

    if (args == NULL)
        return NULL;
    if (argv == NULL) {
        args->argv = malloc((count + 1) * sizeof(char *));
        if (args->argv == NULL) {
            free(args);
            return NULL;
        }
        for (; i <= count; i++) {
            if ((args->argv[i] = malloc(sizes[i] + 1)) == NULL) {
                cmd_args_free(args, 1);
                return NULL;
            }
            args->argv[i][0] = '\0';
        }
    } else {
        args->argv = argv;
    }
    args->start = cmd_args_start;
    args->store = cmd_args_store;
    args->end = cmd_args_end;
    args->state = args->start;
    args->error = 0;
    args->len = 0;
    args->argc = 0;
    args->quoted = 0;
    strcpy(args->quote, "");
    return args;
}
