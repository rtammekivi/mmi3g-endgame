#ifndef QNX_H
#define QNX_H

typedef long time_t;
typedef int clockid_t;
typedef unsigned int size_t;
typedef long off_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    long tm_gmtoff;
    const char *tm_zone;
};

#define NULL ((void *)0)
#define CLOCK_REALTIME 0
#define O_RDWR 2
#define PROT_READ 0x100
#define MAP_SHARED 1
#define MAP_FAILED ((void *)-1)
#define ENOENT 2
#define EIO 5

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

extern int printf(const char *format, ...);
extern struct tm *localtime(const time_t *timer);
extern time_t time(time_t *tloc);
extern void tzset(void);
extern int clock_gettime(clockid_t clock_id, struct timespec *tp);
extern int shm_open(const char *name, int oflag, ...);
extern void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off);
extern int munmap(void *addr, size_t len);
extern int close(int fd);

#endif
