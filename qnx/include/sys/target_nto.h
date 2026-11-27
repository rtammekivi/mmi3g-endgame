




















#ifndef __TARGET_NTO_H_INCLUDED
#define __TARGET_NTO_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#error sys/target_nto.h should not be included directly.
#endif

#define _NULL		0

#undef __ID_T
#define __ID_T		_INT32

#undef __PID_T
#define __PID_T		_INT32

#undef __UID_T
#define __UID_T		_INT32

#undef __GID_T
#define __GID_T		_INT32

#undef __WCHAR_T
#if defined (__cplusplus)
#define __WCHAR_T	wchar_t
#else
#define __WCHAR_T	_Uint32t
#endif

#undef __WINT_T
#define __WINT_T	_Wchart

#define _WCMIN		0
#define _WCMAX		0x7fffffff

#undef __OFF_T
#undef __INO_T
#undef __BLKCNT_T
#undef __FSBLKCNT_T
#undef __FSFILCNT_T
#if _FILE_OFFSET_BITS - 0 == 64
#define __OFF_T			_Int64t
#define __INO_T			_Int64t
#define __BLKCNT_T		_Uint64t
#define __FSBLKCNT_T	_Uint64t
#define __FSFILCNT_T	_Uint64t
#define __OFF_BITS__	64
#elif !defined _FILE_OFFSET_BITS || _FILE_OFFSET_BITS - 0 == 32
#define __OFF_T			_Int32t
#define __INO_T			_Int32t
#define __BLKCNT_T		_Uint32t
#define __FSBLKCNT_T	_Uint32t
#define __FSFILCNT_T	_Uint32t
#define __OFF_BITS__	32
#else
#error _FILE_OFFSET_BITS value is unsupported
#endif

#undef __SOCKLEN_T
#define __SOCKLEN_T		_Int32t

#undef __SA_FAMILY_T
#define __SA_FAMILY_T		_Uint8t

#undef __OFF64_T
#define __OFF64_T		_Int64t

#undef __INO64_T
#define __INO64_T		_Int64t

#undef __BLKCNT64_T
#define __BLKCNT64_T	_Uint64t

#undef __FSBLKCNT64_T
#define __FSBLKCNT64_T	_Uint64t

#undef __FSFILCNT64_T
#define __FSFILCNT64_T	_Uint64t

#undef __BLKSIZE_T
#define __BLKSIZE_T		_Uint32t

#undef __TIME_T
#define __TIME_T		_Uint32t

#undef __CLOCK_T
#define __CLOCK_T		_Uint32t

#undef __MODE_T
#define __MODE_T		_Uint32t

#undef __DEV__T
#define __DEV_T			_Uint32t

#undef __NLINK_T
#define __NLINK_T		_Uint32t

#undef __TIMER_T
#define __TIMER_T		int

#undef __CLOCKID_T
#define __CLOCKID_T		int

#undef __USECONDS_T
#define __USECONDS_T	_Uint32t

#undef __SUSECONDS_T
#define __SUSECONDS_T	_Int32t

#undef __KEY_T
#define __KEY_T			_Uint32t

#undef __PTHREAD_T
#define __PTHREAD_T		_Int32t

#undef __IOVEC_T
#define __IOVEC_T \
	struct iovec { \
		void *iov_base; \
		_Sizet iov_len; \
	}

#undef __MBSTATE_T
#define __MBSTATE_T \
	struct _Mbstatet {	  \
		_Wchart		_Wchar; \
		char		_State; \
		char		_Reserved[3]; \
	}

#undef __FPOS_T
#define __FPOS_T \
	struct _Fpost {		  \
	_Off64t				_Off; \
	_Mbstatet			_Wstate; \
	}

#undef _FPOSOFF
#define _FPOSOFF(fp)	((fp)._Off)








#undef __SYNC_T
#define __SYNC_T \
	struct _sync { \
		int			count;		  \
		unsigned	owner;		  \
	}

#undef __SYNC_ATTR_T
#define __SYNC_ATTR_T \
	struct _sync_attr { \
		int		protocol; \
		int		flags; \
		int		prioceiling;	  \
		int		clockid;		  \
		int		reserved[4]; \
	}




#undef __TIMESPEC
#define __TIMESPEC					\
	struct timespec {				\
	    _CSTD time_t	tv_sec;		\
	    long			tv_nsec;	\
    }

