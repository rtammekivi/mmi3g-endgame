

















#ifndef __NEUTRINO_H_INCLUDED
#define __NEUTRINO_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef __TYPES_H_INCLUDED
#include _NTO_HDR_(sys/types.h)
#endif

#ifndef _SIGNAL_H_INCLUDED
#include _NTO_HDR_(signal.h)
#endif

 #ifndef _SCHED_H_INCLUDED
  #include _NTO_HDR_(sched.h)
#endif

#ifndef _TIME_H_INCLUDED
#include _NTO_HDR_(time.h)
#endif

#ifndef _LIMITS_H_INCLUDED
#include _NTO_HDR_(limits.h)
#endif

#ifndef __STORAGE_H_INCLUDED
#include _NTO_HDR_(sys/storage.h)
#endif

#ifndef __STATES_H_INCLUDED
#include _NTO_HDR_(sys/states.h)
#endif

#if defined(__SYNC_T)
typedef __SYNC_T		sync_t;
#undef __SYNC_T
#endif

#if defined(__SYNC_ATTR_T)
typedef __SYNC_ATTR_T	sync_attr_t;
#undef __SYNC_ATTR_T
#endif

#if defined(__SCHED_PARAM_T)
typedef __SCHED_PARAM_T	sched_param_t;
#undef __SCHED_PARAM_T
#endif

#if defined(__PTHREAD_ATTR_T)
typedef __PTHREAD_ATTR_T	pthread_attr_t;
#undef __PTHREAD_ATTR_T
#endif

#define _NTO_VERSION	632

#define SYSMGR_PID		1
#define SYSMGR_CHID		1
#define SYSMGR_COID		_NTO_SIDE_CHANNEL
#define SYSMGR_HANDLE	0

typedef struct intrspin {
	volatile unsigned	value;
} intrspin_t;

#include _NTO_CPU_HDR_(neutrino.h)

#include _NTO_HDR_(_pack64.h)

__BEGIN_DECLS

#define _NTO_TIMEOUT_RECEIVE		(1<<STATE_RECEIVE)
#define _NTO_TIMEOUT_SEND			(1<<STATE_SEND)
#define _NTO_TIMEOUT_REPLY			(1<<STATE_REPLY)
#define _NTO_TIMEOUT_SIGSUSPEND		(1<<STATE_SIGSUSPEND)
#define _NTO_TIMEOUT_SIGWAITINFO	(1<<STATE_SIGWAITINFO)
#define _NTO_TIMEOUT_NANOSLEEP		(1<<STATE_NANOSLEEP)
#define _NTO_TIMEOUT_MUTEX			(1<<STATE_MUTEX)
#define _NTO_TIMEOUT_CONDVAR		(1<<STATE_CONDVAR)
#define _NTO_TIMEOUT_JOIN			(1<<STATE_JOIN)
#define _NTO_TIMEOUT_INTR			(1<<STATE_INTR)
#define _NTO_TIMEOUT_SEM			(1<<STATE_SEM)

struct _msg_info {
	_Uint32t					nd;
	_Uint32t					srcnd;
	pid_t						pid;
	_Int32t						tid;
	_Int32t						chid;
	_Int32t						scoid;
	_Int32t						coid;
	_Int32t						msglen;
	_Int32t						srcmsglen;
	_Int32t						dstmsglen;
	_Int16t						priority;
	_Int16t						flags;
	_Uint32t					reserved;
};
#define _server_info	_msg_info
#define _NTO_MI_ENDIAN_BIG		0x00000001
#define _NTO_MI_ENDIAN_DIFF		0x00000002
#define _NTO_MI_NET_CRED_DIRTY	0x00000200
#define _NTO_MI_UNBLOCK_REQ		0x00000100

struct _cred_info {
	uid_t						ruid;
	uid_t						euid;
	uid_t						suid;
	gid_t						rgid;
	gid_t						egid;
	gid_t						sgid;
	_Uint32t					ngroups;
	gid_t						grouplist[__NGROUPS_MAX];
};

struct _client_info {
	_Uint32t					nd;
	pid_t						pid;
	pid_t						sid;
	_Uint32t					flags;
	struct _cred_info			cred;
};

#define _NTO_CI_ENDIAN_BIG		0x00000001
#define _NTO_CI_BKGND_PGRP		0x00000004
#define _NTO_CI_ORPHAN_PGRP		0x00000008
#define _NTO_CI_STOPPED			0x00000080

