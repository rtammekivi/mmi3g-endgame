#ifndef CMD_ARGS_H
#define CMD_ARGS_H

typedef struct cmd_args {
    int (*start)(struct cmd_args *args, char c);
    int (*store)(struct cmd_args *args, char c);
    int (*end)(struct cmd_args *args, char c);
    int (*state)(struct cmd_args *args, char c);
    int error;
    int reserved;
    char **argv;
    int quoted;
    char quote[4];
    int len;
    unsigned int argc;
} cmd_args_t;

int cmd_args_end(cmd_args_t *args, char c) __asm__("FUN_080441a0");
int cmd_args_store(cmd_args_t *args, char c) __asm__("FUN_080441c0");
int cmd_args_start(cmd_args_t *args, char c) __asm__("FUN_08044220");
char **cmd_args_free(cmd_args_t *args, int all) __asm__("FUN_08044240");
cmd_args_t *cmd_args_create(char **argv, int count, int *sizes) __asm__("FUN_080442e0");
char **cmd_parser(char **argv, const char *text, int size) __asm__("FUN_080443e0");

#endif
