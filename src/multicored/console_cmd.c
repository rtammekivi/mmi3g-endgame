#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "mc_log.h"
#include "cmd_args.h"
#include "conf_parser.h"

typedef struct commands {
    int count;
    int f4;
    char *names[32];
    int (*handlers[32])(const char *arg, const char *arg2, int last);
    int f108[32];
    int f188[32];
} commands_t;

typedef struct console {
    int (*parse)(struct console *con, char c);
    int (*parse_command)(struct console *con, char c);
    int (*current)(struct console *con, char c);
    char buf[0x400];
    unsigned int length;
    conf_parser_t *parser;
} console_t;

extern commands_t commands __asm__("d_08060070");
extern console_t *console __asm__("d_080606c4");
extern unsigned int mc_signals __asm__("d_08060360");

unsigned int verbose_parse(unsigned int *flags, const char *options, int single) __asm__("FUN_0804bb60");
int cmd_verbosity(const char *arg, const char *arg2, int last) __asm__("FUN_08057dc0");
int cmd_vopts(const char *arg, const char *arg2, int last) __asm__("FUN_08057e40");
int cmd_list(const char *arg, const char *arg2, int last) __asm__("FUN_08057f60");
int console_parse(console_t *con, char c) __asm__("FUN_08058020");
int console_parse_command(console_t *con, char c) __asm__("FUN_08058340");
int console_init(void) __asm__("FUN_08058460");
int console_shift(char *buf, int size, int n) __asm__("FUN_08058560");
int console_input(console_t *con, char *buf, int size) __asm__("FUN_08058600");
int console_run_file(const char *path) __asm__("FUN_08058720");

int cmd_verbosity(const char *arg, const char *arg2, int last)
{
    unsigned int level;

    if (arg != NULL) {
        level = strtoul(arg, NULL, 10);
        if (level <= 4)
            mc_verbosity = level;
        else
            mc_print(0, "verbosity must be between 0-%d\n", 4);
    }
    mc_print(0, "verbosity %d, scope 0x%08x\n", mc_verbosity, mc_scope);
    return 0;
}

int cmd_vopts(const char *arg, const char *arg2, int last)
{
    const char *p = NULL;
    unsigned int flags = 0;

    if (arg != NULL && arg2 != NULL) {
        if (strncmp("set", arg, 3) == 0) {
            verbose_parse(&mc_scope, arg2, 0);
        } else if (strncmp("unset", arg, 3) == 0) {
            for (p = arg2; *p != '\0'; p++) {
                verbose_parse(&flags, p, 1);
                MC_DEBUG(0, 0x100000, "unset flg 0x%08x\n", flags);
                if (flags & mc_scope)
                    mc_scope ^= flags;
                flags = 0;
            }
        }
    }
    mc_print(0, "verbosity %d, scope 0x%08x\n", mc_verbosity, mc_scope);
    return 0;
}

int cmd_list(const char *arg, const char *arg2, int last)
{
    char buf[0x80];
    int n;
    int i;

    n = snprintf(buf, 0x80, "cmds avail:");
    for (i = 0; i < 32; i++) {
        if (commands.names[i] != NULL) {
            n += snprintf(buf + n, 0x80 - n, "%s,", commands.names[i]);
            if (n > 0x7e) {
                n = 0x7f;
                break;
            }
        }
    }
    buf[n - 1] = '\n';
    buf[n] = '\0';
    mc_print(0, "%s", buf);
    return 0;
}

