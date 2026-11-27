#ifndef QNX_H
#define QNX_H

#define NULL ((void *)0)

typedef unsigned int size_t;
typedef int mode_t;

typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())
#define ENOENT 2

extern char *optarg;

#define O_RDONLY 0

int printf(const char *format, ...);
int fprintf(FILE *fp, const char *format, ...);
int snprintf(char *s, size_t n, const char *format, ...);
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void *memset(void *s, int c, size_t n);
long strtol(const char *s, char **end, int base);
int system(const char *cmd);
void exit(int status);
unsigned sleep(unsigned seconds);
int open(const char *path, int oflag, ...);
int mkdir(const char *path, mode_t mode);
int getopt(int argc, char *const argv[], const char *optstring);
int getsubopt(char **optionp, char *const *tokens, char **valuep);

#endif
