#ifndef QNX_H
#define QNX_H

#define NULL ((void *)0)

typedef unsigned int size_t;
typedef int ssize_t;
typedef int off_t;
typedef int pthread_t;

typedef struct {
    int _opaque[4];
    unsigned char *_Next;
    unsigned char *_Rend;
    int _rest[10];
} FILE;
extern FILE *_Files[];
extern int _Multi_threaded;
#define stdin (_Files[0])
#define getc(_fp) (_Multi_threaded || (_fp)->_Next >= (_fp)->_Rend ? fgetc(_fp) : *(_fp)->_Next++)
#define getchar() getc(stdin)

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())
#define EINTR 4
#define ENOMEM 12

extern char *optarg;
extern int optind;

#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_NONBLOCK 0x80

#define CLOCK_REALTIME 0
struct timespec {
    long tv_sec;
    long tv_nsec;
};

#define SIGHUP 1
#define SIGINT 2
#define SIGABRT 6
#define SIGBUS 10
#define SIGSEGV 11
#define SIGALRM 14
#define SIGTERM 15
#define SIG_DFL ((void (*)(int))0)
#define SIG_IGN ((void (*)(int))1)

#define PTHREAD_EXPLICIT_SCHED 2
#define SCHED_RR 2
typedef struct {
    int _opaque[19];
} pthread_attr_t;
struct sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

int printf(const char *format, ...);
int sprintf(char *s, const char *format, ...);
int sscanf(const char *s, const char *format, ...);
int fgetc(FILE *fp);
char *fgets(char *s, int n, FILE *fp);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *fp);
char *strerror(int errnum);
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
char *strchr(const char *s, int c);
char *strstr(const char *s, const char *t);
char *strtok(char *s, const char *sep);
void *calloc(size_t n, size_t size);
void free(void *p);
void exit(int status);
int open(const char *path, int oflag, ...);
int close(int fd);
ssize_t read(int fd, void *buf, size_t n);
ssize_t write(int fd, const void *buf, size_t n);
int devctl(int fd, int dcmd, void *data, size_t nbytes, int *info);
int usleep(unsigned int usec);
int clock_gettime(int clock_id, struct timespec *tp);
void (*signal(int sig, void (*func)(int)))(int);
int getopt(int argc, char *const argv[], const char *optstring);
int pthread_attr_init(pthread_attr_t *attr);
int pthread_attr_setinheritsched(pthread_attr_t *attr, int inherit);
int pthread_attr_setschedpolicy(pthread_attr_t *attr, int policy);
int pthread_attr_getschedparam(const pthread_attr_t *attr, struct sched_param *param);
int pthread_attr_setschedparam(pthread_attr_t *attr, const struct sched_param *param);
int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*func)(void *), void *arg);
int pthread_detach(pthread_t thread);
int pthread_join(pthread_t thread, void **value);

#endif
