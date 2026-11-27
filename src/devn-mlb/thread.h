#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>
#include <sys/siginfo.h>

#define THREAD_STATE_STARTING		1
#define THREAD_STATE_RUNNING		2
#define THREAD_STATE_TERMINATING	3
#define THREAD_STATE_TERMINATED		4

typedef struct EVENT {
	struct sigevent			ev;
	struct EVENT			*next;
} EVENT;

typedef struct THREAD THREAD;
typedef void (*THREAD_FUNC)(THREAD *t, void *arg);

struct THREAD {
	pthread_t				tid;
	int						priority;
	void					*arg;
	int						state;
	EVENT					*events;
	THREAD_FUNC				func;
};

THREAD *threadInit(void);
void threadDestroyEvent(EVENT *e);
int threadStart(THREAD *t, THREAD_FUNC func, int priority, void *arg);
void threadSetState(THREAD *t, int state);
int threadGetState(THREAD *t);
void threadSetIOPrivileges(void);
void threadWaitUs(unsigned start, unsigned us);
int threadCreateChannel(unsigned flags);
void threadDestroyChannel(int chid);
int threadConnectToChannel(int chid);
void threadDisconnectFromChannel(int coid);
int threadWaitForEvents(THREAD *t, int chid, struct _pulse *pulse, unsigned timeout);
EVENT *threadCreateEvent(int coid, int priority);
void threadCreateTerminationEvent(THREAD *t, int coid, int priority);
int threadSendEvent(THREAD *t, EVENT *e, int value);
void threadSleepUs(unsigned us);
void threadDestroy(THREAD *t, unsigned timeout);

#endif
