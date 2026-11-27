#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/syspage.h>
#include "trace.h"
#include "thread.h"

#define TIMER_NOW()		((unsigned)(ClockCycles() >> CLOCKCYCLES_INCR_BIT))
#define TIMER_RATE()	(SYSPAGE_ENTRY(qtime)->cycles_per_sec >> CLOCKCYCLES_INCR_BIT)

static void *threadMain(void *arg);

THREAD *threadInit(void)
{
	THREAD *t;

	t = malloc(sizeof(*t));
	if (t != NULL) {
		t->arg = NULL;
		t->priority = 10;
		t->events = NULL;
		t->state = 0;
		t->func = NULL;
		t->tid = 0;
	}
	return t;
}

void threadDestroyEvent(EVENT *e)
{
	if (e != NULL)
		free(e);
}

int threadStart(THREAD *t, THREAD_FUNC func, int priority, void *arg)
{
	pthread_attr_t attr;
	struct sched_param param;
	pthread_t tid;

	if (t == NULL)
		return -1;
	tid = 0;
	pthread_attr_init(&attr);
	pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
	pthread_attr_setschedpolicy(&attr, SCHED_RR);
	pthread_attr_getschedparam(&attr, &param);
	param.sched_priority = priority;
	pthread_attr_setschedparam(&attr, &param);
	t->state = THREAD_STATE_STARTING;
	t->arg = arg;
	t->priority = priority;
	t->func = func;
	errno = pthread_create(&tid, &attr, threadMain, t);
	if (errno != 0) {
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't start thread");
		tid = 0;
	}
	t->tid = tid;
	return 0;
}

void threadSetState(THREAD *t, int state)
{
	if (t != NULL)
		t->state = state;
}

int threadGetState(THREAD *t)
{
	if (t == NULL)
		return THREAD_STATE_TERMINATED;
	return t->state;
}

void threadSetIOPrivileges(void)
{
	ThreadCtl(_NTO_TCTL_IO, 0);
}

void threadWaitUs(unsigned start, unsigned us)
{
	unsigned long long ticks, rate;
	unsigned elapsed;

	if (us == 0)
		return;
	for (;;) {
		ticks = TIMER_NOW() - start;
		rate = TIMER_RATE();
		elapsed = ticks / (rate / 1000000);
		if (us > elapsed) {
			if (usleep(us - elapsed) != 0)
				TRACE_LOG(_SLOG_ERROR, "Thread: Unable to wait %u us", us);
		} else
			break;
	}
}

int threadCreateChannel(unsigned flags)
{
	int chid;

	chid = ChannelCreate(flags);
	if (chid == -1)
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't create channel ('%s')", strerror(errno));
	return chid;
}

void threadDestroyChannel(int chid)
{
	if (ChannelDestroy(chid) == -1)
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't destroy channel ('%s')", strerror(errno));
}

int threadConnectToChannel(int chid)
{
	int coid;

	coid = ConnectAttach(0, 0, chid, _NTO_SIDE_CHANNEL, 0);
	if (coid == -1)
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't connect to channel ('%s')", strerror(errno));
	return coid;
}

void threadDisconnectFromChannel(int coid)
{
	if (ConnectDetach(coid) == -1)
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't disconnect from channel ('%s')", strerror(errno));
}

int threadWaitForEvents(THREAD *t, int chid, struct _pulse *pulse, unsigned timeout)
{
	struct sigevent ev;
	unsigned long long ntime;
	EVENT *e;
	int ret;

	ret = EINTR;
	if (pulse != NULL) {
		if (timeout != 0) {
			ntime = (unsigned long long)timeout * 1000000;
			ev.sigev_notify = SIGEV_UNBLOCK;
			TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, &ev, &ntime, NULL);
		}
		if (MsgReceivePulse(chid, pulse, sizeof(*pulse), NULL) == -1) {
			ret = errno;
			if (ret != ETIMEDOUT) {
				if (ret != EINTR)
					TRACE_LOG(_SLOG_ERROR, "Thread: MsgReceivePulse error ('%s')", strerror(errno));
			}
		} else {
			ret = 0;
			if (t != NULL) {
				for (e = t->events; e != NULL; e = e->next) {
					if (pulse->code == e->ev.sigev_code) {
						ret = EINTR;
						break;
					}
				}
			}
		}
	}
	return ret;
}

