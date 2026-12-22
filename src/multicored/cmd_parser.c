#include <stdlib.h>
#include "cmd_args.h"
#include "mc_log.h"

char **cmd_parser(char **argv, const char *text, int size)
{
    int sizes[64];
    int *s;
    int count = 0;
    const char *p = text;
    int len = 0;
    int i = 0;
    cmd_args_t *args;

    if (text == NULL)
        return NULL;
    s = sizes;
    while (1) {
        if (*p == '\t' || *p == ' ' || *p == '\0' || i >= size) {
            if (count > 63) {
                mc_print(0, "cmd_parser: too much args, arghhh!!!\n");
                exit(-1);
            }
            if (len != 0) {
                *s++ = len + 1;
                count++;
                len = 0;
            }
            if (*p == '\0' || i >= size)
                break;
        } else {
            len++;
        }
        p++;
        i++;
    }
    if (count == 0)
        return NULL;
    sizes[count] = 4;
    args = cmd_args_create(argv, count, sizes);
    if (args == NULL)
        return NULL;
    for (i = 0, p = text; *p != '\0' && i < size; i++, p++)
        args->state(args, *p);
    if (args->len != 0) {
        args->argv[args->argc][args->len] = '\0';
        args->argc++;
    }
    args->argv[args->argc] = NULL;
    return cmd_args_free(args, 0);
}
