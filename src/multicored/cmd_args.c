#include <stdlib.h>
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
