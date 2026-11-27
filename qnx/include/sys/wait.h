

















#ifndef __WAIT_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if defined(__PID_T)
typedef __PID_T		pid_t;
#undef __PID_T
#endif

#if defined(__EXT_XOPEN_EX)

#ifndef _SIGNAL_H_INCLUDED
#include <signal.h>
#endif

#if defined(__ID_T)
typedef __ID_T		id_t;
#undef __ID_T
#endif

#endif




#define WUNTRACED	0x0004
#define WNOHANG     0x0040
#if defined(__EXT_XOPEN_EX) || defined(__EXT_UNIX_MISC)
#define WEXITED		0x0001
#define WSTOPPED	WUNTRACED
#define WCONTINUED	0x0008
#define WNOWAIT		0x0080
#endif
#if defined(__EXT_UNIX_MISC)
#define WTRAPPED	0x0002
#define WOPTMASK	(WEXITED|WUNTRACED|WCONTINUED|WNOHANG|WNOWAIT|WTRAPPED)

#define WCONTFLG	0xffff
#define WCOREFLG	0x0080
#define WSTOPFLG	0x007f
#define WSIGMASK	0x007f
#endif

#if defined(__EXT_XOPEN_EX)
typedef enum {
	P_ALL,
	P_PID,
	P_PGID
} idtype_t;
#endif




#define WIFEXITED(__status)		(((__status) & 0xff) == 0)
#define WEXITSTATUS(__status)	(((__status) >> 8) & 0xff)
#define WIFSIGNALED(__status)	(((__status) & 0xff) != 0 && ((__status) & 0xff00) == 0)
#define WTERMSIG(__status)		((__status) & 0x7f  )
#define WIFSTOPPED(__status)	(((__status) & 0xff) == 0x7f   && ((__status) & 0xff00) != 0)
#define WSTOPSIG(__status)		(((__status) >> 8) & 0xff)
#if defined(__EXT_XOPEN_EX)
#define WIFCONTINUED(__status)	(((__status) & 0xffff) == 0xffff  )
#endif
#if defined(__EXT_UNIX_MISC)
#define WCOREDUMP(__status)		((__status) & WCOREFLG)
#endif
#if defined(__EXT_QNX)
#define WIFSPAWNFAIL(__status)	0
#define WSPAWNERRNO(stat_val)	0
#endif




__BEGIN_DECLS

extern pid_t wait(int *__stat_loc);
extern pid_t waitpid(pid_t __pid, int *__stat_loc, int __options);
#if defined(__EXT_XOPEN_EX)
struct rusage;
extern pid_t wait3(int *__stat_loc, int __options, struct rusage *__resource_usage);
extern pid_t wait4(pid_t __pid, int *__stat_loc, int __options, struct rusage *__resource_usage);
extern int waitid(idtype_t __idtype, id_t __id, siginfo_t *__infop, int __options);
extern int __waitid_net(int nd, idtype_t idtype, id_t id, siginfo_t *infop, int options);
#endif


__END_DECLS

#define __WAIT_H_INCLUDED
#endif