struct _vtid_info {
	_Int32t		tid;
	_Int32t		coid;
	_Int32t		priority;
	_Int32t		srcmsglen;
	_Int32t		keydata;
	_Int32t		srcnd;
	_Int32t		dstmsglen;
	_Int32t		zero;
};

#define _NTO_TIMER_SEARCH			0x00000001
#define _NTO_TIMER_RESET_OVERRUNS	0x00000002

#ifdef __TIMER_INFO
struct _timer_info __TIMER_INFO;
#undef __TIMER_INFO
#endif

struct _sighandler_info {
	siginfo_t			siginfo;
	void				(*handler)();
	void				*context;

};

struct _sched_info {
	int					priority_min;
	int					priority_max;
	_Uint64t			interval;
	int					priority_priv;
	int					reserved[11];
};

#define _NTO_TI_ACTIVE				0x00000001
#define _NTO_TI_ABSOLUTE			0x00000002
#define _NTO_TI_EXPIRED				0x00000004
#define _NTO_TI_TOD_BASED			0x00000008






#define _PULSE_TYPE				0
#define _PULSE_SUBTYPE			0
#define _PULSE_CODE_UNBLOCK		(-32)
#define _PULSE_CODE_DISCONNECT	(-33)
#define _PULSE_CODE_THREADDEATH	(-34)
#define _PULSE_CODE_COIDDEATH	(-35)
#define _PULSE_CODE_NET_ACK		(-36)
#define _PULSE_CODE_NET_UNBLOCK	(-37)
#define _PULSE_CODE_NET_DETACH	(-38)

#define _PULSE_CODE_MINAVAIL	0
#define _PULSE_CODE_MAXAVAIL	127

struct _pulse {
	_Uint16t					type;
	_Uint16t					subtype;
	_Int8t						code;
	_Uint8t						zero[3];
	union sigval				value;
	_Int32t						scoid;
};





#define _NTO_HARD_FLAGS_END		0x01




#define _NTO_PULSE_IF_UNIQUE	0x1000
#define _NTO_PULSE_REPLACE		0x2000




#define _NTO_PF_NOCLDSTOP		0x00000001
#define _NTO_PF_LOADING			0x00000002
#define _NTO_PF_TERMING			0x00000004
#define _NTO_PF_ZOMBIE			0x00000008
#define _NTO_PF_NOZOMBIE		0x00000010
#define _NTO_PF_FORKED			0x00000020
#define _NTO_PF_ORPHAN_PGRP		0x00000040
#define _NTO_PF_STOPPED			0x00000080
#define _NTO_PF_DEBUG_STOPPED	0x00000100
#define _NTO_PF_BKGND_PGRP		0x00000200
#define _NTO_PF_NO_LIMITS		0x00000400
#define _NTO_PF_CONTINUED		0x00000800
#define _NTO_PF_CHECK_INTR		0x00001000
#define _NTO_PF_COREDUMP		0x00002000
#define _NTO_PF_PTRACED			0x00004000
#define _NTO_PF_RING0			0x00008000
#define _NTO_PF_SLEADER			0x00010000
#define _NTO_PF_WAITINFO		0x00020000
#define _NTO_PF_VFORKED			0x00040000
#define _NTO_PF_DESTROYALL		0x00080000
#define _NTO_PF_NOCOREDUMP		0x00100000
#define _NTO_PF_NOCTTY			0x00200000
#define _NTO_PF_WAITDONE		0x00400000
#define _NTO_PF_TERM_WAITING	0x00800000
#define _NTO_PF_THREADWATCH		0x80000000




#define _NTO_TF_INTR_PENDING	0x00010000
#define _NTO_TF_DETACHED		0x00020000
#define _NTO_TF_THREADS_HOLD	0x00100000
#define _NTO_TF_UNBLOCK_REQ		0x00400000
#define _NTO_TF_ALIGN_FAULT		0x01000000
#define _NTO_TF_SSTEP			0x02000000
#define _NTO_TF_ALLOCED_STACK	0x04000000
#define _NTO_TF_NOMULTISIG		0x08000000
#define _NTO_TF_FROZEN			0x10000000
#define _NTO_TF_IOPRIV			0x80000000




