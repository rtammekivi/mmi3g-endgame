#ifndef QNX_H
#define QNX_H

typedef unsigned int size_t;

typedef struct {
    int _opaque[20];
} FILE;

#define O_RDWR 2

#define _POSIX_DEVDIR_TO 0x80000000
#define _POSIX_DEVDIR_FROM 0x40000000
#define _POSIX_DEVDIR_TOFROM (_POSIX_DEVDIR_TO | _POSIX_DEVDIR_FROM)
#define _DCMD_MISC 0x05
#define __DIOF(class, cmd, data) ((sizeof(data) << 16) + ((class) << 8) + (cmd) + _POSIX_DEVDIR_FROM)
#define __DIOT(class, cmd, data) ((sizeof(data) << 16) + ((class) << 8) + (cmd) + _POSIX_DEVDIR_TO)
#define __DIOTF(class, cmd, data) ((sizeof(data) << 16) + ((class) << 8) + (cmd) + _POSIX_DEVDIR_TOFROM)

extern char *optarg;

int printf(const char *format, ...);
int puts(const char *s);
int putchar(int c);
FILE *fopen(const char *path, const char *mode);
char *fgets(char *buf, int n, FILE *fp);
int fclose(FILE *fp);
unsigned long strtoul(const char *s, char **end, int base);
void exit(int status) __attribute__((__noreturn__));
int open(const char *path, int oflag, ...);
int close(int fd);
int read(int fd, void *buf, size_t nbytes);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
int getopt(int argc, char *const argv[], const char *optstring);

#endif
