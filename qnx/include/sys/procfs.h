#ifndef __PROCFS_H_INCLUDED
#define __PROCFS_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _DCMD_PROC_H_INCLUDED
#include _NTO_HDR_(sys/dcmd_proc.h)
#endif

#ifndef _SIGNAL_H_INCLUDED
#include _NTO_HDR_(signal.h)
#endif

#ifndef __SYSPAGE_H_INCLUDED
 #include _NTO_HDR_(sys/syspage.h)
#endif

#ifndef __DEBUG_H_INCLUDED
 #include _NTO_HDR_(sys/debug.h)
#endif

__BEGIN_DECLS

#include _NTO_HDR_(_pack64.h)

typedef struct syspage_entry	procfs_sysinfo;
typedef debug_process_t			procfs_info;
typedef debug_thread_t			procfs_status;
typedef debug_run_t				procfs_run;
typedef debug_break_t			procfs_break;
typedef debug_greg_t			procfs_greg;
typedef debug_fpreg_t			procfs_fpreg;
typedef debug_altreg_t			procfs_altreg;
typedef debug_irq_t				procfs_irq;
typedef debug_timer_t			procfs_timer;

typedef struct _procfs_signal {
	pthread_t					tid;
	_Int32t						signo;
	_Int32t						code;
	_Intptrt					value;
}							procfs_signal;

typedef struct _procfs_map_info {
	_Uint64t					vaddr;
	_Uint64t					size;
	_Uint32t					flags;
	dev_t						dev;
#if _FILE_OFFSET_BITS - 0 == 64
	off_t						offset;
	ino_t						ino;
#elif !defined(_FILE_OFFSET_BITS) || _FILE_OFFSET_BITS == 32
	off64_t						offset;
	ino64_t						ino;
#else
 #error _FILE_OFFSET_BITS value is unsupported
#endif
	_Int64t						reserved;
}							procfs_mapinfo;

typedef struct _procfs_debug_info {
	_Uint64t					vaddr;
	char						path[1];
}							procfs_debuginfo;

enum {
	REGSET_GPREGS = 0,
	REGSET_FPREGS,
	REGSET_ALTREGS,
	REGSET_PERFREGS,
};

typedef struct _procfs_regset {
	_Uint32t					id;
	char						buf[8192];
}							procfs_regset;

typedef struct _procfs_threadctl {
	_Uint32t					tid;
	_Int32t						cmd;
	char						data[1024];
}							procfs_threadctl;






#define DCMD_PROC_SYSINFO		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 0, procfs_sysinfo)





#define DCMD_PROC_INFO			__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 1, procfs_info)









#define DCMD_PROC_MAPINFO		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 2, procfs_mapinfo)














#define DCMD_PROC_MAPDEBUG		__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 3, procfs_debuginfo)








#define DCMD_PROC_MAPDEBUG_BASE	__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 3, procfs_debuginfo)







#define DCMD_PROC_SIGNAL		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 4, procfs_signal)






#define DCMD_PROC_STOP			__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 5, procfs_status)







#define DCMD_PROC_WAITSTOP		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 6, procfs_status)





#define DCMD_PROC_STATUS		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 7, procfs_status)









#define DCMD_PROC_TIDSTATUS		__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 7, procfs_status)








#define DCMD_PROC_CURTHREAD		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 8, pthread_t)










#define DCMD_PROC_RUN			__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 9, procfs_run)





#define DCMD_PROC_GETGREG		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 10, procfs_greg)






#define DCMD_PROC_SETGREG		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 11, procfs_greg)





#define DCMD_PROC_GETFPREG		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 12, procfs_fpreg)






#define DCMD_PROC_SETFPREG		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 13, procfs_fpreg)






#define DCMD_PROC_BREAK			__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 14, procfs_break)






#define DCMD_PROC_FREEZETHREAD	__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 15, pthread_t)






#define DCMD_PROC_THAWTHREAD	__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 16, pthread_t)








#define DCMD_PROC_EVENT			__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 17, struct sigevent)






#define DCMD_PROC_SET_FLAG		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 18, _Uint32t)






#define DCMD_PROC_CLEAR_FLAG	__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 19, _Uint32t)


#define DCMD_PROC_PAGEDATA		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 20, procfs_mapinfo)





#define DCMD_PROC_GETALTREG		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 21, procfs_fpreg)






#define DCMD_PROC_SETALTREG		__DIOT(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 22, procfs_fpreg)





#define DCMD_PROC_TIMERS		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 23, procfs_timer)





#define DCMD_PROC_IRQS		__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 24, procfs_irq)


#define DCMD_PROC_GETREGSET		__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 25, procfs_regset)


#define DCMD_PROC_SETREGSET		__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 26, procfs_regset)


#define DCMD_PROC_THREADCTL		__DIOTF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 27, procfs_threadctl)






#define DCMD_PROC_GET_BREAKLIST	__DIOF(_DCMD_PROC, __PROC_SUBCMD_PROCFS + 28, procfs_break)

#include _NTO_HDR_(_packpop.h)

__END_DECLS

#endif




