#define _NTO_TCTL_IO					1
#define _NTO_TCTL_THREADS_HOLD			2
#define _NTO_TCTL_THREADS_CONT			3
#define _NTO_TCTL_RUNMASK				4
#define _NTO_TCTL_ALIGN_FAULT			5
#define _NTO_TCTL_RUNMASK_GET_AND_SET	6
#define _NTO_TCTL_PERFCOUNT				7
#define _NTO_TCTL_ONE_THREAD_HOLD		8
#define _NTO_TCTL_ONE_THREAD_CONT		9
#define _NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT	10
#define _NTO_TCTL_NAME					11





#define _NTO_THREAD_NAME_MAX			100

struct _thread_name {
	int 	new_name_len;
	int 	name_buf_len;
	char	name_buf[1];
};






struct _thread_runmask {
	int			size;


};

#define RMSK_SIZE(num_cpu)	(((num_cpu) - 1) / __INT_BITS__ + 1)


#define RMSK_SET(cpu, p)	((p)[(cpu) / __INT_BITS__] |= \
		(1 << ((cpu) % __INT_BITS__)))

#define RMSK_CLR(cpu, p)	((p)[(cpu) / __INT_BITS__] &= \
		~(1 << ((cpu) % __INT_BITS__)))

#define RMSK_ISSET(cpu, p)	((p)[(cpu) / __INT_BITS__] & \
		(1 << ((cpu) % __INT_BITS__)))




#define _NTO_CHF_FIXED_PRIORITY		0x0001
#define _NTO_CHF_UNBLOCK			0x0002
#define _NTO_CHF_THREAD_DEATH		0x0004
#define _NTO_CHF_DISCONNECT			0x0008
#define _NTO_CHF_NET_MSG			0x0010
#define _NTO_CHF_SENDER_LEN			0x0020
#define _NTO_CHF_COID_DISCONNECT	0x0040
#define _NTO_CHF_REPLY_LEN			0x0080
#define _NTO_CHF_STICKY				0x0100
#define _NTO_CHF_ASYNC_NONBLOCK		0x0200
#define _NTO_CHF_ASYNC				0x0400
#define _NTO_CHF_GLOBAL				0x0800





#define _NTO_COF_CLOEXEC		0x0001
#define _NTO_COF_DEAD			0x0002
#define _NTO_COF_NOSHARE		0x0040
#define _NTO_COF_NETCON			0x0080
#define _NTO_COF_NONBLOCK		0x0100
#define _NTO_COF_ASYNC			0x0200
#define _NTO_COF_GLOBAL			0x0400


#define _NTO_SIDE_CHANNEL		((~0u ^ (~0u >> 1)) >> 1)

#define _NTO_GLOBAL_CHANNEL		((~0u ^ (~0u >> 1)) >> 1)






#define _NTO_TIMEOUT_MASK		((1 << STATE_MAX) - 1)
#define _NTO_TIMEOUT_ACTIVE		(1 << STATE_MAX)
#define _NTO_TIMEOUT_IMMEDIATE	(1 << (STATE_MAX+1))




#define _NTO_INTR_FLAGS_END		0x01
#define _NTO_INTR_FLAGS_PROCESS	0x04
#define _NTO_INTR_FLAGS_TRK_MSK	0x08




#define _NTO_INTR_CLASS_EXTERNAL	(0x0000UL << 16)
#define _NTO_INTR_CLASS_SYNTHETIC	(0x7fffUL << 16)

#define _NTO_INTR_SPARE			(_NTO_INTR_CLASS_SYNTHETIC|0xffff)

#define _NTO_HOOK_TRACE			(_NTO_INTR_CLASS_SYNTHETIC|0)
#define _NTO_HOOK_IDLE			(_NTO_INTR_CLASS_SYNTHETIC|1)
#define _NTO_HOOK_LAST			(_NTO_INTR_CLASS_SYNTHETIC|1)




#define _NTO_READIOV_SEND		0
#define _NTO_READIOV_REPLY		1

struct _clockperiod {
	unsigned long				nsec;
	long						fract;
};




#define LIMITS_PROCESS		0
#define LIMITS_THREAD		1
#define LIMITS_TIMER		2
#define LIMITS_PULSE		3
#define LIMITS_SYNC			4
#define LIMITS_CONNECT		5
#define LIMITS_CHANNEL		6
#define LIMITS_INTERRUPT	7
#define LIMITS_SYNCEVENT	8
#define LIMITS_NUM			9




