#ifndef FLASHCTL_QNX_H
#define FLASHCTL_QNX_H

#define NULL ((void *)0)

typedef unsigned int size_t;
typedef long time_t;

struct stat {
    int st_ino;
    int st_ino_hi;
    int st_size;
    int st_size_hi;
    int st_dev;
    int st_rdev;
    int st_uid;
    int st_gid;
    time_t st_mtime;
    time_t st_atime;
    time_t st_ctime;
    int st_mode;
    int st_nlink;
    int st_blocksize;
    int st_nblocks;
    int st_blksize;
    int st_blocks;
    int st_blocks_hi;
};

typedef struct _iobuf FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern char *optarg;

#define O_RDONLY 0

#define _DCMD_F3S 0x09
#define __DIOTF(class, cmd, data) (0xc0000000 | (sizeof(data) << 16) | ((class) << 8) | (cmd))

#define _SLOG_SETCODE(major, minor) (((major) << 12) | (minor))
#define _SLOGC_FLASHCTL _SLOG_SETCODE(0x200, 0)
#define _SLOG_ERROR 3
#define _SLOG_INFO 5

int printf(const char *fmt, ...);
int fprintf(FILE *fp, const char *fmt, ...);
long strtol(const char *s, char **end, int base);
int getopt(int argc, char *const argv[], const char *optstring);
int open(const char *path, int oflag, ...);
int close(int fd);
int stat(const char *path, struct stat *buf);
unsigned int sleep(unsigned int seconds);
void exit(int status);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
int slogf(int code, int severity, const char *fmt, ...);

#endif
