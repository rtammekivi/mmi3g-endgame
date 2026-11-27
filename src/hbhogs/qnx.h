#ifndef QNX_H
#define QNX_H

#define NULL 0

typedef unsigned int size_t;
typedef int off_t;
typedef int pid_t;
typedef int clockid_t;
typedef unsigned long long _Uint64t __attribute__((__aligned__(8)));

extern "C" {

extern char *optarg;
extern const short *_Ctype;

struct dirent {
    int d_ino;
    int d_ino_hi;
    off_t d_offset;
    off_t d_offset_hi;
    short d_reclen;
    short d_namelen;
    char d_name[1];
};
typedef struct _dir DIR;

struct sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

int printf(const char *format, ...);
int sprintf(char *s, const char *format, ...);
void exit(int status) __attribute__((__noreturn__));
long strtol(const char *s, char **end, int base);
int atoi(const char *s);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
char *strrchr(const char *s, int c);
size_t strlen(const char *s);
void *memset(void *s, int c, size_t n);
void *malloc(size_t size);
void free(void *p);
void qsort(void *base, size_t n, size_t size, int (*compar)(const void *, const void *));
int getopt(int argc, char *const argv[], const char *optstring);
DIR *opendir(const char *name);
struct dirent *readdir(DIR *dir);
void rewinddir(DIR *dir);
int closedir(DIR *dir);
int open(const char *path, int oflag, ...);
int close(int fd);
int read(int fd, void *buf, size_t n);
off_t lseek(int fd, off_t offset, int whence);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
unsigned int delay(unsigned int ms);
int ClockId(pid_t pid, int tid);
int ClockTime(clockid_t id, const _Uint64t *_new, _Uint64t *old);
int SchedSet(pid_t pid, int tid, int policy, const struct sched_param *param);

#define _UP 0x02
#define _SP 0x04
#define _PU 0x08
#define _LO 0x10
#define _DI 0x20
#define _XA 0x200
#define _Getchrtype(x) _Ctype[(int)(x)]

inline int isprint(int _Ch)
{
    return (_Getchrtype(_Ch) & (_DI|_LO|_PU|_SP|_UP|_XA));
}

}

inline const char *rindex(const char *_Src, int _Cnt)
{
    const char *_Ptr = strrchr(_Src, _Cnt);
    return _Ptr;
}

#define O_RDONLY 0
#define SEEK_SET 0
#define CLOCK_MONOTONIC 2
#define SCHED_NOCHANGE 0

#define DCMD_PROC_INFO 0x41100801
#define DCMD_PROC_MAPDEBUG_BASE 0x40100803
#define DCMD_PROC_TIDSTATUS 0xc0e00807

typedef struct {
    int pid;
    int parent;
    unsigned int flags;
    unsigned int umask;
    int child;
    int sibling;
    int pgrp;
    int sid;
    _Uint64t base_address;
    _Uint64t initial_stack;
    int uid;
    int gid;
    int euid;
    int egid;
    int suid;
    int sgid;
    unsigned int sig_ignore[2];
    unsigned int sig_queue[2];
    unsigned int sig_pending[2];
    unsigned int num_chancons;
    unsigned int num_fdcons;
    unsigned int num_threads;
    unsigned int num_timers;
    _Uint64t start_time;
    _Uint64t utime;
    _Uint64t stime;
    _Uint64t cutime;
    _Uint64t cstime;
    unsigned char priority;
    unsigned char reserved[127];
} procfs_info;

typedef struct {
    _Uint64t vaddr;
    char path[264];
} procfs_debuginfo;

typedef struct {
    pid_t pid;
    int tid;
    unsigned int flags;
    unsigned short why;
    unsigned short what;
    _Uint64t ip;
    _Uint64t sp;
    _Uint64t stkbase;
    _Uint64t tls;
    unsigned int stksize;
    unsigned int tid_flags;
    unsigned char priority;
    unsigned char real_priority;
    unsigned char policy;
    unsigned char state;
    unsigned char rest[164];
} procfs_status;

struct thread_local_storage {
    void (*exitfunc)(void *);
    void *arg;
    int *errptr;
    int errval;
    unsigned int flags;
    int pid;
    int tid;
    unsigned int owner;
    void *stackaddr;
    unsigned int reserved1;
    unsigned int numkeys;
    void **keydata;
    void *cleanup;
    void *spare[3];
};

#endif