#define _NTO_KEYDATA_VERIFY		0
#define _NTO_KEYDATA_CALCULATE	1




#define _NTO_SCTL_SETPRIOCEILING	1
#define _NTO_SCTL_GETPRIOCEILING	2
#define _NTO_SCTL_SETEVENT			3

struct iovec;
struct _asyncmsg_connection_descriptor;
union _channel_connect_attr;



extern int ChannelCreate(unsigned __flags);
extern int ChannelCreate_r(unsigned __flags);
extern int ChannelCreateExt(unsigned __flags, mode_t __mode, size_t __bufsize, unsigned __maxnumbuf, const struct sigevent *__ev, struct _cred_info *__cred);
extern int ChannelDestroy(int __chid);
extern int ChannelDestroy_r(int __chid);
extern int ConnectAttach(_Uint32t __nd, pid_t __pid, int __chid, unsigned __index, int __flags);
extern int ConnectAttach_r(_Uint32t __nd, pid_t __pid, int __chid, unsigned __index, int __flags);
extern int ConnectAttachExt(_Uint32t __nd, pid_t __pid, int __chid, unsigned __index, int __flags, struct _asyncmsg_connection_descriptor *__cd);
extern int ConnectDetach(int __coid);
extern int ConnectDetach_r(int __coid);
extern int ConnectServerInfo(pid_t __pid, int __coid, struct _server_info *__info);
extern int ConnectServerInfo_r(pid_t __pid, int __coid, struct _server_info *__info);
extern int ConnectClientInfo(int __scoid, struct _client_info *__info, int __ngroups);
extern int ConnectClientInfo_r(int __scoid, struct _client_info *__info, int __ngroups);
extern int ConnectFlags(pid_t __pid, int __coid, unsigned __mask, unsigned __bits);
extern int ConnectFlags_r(pid_t __pid, int __coid, unsigned __mask, unsigned __bits);
extern int ChannelConnectAttr(unsigned __id, union _channel_connect_attr *__old_attr, union _channel_connect_attr *__new_attr, unsigned __flags);