#undef __SCHED_PARAM_T
#if defined(__EXT_QNX)
#define __SCHED_PARAM_T \
	struct sched_param { \
		_INT32	sched_priority; \
		_INT32	sched_curpriority; \
		union {	\
			_INT32	reserved[8]; \
			struct {	\
				_INT32	__ss_low_priority;	\
				_INT32	__ss_max_repl;	\
				struct timespec		__ss_repl_period;	\
				struct timespec		__ss_init_budget;	\
			}			__ss;	\
		}			__ss_un;	\
	}
	#define sched_ss_low_priority	__ss_un.__ss.__ss_low_priority
	#define sched_ss_max_repl		__ss_un.__ss.__ss_max_repl
	#define sched_ss_repl_period	__ss_un.__ss.__ss_repl_period
	#define sched_ss_init_budget	__ss_un.__ss.__ss_init_budget
#else
#define __SCHED_PARAM_T \
	struct sched_param { \
		_INT32	sched_priority; \
		_INT32	sched_curpriority; \
		_INT32	spare[8]; \
	}
#endif




#undef __PTHREAD_ATTR_T
#define __PTHREAD_ATTR_T \
	struct _thread_attr { \
		int							flags; \
		_Sizet						stacksize; \
		void						*stackaddr; \
		void						(*exitfunc)(void *status); \
		int							policy; \
		struct sched_param			param; \
		unsigned					guardsize; \
		unsigned					prealloc; \
		int							spare[2]; \
	}





#undef __STACK_T
#define __STACK_T				\
	struct {					\
		void		*ss_sp;		\
		_Sizet		ss_size;	\
		int			ss_flags;	\
	}

#undef __SIGSET_T
#define __SIGSET_T		\
	struct {			\
		long bits[2];	\
	}

#undef __UCONTEXT_T
#define __UCONTEXT_T	struct __ucontext_t

#undef __WINSIZE_T
#define __WINSIZE_T		\
	struct winsize {	\
		unsigned short      ws_row;		\
	    unsigned short      ws_col;		\
		unsigned short      ws_xpixel;	\
		unsigned short      ws_ypixel;  \
	}



typedef _Int8t						_Intleast8t;
typedef _Uint8t						_Uintleast8t;
typedef _Int8t						_Intfast8t;
typedef _Uint8t						_Uintfast8t;

typedef _Int16t						_Intleast16t;
typedef _Uint16t					_Uintleast16t;
typedef _Int16t						_Intfast16t;
typedef _Uint16t					_Uintfast16t;

typedef _Int32t						_Intleast32t;
typedef _Uint32t					_Uintleast32t;
typedef _Int32t						_Intfast32t;
typedef _Uint32t					_Uintfast32t;

typedef _Int64t						_Intleast64t;
typedef _Uint64t					_Uintleast64t;
typedef _Int64t						_Intfast64t;
typedef _Uint64t					_Uintfast64t;

typedef _Int64t						_Intmaxt;
typedef _Uint64t					_Uintmaxt;







#if defined(__LITTLEENDIAN__)
#define _D0		3
#elif defined(__BIGENDIAN__)
#define _D0		0
#else
#error ENDIAN Not defined for system
#endif
#if __LONGDOUBLE_BITS__ == 64
#define _DLONG	0
#define _LBIAS	0x3fe
#define _LOFF	4
#elif __LONGDOUBLE_BITS__ == 80
#define _DLONG	1
#define _LBIAS	0x3ffe
#define _LOFF	15
#elif __LONGDOUBLE_BITS__ == 128
#define _DLONG	2
#define _LBIAS	0x3ffe
#define _LOFF	15
#error __LONGDOUBLE_BITS__ not a supported size
#endif


#define _DBIAS	0x3fe
#define _DOFF	4
#define _FBIAS	0x7e
#define _FOFF	7
#define _FRND	1


#define _BITS_BYTE	8
#define _C2			1
#if defined(__CHAR_SIGNED__)
#define _CSIGN		1
#elif defined(__CHAR_UNSIGNED__)
#define _CSIGN		0
#endif
#define _MBMAX		8

#define _MAX_EXP_DIG	8
#define _MAX_INT_DIG	32
#define _MAX_SIG_DIG	36

#if defined(__GNUC__) || defined(__INTEL_COMPILER)
	#define	__SECSTR(__sec, __s) __asm__(".section " #__sec ";.asciz \"" __s "\";.previous")
#endif


#endif


