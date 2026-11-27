



















#ifndef _PROCESS_H_INCLUDED
#define _PROCESS_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if defined(__PID_T)
typedef __PID_T		pid_t;
#undef __PID_T
#endif

#if defined(__EXT_PCDOS)
#define P_WAIT      0
#define P_NOWAIT    1
#define P_OVERLAY   2
#define P_NOWAITO   3
#endif

__BEGIN_DECLS

#if defined(__EXT_POSIX1_198808)
void             _exit( int __status ) __attribute__((__noreturn__));
extern int execl( const char *__path, const char *__arg0, ... );
extern int execle( const char *__path, const char *__arg0, ... );
extern int execlp( const char *__file, const char *__arg0, ... );
extern int execv( const char *__path, char * const __argv[] );
extern int execve( const char *__path, char * const __argv[], char * const __envp[] );
extern int execvp( const char *__file, char * const __argv[] );
extern pid_t    fork(void);
extern pid_t    getpgrp( void );
extern pid_t    getpid(void);
extern pid_t    getppid( void );
extern int      setpgid( pid_t __pid, pid_t __pgroupid );
#endif

#if defined(__EXT_XOPEN_EX)
extern pid_t	vfork(void);
#endif

#if defined(__EXT_POSIX1_199506)
extern int	pthread_atfork(void (*prepare)(void), void (*parent)(void), void (*child)(void));
#endif





#if defined(__EXT_QNX)
void             __exit( int __status ) __attribute__((__noreturn__));
extern int execlpe( const char *__file, const char *__arg0, ... );
extern int execvpe( const char *__file, char * const __argv[], char * const __envp[] );
extern int gettid(void);
extern char *_cmdname(char *__name);
extern int _cmdfd(void);
#endif

#if defined(__EXT_PCDOS)
extern int spawnl(int __mode, const char *__path, const char *__arg0,...);
extern int spawnle(int __mode, const char *__path, const char *__arg0,...);
extern int spawnlp(int __mode, const char *__path, const char *__arg0,...);
extern int spawnlpe(int __mode, const char *__path, const char *__arg0,...);
extern int spawnv(int __mode, const char *__path, char * const __argv[]);
extern int spawnve(int __mode, const char *__path, char * const __argv[], char * const __envp[]);
extern int spawnvp(int __mode, const char *__path, char * const __argv[]);
extern int spawnvpe(int __mode, const char *__path, char * const __argv[], char * const __envp[]);
#endif

__END_DECLS

#endif