extern int MsgSend(int __coid, const void *__smsg, int __sbytes, void *__rmsg, int __rbytes);
extern int MsgSend_r(int __coid, const void *__smsg, int __sbytes, void *__rmsg, int __rbytes);
extern int MsgSendnc(int __coid, const void *__smsg, int __sbytes, void *__rmsg, int __rbytes);
extern int MsgSendnc_r(int __coid, const void *__smsg, int __sbytes, void *__rmsg, int __rbytes);
extern int MsgSendsv(int __coid, const void *__smsg, int __sbytes, const struct iovec *__riov, int __rparts);
extern int MsgSendsv_r(int __coid, const void *__smsg, int __sbytes, const struct iovec *__riov, int __rparts);
extern int MsgSendsvnc(int __coid, const void *__smsg, int __sbytes, const struct iovec *__riov, int __rparts);
extern int MsgSendsvnc_r(int __coid, const void *__smsg, int __sbytes, const struct iovec *__riov, int __rparts);
extern int MsgSendvs(int __coid, const struct iovec *__siov, int __sparts, void *__rmsg, int __rbytes);
extern int MsgSendvs_r(int __coid, const struct iovec *__siov, int __sparts, void *__rmsg, int __rbytes);
extern int MsgSendvsnc(int __coid, const struct iovec *__siov, int __sparts, void *__rmsg, int __rbytes);
extern int MsgSendvsnc_r(int __coid, const struct iovec *__siov, int __sparts, void *__rmsg, int __rbytes);
extern int MsgSendv(int __coid, const struct iovec *__siov, int __sparts, const struct iovec *__riov, int __rparts);
extern int MsgSendv_r(int __coid, const struct iovec *__siov, int __sparts, const struct iovec *__riov, int __rparts);
extern int MsgSendvnc(int __coid, const struct iovec *__siov, int __sparts, const struct iovec *__riov, int __rparts);
extern int MsgSendvnc_r(int __coid, const struct iovec *__siov, int __sparts, const struct iovec *__riov, int __rparts);
extern int MsgReceive(int __chid, void *__msg, int __bytes, struct _msg_info *__info);
extern int MsgReceive_r(int __chid, void *__msg, int __bytes, struct _msg_info *__info);
extern int MsgReceivev(int __chid, const struct iovec *__iov, int __parts, struct _msg_info *__info);
extern int MsgReceivev_r(int __chid, const struct iovec *__iov, int __parts, struct _msg_info *__info);
extern int MsgReceivePulse(int __chid, void *__pulse, int __bytes, struct _msg_info *__info);
extern int MsgReceivePulse_r(int __chid, void *__pulse, int __bytes, struct _msg_info *__info);
extern int MsgReceivePulsev(int __chid, const struct iovec *__iov, int __parts, struct _msg_info *__info);
extern int MsgReceivePulsev_r(int __chid, const struct iovec *__iov, int __parts, struct _msg_info *__info);
extern int MsgReply(int __rcvid, int __status, const void *__msg, int __bytes);
extern int MsgReply_r(int __rcvid, int __status, const void *__msg, int __bytes);
extern int MsgReplyv(int __rcvid, int __status, const struct iovec *__iov, int __parts);
extern int MsgReplyv_r(int __rcvid, int __status, const struct iovec *__iov, int __parts);
extern int MsgReadiov(int __rcvid, const struct iovec *__iov, int __parts, int __offset, int __flags);
extern int MsgReadiov_r(int __rcvid, const struct iovec *__iov, int __parts, int __offset, int __flags);
extern int MsgRead(int __rcvid, void *__msg, int __bytes, int __offset);
extern int MsgRead_r(int __rcvid, void *__msg, int __bytes, int __offset);
extern int MsgReadv(int __rcvid, const struct iovec *__iov, int __parts, int __offset);
extern int MsgReadv_r(int __rcvid, const struct iovec *__iov, int __parts, int __offset);
extern int MsgWrite(int __rcvid, const void *__msg, int __bytes, int __offset);
extern int MsgWrite_r(int __rcvid, const void *__msg, int __bytes, int __offset);
extern int MsgWritev(int __rcvid, const struct iovec *__iov, int __parts, int __offset);
extern int MsgWritev_r(int __rcvid, const struct iovec *__iov, int __parts, int __offset);
extern int MsgSendPulse(int __coid, int __priority, int __code, int __value);
extern int MsgSendPulse_r(int __coid, int __priority, int __code, int __value);
extern int MsgDeliverEvent(int __rcvid, const struct sigevent *__event);
extern int MsgDeliverEvent_r(int __rcvid, const struct sigevent *__event);
extern int MsgVerifyEvent(int __rcvid, const struct sigevent *__event);
extern int MsgVerifyEvent_r(int __rcvid, const struct sigevent *__event);
extern int MsgInfo(int __rcvid, struct _msg_info *__info);
extern int MsgInfo_r(int __rcvid, struct _msg_info *__info);
extern int MsgKeyData(int __rcvid, int __oper, _Uint32t __key, _Uint32t *__newkey, const struct iovec *__iov, int __parts);
extern int MsgKeyData_r(int __rcvid, int __oper, _Uint32t __key, _Uint32t *__newkey, const struct iovec *__iov, int __parts);
extern int MsgError(int __rcvid, int __err);
extern int MsgError_r(int __rcvid, int __err);
extern int MsgCurrent(int __rcvid);
extern int MsgCurrent_r(int __rcvid);
extern int MsgSendAsyncGbl(int __coid, const void *__smsg, size_t __sbytes, unsigned __msg_prio);
extern int MsgSendAsync(int __coid);
extern int MsgReceiveAsyncGbl(int __chid, void *__rmsg, size_t __rbytes, struct _msg_info *__info, int __coid);
extern int MsgReceiveAsync(int __chid, const struct iovec *__iov, unsigned __parts);

extern int SignalKill(_Uint32t __nd, pid_t __pid, int __tid, int __signo, int __code, int __value);
extern int SignalKill_r(_Uint32t __nd, pid_t __pid, int __tid, int __signo, int __code, int __value);
extern int SignalReturn(struct _sighandler_info *__info);
extern int SignalAction(pid_t __pid, void (*__sigstub)(void), int __signo, const struct sigaction *__act, struct sigaction *__oact);
extern int SignalAction_r(pid_t __pid, void (*__sigstub)(void), int __signo, const struct sigaction *__act, struct sigaction *__oact);
extern int SignalProcmask(pid_t __pid, int __tid, int __how, const sigset_t *__set, sigset_t *__oldset);
extern int SignalProcmask_r(pid_t __pid, int __tid, int __how, const sigset_t *__set, sigset_t *__oldset);
extern int SignalSuspend(const sigset_t *__set);
extern int SignalSuspend_r(const sigset_t *__set);
extern int SignalWaitinfo(const sigset_t *__set, siginfo_t *__info);
extern int SignalWaitinfo_r(const sigset_t *__set, siginfo_t *__info);