EVENT *threadCreateEvent(int coid, int priority)
{
	static unsigned event_code;
	EVENT *e;

	e = NULL;
	if (coid != -1) {
		e = malloc(sizeof(*e));
		if (e != NULL) {
			SIGEV_PULSE_INIT(&e->ev, coid, priority, event_code, 0);
			e->next = NULL;
			event_code++;
		}
	}
	return e;
}

void threadCreateTerminationEvent(THREAD *t, int coid, int priority)
{
	EVENT *e, *p;

	if (coid != -1 && t != NULL) {
		e = threadCreateEvent(coid, priority);
		if (e != NULL) {
			if (t->events != NULL) {
				for (p = t->events; p->next != NULL; p = p->next)
					;
				p->next = e;
			} else {
				t->events = e;
			}
		} else {
			TRACE_LOG(_SLOG_ERROR, "Thread: Can't create terminate event");
		}
	}
}

int threadSendEvent(THREAD *t, EVENT *e, int value)
{
	if (t != NULL && e != NULL && t->state == THREAD_STATE_RUNNING) {
		if (MsgSendPulse(e->ev.sigev_coid, e->ev.sigev_priority, e->ev.sigev_code, value) != -1)
			return 0;
		TRACE_LOG(_SLOG_ERROR, "Thread: Can't send pulse ('%s')", strerror(errno));
	}
	return -1;
}

void threadSleepUs(unsigned us)
{
	unsigned sec;

	if (us < 1000000) {
		if (usleep(us) == -1)
			TRACE_LOG(_SLOG_ERROR, "Thread: usleep error ('%s')", strerror(errno));
	} else {
		sec = us / 1000000;
		us %= 1000000;
		sleep(sec);
		if (usleep(us) == -1)
			TRACE_LOG(_SLOG_ERROR, "Thread: usleep error ('%s')", strerror(errno));
	}
}

void threadDestroy(THREAD *t, unsigned timeout)
{
	unsigned long long ticks, rate;
	EVENT *e, *next;
	unsigned start;

	if (t == NULL)
		return;
	if (t->state == THREAD_STATE_STARTING || t->state == THREAD_STATE_RUNNING) {
		start = TIMER_NOW();
		t->state = THREAD_STATE_TERMINATING;
		for (e = t->events; e != NULL; e = e->next) {
			if (MsgSendPulse(e->ev.sigev_coid, e->ev.sigev_priority, e->ev.sigev_code, 0) == -1)
				TRACE_LOG(_SLOG_ERROR, "Thread: Can't send termination pulse ('%s')", strerror(errno));
		}
		while (t->state != THREAD_STATE_TERMINATED) {
			ticks = TIMER_NOW() - start;
			rate = TIMER_RATE();
			if ((unsigned)(ticks / (rate / 1000)) >= timeout) {
				TRACE_LOG(_SLOG_ERROR, "Thread: Timeout terminating thread");
				break;
			}
			threadSleepUs(1000);
		}
		if (pthread_detach(t->tid) != 0)
			TRACE_LOG(_SLOG_ERROR, "Thread: Can't detach thread");
		t->tid = 0;
	}
	for (e = t->events; e != NULL; ) {
		next = e;
		e = e->next;
		threadDestroyEvent(next);
	}
	free(t);
}

static void *threadMain(void *arg)
{
	THREAD *t = arg;

	if (t != NULL) {
		if (t->func != NULL)
			t->func(t, t->arg);
		else
			TRACE_LOG(_SLOG_ERROR, "Thread: No thread function available (terminated)");
		t->state = THREAD_STATE_TERMINATED;
	}
	return NULL;
}
