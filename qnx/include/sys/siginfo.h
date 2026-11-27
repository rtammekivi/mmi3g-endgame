

















#ifndef __SIGINFO_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define __SIGINFO_H_INCLUDED
#endif

#ifndef __SIGINFO_H_DECLARED
#define __SIGINFO_H_DECLARED

_STD_BEGIN

#if defined(__CLOCK_T)
typedef __CLOCK_T	clock_t;
#undef __CLOCK_T
#endif

#if defined(__TIME_T)
typedef __TIME_T	time_t;
#undef __TIME_T
#endif

_STD_END

#if defined(__PID_T)
typedef __PID_T		pid_t;
#undef __PID_T
#endif

#if defined(__UID_T)
typedef __UID_T		uid_t;
#undef __UID_T
#endif

#if defined(__TIMESPEC)
__TIMESPEC;
#undef __TIMESPEC
#endif

#if defined(__SCHED_PARAM_T)
typedef __SCHED_PARAM_T	sched_param_t;
#undef __SCHED_PARAM_T
#endif

#if defined(__PTHREAD_ATTR_T)
typedef __PTHREAD_ATTR_T	pthread_attr_t;
#undef __PTHREAD_ATTR_T
#endif

enum {
    SIGEV_NONE,
    SIGEV_SIGNAL,
    SIGEV_SIGNAL_CODE,
    SIGEV_SIGNAL_THREAD,
    SIGEV_PULSE,
    SIGEV_UNBLOCK,
    SIGEV_INTR,
	SIGEV_THREAD
};

#include <_pack64.h>

union sigval {
    int         sival_int;
    void       *sival_ptr;
};

struct sigevent {
	int				sigev_notify;
#if defined(__WATCOMC__) && !defined(NO_EXT_KEYS)
	union {
		int				sigev_signo;
		int				sigev_coid;
		int				sigev_id;
		void			(*sigev_notify_function)(union sigval);
	};
#else
	union {
		int				__sigev_signo;
		int				__sigev_coid;
		int				__sigev_id;
		void			(*__sigev_notify_function)(union sigval);
	}				__sigev_un1;
#define sigev_signo				__sigev_un1.__sigev_signo
#define sigev_coid				__sigev_un1.__sigev_coid
#define sigev_id				__sigev_un1.__sigev_id
#define sigev_notify_function	__sigev_un1.__sigev_notify_function
#endif
	union sigval	sigev_value;
#if defined(__WATCOMC__) && !defined(NO_EXT_KEYS)
	union {
		struct {
			short			sigev_code;
			short			sigev_priority;
		};
		pthread_attr_t	*sigev_notify_attributes;
	};
#else
	union {
		struct {
			short			__sigev_code;
			short			__sigev_priority;
		} __st;
		pthread_attr_t	*__sigev_notify_attributes;
	}				__sigev_un2;
#define sigev_notify_attributes	__sigev_un2.__sigev_notify_attributes
#define sigev_code				__sigev_un2.__st.__sigev_code
#define sigev_priority			__sigev_un2.__st.__sigev_priority
#endif
};


#ifdef __EXT_QNX





#define SIGEV_NONE_INIT(__e) (	\
	(__e)->sigev_notify = SIGEV_NONE)

#define SIGEV_SIGNAL_INIT(__e, __s)	(\
	(__e)->sigev_notify = SIGEV_SIGNAL, \
	(__e)->sigev_signo = (__s))

#define SIGEV_SIGNAL_VALUE_INIT(__e, __s, __v)	(\
	(__e)->sigev_notify = SIGEV_SIGNAL, \
	(__e)->sigev_signo = (__s),\
	(__e)->sigev_value.sival_ptr = (void *)(__v))

#define SIGEV_SIGNAL_CODE_INIT(__e, __s, __v, __c)	(\
	(__e)->sigev_notify = SIGEV_SIGNAL_CODE, \
	(__e)->sigev_signo = (__s), \
	(__e)->sigev_value.sival_ptr = (void *)(__v), \
	(__e)->sigev_code = (__c))

#define SIGEV_SIGNAL_THREAD_INIT(__e, __s, __v, __c)	(\
	(__e)->sigev_notify = SIGEV_SIGNAL_THREAD, \
	(__e)->sigev_signo = (__s), \
	(__e)->sigev_value.sival_ptr = (void *)(__v), \
	(__e)->sigev_code = (__c))

#define SIGEV_PULSE_INIT(__e, __f, __p, __c, __v)	(\
	(__e)->sigev_notify = SIGEV_PULSE, \
	(__e)->sigev_coid = (__f), \
	(__e)->sigev_priority = (__p), \
	(__e)->sigev_value.sival_ptr = (void *)(__v), \
	(__e)->sigev_code = (__c))

