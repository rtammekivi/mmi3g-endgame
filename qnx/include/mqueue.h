


















#if !defined _MQUEUE_H_INCLUDED
#define _MQUEUE_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined __TYPES_H_INCLUDED
#include <sys/types.h>
#endif

#if !defined _SIGNAL_H_INCLUDED
#include <signal.h>
#endif

#if !defined _FCNTL_H_INCLUDED
#include <fcntl.h>
#endif

__BEGIN_DECLS

#include <_pack64.h>

struct mq_attr {
	long mq_maxmsg;
	long mq_msgsize;
	long mq_flags;
	long mq_curmsgs;
	long mq_sendwait;
	long mq_recvwait;
};



#if (O_NONBLOCK & 0x1f)
    #error O_NONBLOCK overlaps other flags
#endif



#define MQ_SEMAPHORE		0x0008

typedef int mqd_t;

extern mqd_t mq_open(const char *__name, int __oflag, ...);
extern int   mq_close(mqd_t __mqdes);
extern int   mq_send(mqd_t __mqdes, const char *__msg_ptr, size_t __msg_len,
                      unsigned __msg_prio);
extern ssize_t   mq_receive(mqd_t __mqdes, char *__msg_ptr, size_t __msg_len,
                      unsigned *__msg_prio);
extern int   mq_notify(mqd_t __mqdes, const struct sigevent *__notification);
extern int   mq_getattr(mqd_t __mqdes, struct mq_attr *__mqstat);
extern int   mq_setattr(mqd_t __mqdes, const struct mq_attr *__mqstat,
                      struct mq_attr *__omqstat);
extern int   mq_unlink (const char *__name);
#if defined(__EXT_POSIX1_200112)
struct timespec;
extern int   mq_timedsend(mqd_t __mqdes, const char *__msg_ptr, size_t __msg_len,
                      unsigned __msg_prio, const struct timespec *__abs_timeout);
extern ssize_t   mq_timedreceive(mqd_t __mqdes, char *__msg_ptr, size_t __msg_len,
                      unsigned *__msg_prio, const struct timespec *__abs_timeout);
#endif

#include <_packpop.h>

__END_DECLS

#endif


