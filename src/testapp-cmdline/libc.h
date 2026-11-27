#ifndef LIBC_H
#define LIBC_H

#include "qnx.h"

typedef unsigned int uintptr_t;

#define offsetof(type, member) ((size_t)&((type *)0)->member)

typedef struct {
    long *__va_next_o;
    long *__va_next_o_limit;
    float *__va_next_fp;
    float *__va_next_fp_limit;
    long *__va_next_stack;
} va_list;

#define va_start(AP, LASTARG)                                                                       \
    __extension__({                                                                                 \
        (AP).__va_next_fp = (float *)__builtin_saveregs();                                          \
        (AP).__va_next_fp_limit =                                                                   \
            ((AP).__va_next_fp + (__builtin_args_info(1) < 8 ? 8 - __builtin_args_info(1) : 0));    \
        (AP).__va_next_o = (long *)(AP).__va_next_fp_limit;                                         \
        (AP).__va_next_o_limit =                                                                    \
            ((AP).__va_next_o + (__builtin_args_info(0) < 4 ? 4 - __builtin_args_info(0) : 0));     \
        (AP).__va_next_stack = (long *)__builtin_next_arg(LASTARG);                                 \
    })
#define va_end(AP) ((void)0)

#define EOF (-1)

extern FILE _Stdin, _Stdout;
extern FILE *_Files[];
extern int _Multi_threaded;
#define stdin (&_Stdin)
#define stdout (&_Stdout)

#define getchar()                                                                                   \
    (_Multi_threaded || _Files[0]->_Next >= _Files[0]->_Rend ? fgetc(_Files[0]) : *_Files[0]->_Next++)
#define putchar(c)                                                                                  \
    (_Multi_threaded || _Files[1]->_Next >= _Files[1]->_Wend ? fputc(c, _Files[1])                  \
                                                             : (*_Files[1]->_Next++ = (c)))
#define putchar_unlocked(c)                                                                         \
    (_Files[1]->_Next >= _Files[1]->_Wend ? fputc(c, _Files[1]) : (*_Files[1]->_Next++ = (c)))
#define putc(c, fp)                                                                                 \
    (_Multi_threaded || (fp)->_Next >= (fp)->_Wend ? fputc(c, fp) : (*(fp)->_Next++ = (c)))

typedef struct {
    long long _Off __attribute__((__aligned__(8)));
    long _Wchar;
    char _State;
    char _Reserved[3];
} fpos_t;

extern FILE *fopen(const char *path, const char *mode);
extern int fclose(FILE *fp);
extern char *fgets(char *s, int n, FILE *fp);
extern int fgetc(FILE *fp);
extern int fputc(int c, FILE *fp);
extern int fflush(FILE *fp);
extern int fgetpos(FILE *fp, fpos_t *pos);
extern int fsetpos(FILE *fp, const fpos_t *pos);
extern int vprintf(const char *format, va_list ap);
extern int vfprintf(FILE *fp, const char *format, va_list ap);
extern void flockfile(FILE *fp);
extern void funlockfile(FILE *fp);

#define _XA 0x200
#define _XS 0x100
#define _BB 0x80
#define _CN 0x40
#define _DI 0x20
#define _LO 0x10
#define _PU 0x08
#define _SP 0x04
#define _UP 0x02
#define _XD 0x01

extern const short *_Ctype;
extern const short *_Tolotab;
#define isalpha(c) (_Ctype[(int)(c)] & (_LO | _UP | _XA))
#define isdigit(c) (_Ctype[(int)(c)] & _DI)
#define isprint(c) (_Ctype[(int)(c)] & (_DI | _LO | _PU | _SP | _UP | _XA))
#define isspace(c) (_Ctype[(int)(c)] & (_CN | _SP | _XS))
#define tolower(c) (_Tolotab[(int)(c)])

extern int strcmp(const char *s1, const char *s2);
extern int strcasecmp(const char *s1, const char *s2);
extern int strncasecmp(const char *s1, const char *s2, size_t n);
extern int stricmp(const char *s1, const char *s2);
extern char *strchr(const char *s, int c);
extern char *strcpy(char *dst, const char *src);
extern char *strerror(int errnum);
extern void *memset(void *s, int c, size_t n);
extern void *memmove(void *dst, const void *src, size_t n);
extern int memcmp(const void *s1, const void *s2, size_t n);
extern int atoi(const char *s);
extern long long strtoll(const char *s, char **end, int base);
extern int system(const char *cmd);
extern void exit(int status) __attribute__((__noreturn__));

#define ENOENT 2
#define EBADF 9
#define EOVERFLOW 79

#define SIGINT 2
#define SIGTERM 15
#define SIG_DFL ((void (*)(int))0)
#define SIG_BLOCK 0

typedef struct {
    long __bits[2];
} sigset_t;

extern int raise(int sig);
extern int sigfillset(sigset_t *set);

typedef int pthread_t;
typedef struct _pthread_attr pthread_attr_t;
extern int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*start)(void *), void *arg);
extern int pthread_join(pthread_t thread, void **value);
extern int pthread_sigmask(int how, const sigset_t *set, sigset_t *oset);

typedef unsigned long time_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

#define CLOCK_REALTIME 0

extern int clock_gettime(int id, struct timespec *tp);
extern unsigned delay(unsigned ms);

#define NCCS 40
#define VERASE 2
#define VKILL 3
#define VEOF 4
#define VEOL 5
#define VPREFIX 20
#define VSUFFIX 24
#define VLEFT 28
#define VRIGHT 29
#define VUP 30
#define VDOWN 31
#define VDEL 33
#define VHOME 36
#define VEND 37

#define OPOST 0x0001
#define ONLCR 0x0004

#define ICANON 0x0002
#define ECHO 0x0008
#define ECHOE 0x0010
#define ECHOK 0x0020
#define ECHONL 0x0040

#define TCSADRAIN 2

#define _PC_VDISABLE 8

struct termios {
    unsigned long c_iflag;
    unsigned long c_oflag;
    unsigned long c_cflag;
    unsigned long c_lflag;
    unsigned char c_cc[NCCS];
    unsigned long reserved[3];
    unsigned long c_ispeed;
    unsigned long c_ospeed;
};

extern int tcgetattr(int fd, struct termios *termios);
extern int tcsetattr(int fd, int action, const struct termios *termios);
extern long fpathconf(int fd, int name);

#endif
