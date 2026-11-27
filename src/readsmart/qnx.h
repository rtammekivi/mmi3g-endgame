#ifndef QNX_H
#define QNX_H

#include <stdarg.h>

#define NULL ((void *)0)

typedef unsigned int size_t;
typedef int pid_t;

typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

extern char *__progname;
extern char *optarg;

#define O_RDONLY 0

#define SIGHUP 1
#define SIGINT 2
#define SIGQUIT 3
#define SIGABRT 6
#define SIGALRM 14
#define SIGTERM 15
#define SIG_ERR ((void (*)(int))-1)

#define _SLOG_CRITICAL 1
#define _SLOG_ERROR 2
#define _SLOG_WARNING 3
#define _SLOG_INFO 5

int printf(const char *format, ...);
int fprintf(FILE *fp, const char *format, ...);
void perror(const char *s);
char *strerror(int errnum);
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, size_t n);
int strncmp(const char *a, const char *b, size_t n);
void *memset(void *s, int c, size_t n);
void *memcpy(void *d, const void *s, size_t n);
void *malloc(size_t size);
void free(void *p);
void exit(int status) __attribute__((__noreturn__));
unsigned sleep(unsigned seconds);
pid_t getpid(void);
int open(const char *path, int oflag, ...);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
int getopt(int argc, char *const argv[], const char *optstring);
void (*signal(int sig, void (*func)(int)))(int);
int slogb(int code, int severity, void *data, int size);
int slogi(int code, int severity, int nargs, ...);
int vslogf(int code, int severity, const char *fmt, va_list ap);

#endif
