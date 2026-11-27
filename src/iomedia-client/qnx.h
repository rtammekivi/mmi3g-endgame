#ifndef QNX_H
#define QNX_H

typedef unsigned int size_t;
typedef int ssize_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;

typedef struct _Filet {
    unsigned short _Mode;
    unsigned char _Lockno;
    unsigned char _Idx;
    int _Handle;
    unsigned char *_Buf;
    unsigned char *_Bend;
    unsigned char *_Next;
    unsigned char *_Rend;
    unsigned char *_Wend;
    unsigned char *_Rback;
    char _opaque[48];
} FILE;

typedef struct iovec {
    void *iov_base;
    size_t iov_len;
} iov_t;

#define SETIOV(_iov, _addr, _len) ((_iov)->iov_base = (void *)(_addr), (_iov)->iov_len = (_len))

struct sigevent {
    int sigev_notify;
    int sigev_signo;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct _io_read {
    uint16_t type;
    uint16_t combine_len;
    int32_t nbytes;
    uint32_t xtype;
    uint32_t zero;
};

#define NULL ((void *)0)
#define EOK 0

#define O_WRONLY 0x0001
#define O_RDWR 0x0002
#define O_CREAT 0x0100
#define O_EXCL 0x0400

#define F_GETFD 1
#define F_SETFD 2
#define FD_CLOEXEC 1

#define EIO 5
#define EAGAIN 11
#define EINVAL 22
#define ERANGE 34
#define ENAMETOOLONG 78
#define EILSEQ 88

#define SIGUSR1 16
#define SIGEV_SIGNAL 1
#define SIGEV_UNBLOCK 5

#define DEVDIR_TO 0x80000000
#define DEVDIR_FROM 0x40000000

#define _IO_READ 0x101
#define _IO_XFLAG_NONBLOCK 0x4000
#define _IO_XFLAG_BLOCK 0x8000

#define _NOTIFY_ACTION_POLLARM 3
#define _NOTIFY_COND_INPUT 0x10000000

#define __SRCVERSION(id) __asm__(".section .ident\n\t.string \"" id "\"\n\t.previous")

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

extern FILE _Stderr;
#define stderr (&_Stderr)

extern char *optarg;
extern int optind;

extern int printf(const char *format, ...);
extern int fprintf(FILE *stream, const char *format, ...);
extern int snprintf(char *s, size_t n, const char *format, ...);
extern int puts(const char *s);
extern int fputs(const char *s, FILE *stream);
extern void perror(const char *s);
extern void *memcpy(void *dst, const void *src, size_t n);
extern size_t strlen(const char *s);
extern void *malloc(size_t size);
extern void *realloc(void *ptr, size_t size);
extern void free(void *ptr);
extern long strtol(const char *s, char **end, int base);
extern unsigned long strtoul(const char *s, char **end, int base);
extern int getopt(int argc, char *const argv[], const char *optstring);
extern void (*signal(int sig, void (*func)(int)))(int);
extern int pause(void);
extern int open(const char *path, int oflag, ...);
extern int close(int fd);
extern int fcntl(int fd, int cmd, ...);
extern int unlink(const char *path);
extern int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
extern int devctlv(int fd, int dcmd, int sparts, int rparts, const iov_t *sv, const iov_t *rv, int *info);
extern int ionotify(int fd, int action, int flags, const struct sigevent *event);
extern int MsgSend(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);

#endif
