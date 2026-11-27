#ifndef CMDLINE_H
#define CMDLINE_H

#include "libc.h"

#define CMD_NOLOG 0x0001
#define CMD_BLOCK 0x0002
#define CMD_API 0x0004

#define MAXARGS 10

struct arg {
    char *str;
    long long num;
};

struct cmd {
    const char *name;
    const char *args;
    int (*func)(int gfd, struct arg *args, const char *prefix);
    const char *help;
    int flags;
};

extern const struct cmd api_cmds[];

void evlog(const char *fmt, ...);
char *fmtclk(char *buf);

struct completion {
    char *line;
    unsigned pos;
    char *insert;
    unsigned short ndelete;
    unsigned short ninsert;
};

void line_begin(void);
void line_end(void);
void line_lock(void);
void line_unlock(void);
char *line_read(void (*complete)(struct completion *));
int line_readhistory(const char *path);
int line_savehistory(const char *path);

struct var {
    struct var *next;
    unsigned short namelen;
    char name[2];
};

void var_delset(struct var **set);
char *var_get(struct var **set, const char *name);
int var_set(struct var **set, const char *name, const char *value);

#endif