#define SIGEV_UNBLOCK_INIT(__e) (	\
	(__e)->sigev_notify = SIGEV_UNBLOCK)

#define SIGEV_INTR_INIT(__e) (	\
	(__e)->sigev_notify = SIGEV_INTR)

#define SIGEV_THREAD_INIT(__e, __f, __v, __a) (	\
	(__e)->sigev_notify = SIGEV_THREAD, \
	(__e)->sigev_notify_function = (__f), \
	(__e)->sigev_value.sival_ptr = (void *)(__v), \
	(__e)->sigev_notify_attributes = (__a))


#define SIGEV_TYPE_MASK		0x000000ff
#define SIGEV_FLAG_CRITICAL	0x00000100





#define SIGEV_SET_TYPE(__e, new_type) (__e)->sigev_notify = ((__e)->sigev_notify & ~SIGEV_TYPE_MASK) | new_type;





#define SIGEV_GET_TYPE(__e)  ((__e)->sigev_notify & SIGEV_TYPE_MASK)





#define SIGEV_MAKE_CRITICAL(__e)	((__e)->sigev_notify |= SIGEV_FLAG_CRITICAL)
#define SIGEV_CLEAR_CRITICAL(__e)   ((__e)->sigev_notify &= ~SIGEV_FLAG_CRITICAL)






#define SIGEV_PULSE_PRIO_INHERIT		(-1)

#endif


#define SI_FROMUSER(sip)	((sip)->si_code <= 0)
#define SI_FROMKERNEL(sip)	((sip)->si_code > 0)





#define SI_USER				0
#define SI_RESERVED1		(-1)
#define SI_QUEUE			(-2)
#define SI_TIMER			(-3)
#define SI_ASYNCIO			(-4)
#define SI_MESGQ			(-5)
#define SI_NOTIFY			(-6)
#define SI_IRQ				(-7)







#define SI_MINAVAIL			(-128)
#define SI_MAXAVAIL			(-64)

#define SI_NOINFO			127
#define SI_MAXSZ			126




#define ILL_ILLOPC	1
#define ILL_ILLOPN	2
#define ILL_ILLADR	3
#define ILL_ILLTRP	4
#define ILL_PRVOPC	5
#define ILL_PRVREG	6
#define ILL_COPROC	7
#define ILL_BADSTK	8
#define NSIGILL		8




#define SEGV_MAPERR	1
#define SEGV_ACCERR	2
#define SEGV_STKERR	3
#define SEGV_GPERR	4
#define SEGV_IRQERR	5
#define NSIGSEGV	5




#define BUS_ADRALN	1
#define BUS_ADRERR	2
#define BUS_OBJERR	3
#define NSIGBUS		3




#define CLD_EXITED	1
#define CLD_KILLED	2
#define CLD_DUMPED	3
#define CLD_TRAPPED	4
#define CLD_STOPPED	5
#define CLD_CONTINUED 6
#define NSIGCLD		6




#define TRAP_BRKPT	1
#define TRAP_TRACE	2
#define NSIGTRAP	2




#define	FPE_INTDIV	1
#define	FPE_INTOVF	2
#define	FPE_FLTDIV	3
#define	FPE_FLTOVF	4
#define	FPE_FLTUND	5
#define	FPE_FLTRES	6
#define	FPE_FLTINV	7
#define	FPE_FLTSUB	8
#define FPE_NOFPU	9
#define FPE_NOMEM	10
#define	NSIGFPE		10

typedef struct {
	int				si_signo;
	int				si_code;
	int				si_errno;
	union {
		int				__pad[7];
		struct {
			pid_t			__pid;
			union {
				struct {
					uid_t			__uid;
					union sigval	__value;
				}				__kill;
				struct {
					_CSTD clock_t	__utime;
					int				__status;
					_CSTD clock_t	__stime;
				}				__chld;
			}				__pdata;
		}				__proc;
		struct {
			int				__fltno;
			void			*__fltip;
			void			*__addr;
			int				__bdslot;
		}				__fault;
	}				__data;
}				siginfo_t;
#define si_pid		__data.__proc.__pid
#define si_value	__data.__proc.__pdata.__kill.__value
#define si_uid		__data.__proc.__pdata.__kill.__uid
#define si_status	__data.__proc.__pdata.__chld.__status
#define si_utime	__data.__proc.__pdata.__chld.__utime
#define si_stime	__data.__proc.__pdata.__chld.__stime
#define si_fltno	__data.__fault.__fltno
#define si_trapno	si_fltno
#define si_addr		__data.__fault.__addr
#define si_fltip	__data.__fault.__fltip
#define si_bdslot	__data.__fault.__bdslot

#include <_packpop.h>

#endif

#ifdef _STD_USING
using std::clock_t; using std::time_t;
#endif

#endif