extern int ThreadCreate(pid_t __pid, void *(*__func)(void *__arg), void *__arg, const struct _thread_attr *__attr);
extern int ThreadCreate_r(pid_t __pid, void *(*__func)(void *__arg), void *__arg, const struct _thread_attr *__attr);
extern int ThreadDestroy(int __tid, int __priority, void *__status);
extern int ThreadDestroy_r(int __tid, int __priority, void *__status);
extern int ThreadDetach(int __tid);
extern int ThreadDetach_r(int __tid);
extern int ThreadJoin(int __tid, void **__status);
extern int ThreadJoin_r(int __tid, void **__status);
extern int ThreadCancel(int __tid, void (*__canstub)(void));
extern int ThreadCancel_r(int __tid, void (*__canstub)(void));
extern int ThreadCtl(int __cmd, void *__data);
extern int ThreadCtl_r(int __cmd, void *__data);

struct qtime_entry;

extern int InterruptHookTrace(const struct sigevent *(*__handler)(int), unsigned __flags);
extern int InterruptHookIdle(void (*__handler)(_Uint64t *, struct qtime_entry *), unsigned __flags);
extern int InterruptAttachEvent(int __intr, const struct sigevent *__event, unsigned __flags);
extern int InterruptAttachEvent_r(int __intr, const struct sigevent *__event, unsigned __flags);
extern int InterruptAttach(int __intr, const struct sigevent *(*__handler)(void *__area, int __id), const void *__area, int __size, unsigned __flags);
extern int InterruptAttach_r(int __intr, const struct sigevent *(*__handler)(void *__area, int __id), const void *__area, int __size, unsigned __flags);
extern int InterruptDetach(int __id);
extern int InterruptDetach_r(int __id);
extern int InterruptWait(int __flags, const _Uint64t *__timeout);
extern int InterruptWait_r(int __flags, const _Uint64t *__timeout);

extern int SchedGet(pid_t __pid, int __tid, struct sched_param *__param);
extern int SchedGet_r(pid_t __pid, int __tid, struct sched_param *__param);
extern int SchedSet(pid_t __pid, int __tid, int __algorithm, const struct sched_param *__param);
extern int SchedSet_r(pid_t __pid, int __tid, int __algorithm, const struct sched_param *__param);
extern int SchedInfo(pid_t __pid, int __algorithm, struct _sched_info *__info);
extern int SchedInfo_r(pid_t __pid, int __algorithm, struct _sched_info *__info);
extern int SchedYield(void);
extern int SchedYield_r(void);
extern int SchedCtl(int __cmd, void *__data, size_t __length);
extern int SchedCtl_r(int __cmd, void *__data, size_t __length);

extern int TimerCreate(clockid_t __id, const struct sigevent *__notify);
extern int TimerCreate_r(clockid_t __id, const struct sigevent *__notify);
extern int TimerDestroy(timer_t __id);
extern int TimerDestroy_r(timer_t __id);
extern int TimerSettime(timer_t __id, int __flags, const struct _itimer *__itime, struct _itimer *__oitime);
extern int TimerSettime_r(timer_t __id, int __flags, const struct _itimer *__itime, struct _itimer *__oitime);
extern int TimerInfo(pid_t __pid, timer_t __id, int __flags, struct _timer_info *__info);
extern int TimerInfo_r(pid_t __pid, timer_t __id, int __flags, struct _timer_info *__info);
extern int TimerAlarm(clockid_t __id, const struct _itimer *__itime, struct _itimer *__otime);
extern int TimerAlarm_r(clockid_t __id, const struct _itimer *__itime, struct _itimer *__otime);
extern int TimerTimeout(clockid_t __id, int __flags, const struct sigevent *__notify, const _Uint64t *__ntime,
							_Uint64t *__otime);