int console_parse(console_t *con, char c)
{
    char **argv;
    unsigned int length;
    int argc;
    int j;
    int i = 0;

    if (c == '{') {
        MC_DEBUG(3, 0x100000, "start parsing command\n");
        console->parser = conf_parser_create();
        console->current = console_parse_command;
        return console->current(con, '{');
    }
    if (con->length > sizeof(con->buf) - 1) {
        MC_DEBUG(0, 0x100000, "command too long (max %d), skipped\n", sizeof(con->buf));
        con->length = 0;
        return 0;
    }
    con->buf[con->length] = c;
    length = con->length + 1;
    if (c == '\r' || c == '\n') {
        if (length > 1) {
            con->length = length;
            argv = cmd_parser(NULL, con->buf, con->length);
            for (argc = 0; argv[argc] != NULL; argc++)
                ;
            for (; commands.names[i] != NULL; i++) {
                if (commands.names[i] != NULL && strcmp(commands.names[i], argv[0]) == 0) {
                    if (argv[1] != NULL) {
                        MC_DEBUG(1, 0x100000, "cmd 1: %s\n", argv[1]);
                        if (argv[2] != NULL) {
                            MC_DEBUG(1, 0x100000, "cmd 2: %s\n", argv[2]);
                            commands.handlers[i](argv[1], argv[2], 0);
                        } else {
                            commands.handlers[i](argv[1], NULL, 0);
                        }
                    } else {
                        commands.handlers[i](NULL, NULL, 0);
                    }
                    break;
                }
            }
            for (j = 0; argv[j] != NULL; j++)
                free(argv[j]);
            free(argv);
            con->length = 0;
        } else {
            con->length = 0;
        }
    } else {
        con->length = length;
    }
    return 0;
}

int console_parse_command(console_t *con, char c)
{
    switch (console->parser->state(console->parser, c)) {
    case 1:
        MC_DEBUG(3, 0x100000, "end parsing command\n");
        console->current = console_parse;
        conf_parser_commit(console->parser);
        console->parser = NULL;
        mc_signals |= 0x6000;
        break;
    case -1:
        mc_print(0, "ERROR parsing command!\n");
        console->current = console_parse;
        free(console->parser);
        console->parser = NULL;
        break;
    }
    return 0;
}

int console_init(void)
{
    console = malloc(sizeof(*console));
    console->parse = console_parse;
    console->parse_command = console_parse_command;
    console->current = console_parse;
    console->length = 0;
    console->parser = NULL;
    commands.count = 0;
    commands.f4 = 0;
    memset(commands.names, 0, sizeof(commands.names));
    memset(commands.handlers, 0, sizeof(commands.handlers));
    memset(commands.f108, 0, sizeof(commands.f108));
    memset(commands.f188, 0, sizeof(commands.f188));
    commands.handlers[commands.count] = cmd_list;
    commands.names[commands.count] = strdup("list");
    commands.count++;
    commands.handlers[commands.count] = cmd_verbosity;
    commands.names[commands.count] = strdup("verbosity");
    commands.count++;
    commands.handlers[commands.count] = cmd_vopts;
    commands.names[commands.count] = strdup("vopts");
    commands.count++;
    return 0;
}

int console_shift(char *buf, int size, int n)
{
    int i;
    int rest = size - n;

    for (i = 0; i <= rest; i++) {
        buf[i] = buf[i + n];
        MC_DEBUG(3, 0x100000, "< %c (%02x)\n", buf[i], buf[i]);
    }
    return rest;
}

int console_input(console_t *con, char *buf, int size)
{
    int i;
    int n;
    int back;

    i = 0;
    while (i < size) {
        if (buf[i] != 3) {
            if (buf[i] == 8) {
                if (i > 0) {
                    n = 2;
                    back = 1;
                } else {
                    n = 1;
                    back = 0;
                }
                console_shift(&buf[i - back], size - i, n);
                size -= n;
                if (i > 0)
                    i--;
            } else {
                i++;
            }
        } else {
            buf += i + 1;
            size -= i + 1;
            i = 0;
        }
    }
    for (i = 0; i < size; i++) {
        MC_DEBUG(3, 0x100000, "! %c\n", buf[i]);
        console->current(console, buf[i]);
    }
    return i;
}

int console_run_file(const char *path)
{
    char buf[0x400];
    struct stat st;
    int total = 0;
    int fd;
    int n;

    fd = open(path, O_RDONLY);
    if (fd < 0)
        return -1;
    if (fstat(fd, &st) < 0) {
        close(fd);
        return -1;
    }
    while (total < st.st_size) {
        n = read(fd, buf, sizeof(buf));
        if (n < 0) {
            close(fd);
            return -1;
        }
        total += n;
        console_input(NULL, buf, n);
    }
    close(fd);
    return 0;
}
