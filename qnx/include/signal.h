

















#ifndef _SIGNAL_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _SIGNAL_H_INCLUDED
#endif

#ifndef _SIGNAL_H_DECLARED
#define _SIGNAL_H_DECLARED

#ifndef __SIGINFO_H_INCLUDED
#include <sys/siginfo.h>
#endif

_C_STD_BEGIN

typedef int     sig_atomic_t;

_C_STD_END

#if defined(__PTHREAD_T)
typedef __PTHREAD_T	pthread_t;
#undef __PTHREAD_T
#endif

#if defined(__SIGSET_T)
typedef __SIGSET_T	sigset_t;
#undef __SIGSET_T
#endif

#if defined(__STACK_T)
typedef __STACK_T	stack_t;
#undef __STACK_T
#endif

#if defined(__UCONTEXT_T)
typedef __UCONTEXT_T	ucontext_t;
#undef __UCONTEXT_T
#endif

#include <_pack64.h>

#if defined(__cplusplus) || defined(__STRICT_ANSI__)
	#define _SIG_ARGS	int
#else
	#define _SIG_ARGS
#endif

struct sigaction {
#if defined(__WATCOMC__) && defined(__EXT)
	union {
		void		(*sa_handler)(_SIG_ARGS);
		void		(*sa_sigaction)(int, siginfo_t *, void *);
		};
#else
#define sa_handler		un._sa_handler
#define sa_sigaction	un._sa_sigaction
	union {
		void		(*_sa_handler)(_SIG_ARGS);
		void		(*_sa_sigaction)(int, siginfo_t *, void *);
		} un;
#endif
    int         sa_flags;
    sigset_t    sa_mask;
};

#define SIG_ERR             ((void(*)(_SIG_ARGS)) -1)
#define SIG_DFL             ((void(*)(_SIG_ARGS))  0)
#define SIG_IGN             ((void(*)(_SIG_ARGS))  1)
#define SIG_HOLD            ((void(*)(_SIG_ARGS))  2)

#define SIGHUP      1
#define SIGINT      2
#define SIGQUIT     3
#define SIGILL      4
#define SIGTRAP     5
#define SIGIOT      6
#define SIGABRT     6
#define SIGEMT      7
#define SIGDEADLK	7
#define SIGFPE      8
#define SIGKILL     9
#define SIGBUS      10
#define SIGSEGV     11
#define SIGSYS      12
#define SIGPIPE     13
#define SIGALRM     14
#define SIGTERM     15
#define SIGUSR1     16
#define SIGUSR2     17
#define SIGCHLD     18
#define SIGCLD      SIGCHLD
#define SIGPWR      19
#define SIGWINCH    20
#define SIGURG      21
#define SIGPOLL     22
#define SIGIO       SIGPOLL
#define SIGSTOP     23
#define SIGTSTP     24
#define SIGCONT     25
#define SIGTTIN     26
#define SIGTTOU     27
#define SIGVTALRM   28
#define SIGPROF     29
#define SIGXCPU     30
#define SIGXFSZ     31

#define _SIGMIN     1
#define _SIGMAX     64
#define NSIG        57
#define MAXSIG      64
#define SIGRTMIN    41
#define SIGRTMAX    56









#define SIGSELECT   (SIGRTMAX + 1)
#define SIGPHOTON   (SIGRTMAX + 2)


#define SIG_BLOCK   0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2
#define SIG_PENDING 5

#define SA_NOCLDSTOP    0x0001
#define SA_SIGINFO		0x0002
#define SA_RESETHAND	0x0004

#define SA_NODEFER		0x0010
#define SA_NOCLDWAIT	0x0020

#define SA_MASK			0x00ff

#define SS_ONSTACK		1
#define SS_DISABLE		2

struct sigstack {
	int       ss_onstack;
	void     *ss_sp;
};


struct timespec;

__BEGIN_DECLS

#if defined(__EXT_ANSIC_199012)
_C_STD_BEGIN
extern int raise( int __sig );
extern void (*signal( int __sig, void (*__func)(_SIG_ARGS) ))(_SIG_ARGS);
_C_STD_END
#endif

#if defined(__EXT_POSIX1_198808)
extern int kill( pid_t __pid, int __signum );
extern int sigaction( int __signo, const struct sigaction *__act, struct sigaction *__oact );
extern int sigaddset( sigset_t *__set, int __signo );
extern int sigdelset( sigset_t *__set, int __signo );
extern int sigemptyset( sigset_t *__set );
extern int sigfillset( sigset_t *__set );
extern int sigismember( const sigset_t *__set, int __signo );
extern int sigpending( sigset_t *__set );
extern int sigprocmask( int __how, const sigset_t *__set, sigset_t *__oset );
extern int sigsuspend( const sigset_t *sigmask );
#endif

#if defined(__EXT_POSIX1_199506)
extern int sigqueue( pid_t __pid, int __signum, const union sigval __val );
extern int sigwait( const sigset_t *__set, int *__sig );
extern int sigwaitinfo( const sigset_t *__sigmask, siginfo_t *__info );
extern int sigtimedwait(const sigset_t *__set, siginfo_t *__info, const struct timespec *__timeout);
#endif

#if defined(__EXT_QNX)
extern void __signalstub(void);
#endif

#if defined(__EXT_XOPEN_EX)
extern void (*bsd_signal(int __sig, void (*func)(int)))(int);
extern int killpg(pid_t __pgrp, int __signum);
extern int pthread_kill(pthread_t __thr, int __sig);
extern int pthread_sigmask(int __how, const sigset_t *__set, sigset_t *__oset);
extern int sigaltstack(const stack_t *__ss, stack_t *__oss);
extern int sighold(int __sig);
extern int sigignore(int __sig);
extern int siginterrupt(int __sig, int __flag);
extern int sigpause(int __sig);
extern int sigrelse(int __sig);
extern void (*sigset(int __sig, void (*__disp)(int)))(int);
extern int sigstack(struct sigstack *__ss, struct sigstack *__oss);
#endif

#if defined(__EXT_UNIX_HIST)
_C_STD_BEGIN
extern void (*signal(int __sig, void (*__func)() ))();
_C_STD_END
#endif

#if defined(__EXT_UNIX_MISC)
extern const char * const sys_siglist[];
extern const int sys_nsig;
#endif

#include <_packpop.h>

__END_DECLS

#endif

#ifdef _STD_USING
using std::sig_atomic_t; using std::raise; using std::signal;
#endif

#endif