extern int TimerTimeout_r(clockid_t __id, int __flags, const struct sigevent *__notify, const _Uint64t *__ntime,
							_Uint64t *__otime);

extern int SyncTypeCreate(unsigned __type, sync_t *__sync, const struct _sync_attr *__attr);
extern int SyncTypeCreate_r(unsigned __type, sync_t *__sync, const struct _sync_attr *__attr);
extern int SyncDestroy(sync_t *__sync);
extern int SyncDestroy_r(sync_t *__sync);
extern int SyncCtl(int __cmd, sync_t *__sync, void *__data);
extern int SyncCtl_r(int __cmd, sync_t *__sync, void *__data);
extern int SyncMutexEvent(sync_t *__sync, struct sigevent *event);
extern int SyncMutexEvent_r(sync_t *__sync, struct sigevent *event);
extern int SyncMutexLock(sync_t *__sync);
extern int SyncMutexLock_r(sync_t *__sync);
extern int SyncMutexUnlock(sync_t *__sync);
extern int SyncMutexUnlock_r(sync_t *__sync);
extern int SyncMutexRevive(sync_t *__sync);
extern int SyncMutexRevive_r(sync_t *__sync);
extern int SyncCondvarWait(sync_t *__sync, sync_t *__mutex);
extern int SyncCondvarWait_r(sync_t *__sync, sync_t *__mutex);
extern int SyncCondvarSignal(sync_t *__sync, int __all);
extern int SyncCondvarSignal_r(sync_t *__sync, int __all);
extern int SyncSemPost(sync_t *__sync);
extern int SyncSemPost_r(sync_t *__sync);
extern int SyncSemWait(sync_t *__sync, int __tryto);
extern int SyncSemWait_r(sync_t *__sync, int __tryto);


extern int __Ring0(void (*func)(void *), void *__arg);

extern int ClockTime(clockid_t __id, const _Uint64t *_new, _Uint64t *__old);
extern int ClockTime_r(clockid_t __id, const _Uint64t *_new, _Uint64t *__old);
extern int ClockAdjust(clockid_t __id, const struct _clockadjust *_new, struct _clockadjust *__old);
extern int ClockAdjust_r(clockid_t __id, const struct _clockadjust *_new, struct _clockadjust *__old);
extern int ClockPeriod(clockid_t __id, const struct _clockperiod *_new, struct _clockperiod *__old, int __reserved);
extern int ClockPeriod_r(clockid_t __id, const struct _clockperiod *_new, struct _clockperiod *__old, int __reserved);
extern int ClockId(pid_t __pid, int __tid);
extern int ClockId_r(pid_t __pid, int __tid);


extern int NetCred(int __coid, const struct _client_info *__info);
extern int NetVtid(int __vtid, const struct _vtid_info *__info);
extern int NetUnblock(int __vtid);
extern int NetInfoscoid(int __local_scoid, int __remote_scoid);
extern int NetSignalKill(void *sigdata, struct _cred_info *cred);

extern int TraceEvent(int __code, ...);
extern void DebugBreak(void);
extern void DebugKDBreak(void);
extern void DebugKDOutput(const char *__text, _CSTD size_t __len);

#define DebugBreak() 			__inline_DebugBreak()
#define DebugKDBreak() 			__inline_DebugKDBreak()
#define DebugKDOutput(text,len)	__inline_DebugKDOutput(text,len)

extern void InterruptEnable(void);
extern void InterruptDisable(void);
extern int  InterruptMask(int __intr, int __id);
extern int  InterruptUnmask(int __intr, int __id);
extern void InterruptLock(struct intrspin * __spin);
extern void InterruptUnlock(struct intrspin * __spin);
extern unsigned InterruptStatus(void);

#define InterruptEnable() 		__inline_InterruptEnable()
#define InterruptDisable()		__inline_InterruptDisable()
#define InterruptLock(__spin)	__inline_InterruptLock(__spin)
#define InterruptUnlock(__spin)	__inline_InterruptUnlock(__spin)
#define InterruptStatus()		__inline_InterruptStatus()


extern int SyncCreate(sync_t *__sync, const struct _sync_attr *__attr);
extern int SyncCreate_r(sync_t *__sync, const struct _sync_attr *__attr);

__END_DECLS

#include _NTO_HDR_(_packpop.h)

#endif


