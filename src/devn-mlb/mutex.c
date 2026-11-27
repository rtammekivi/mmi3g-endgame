#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include "trace.h"
#include "mutex.h"

pthread_mutex_t *mutexCreate(void)
{
	pthread_mutex_t *m;
	pthread_mutexattr_t attr;
	int ret;

	m = calloc(1, sizeof(*m));
	if (m != NULL) {
		pthread_mutexattr_init(&attr);
		pthread_mutexattr_setrecursive(&attr, PTHREAD_RECURSIVE_ENABLE);
		ret = pthread_mutex_init(m, &attr);
		if (ret != 0)
			TRACE_LOG(_SLOG_ERROR, "Mutex: Unable to initialize ('%s')", strerror(ret));
		pthread_mutexattr_destroy(&attr);
	}
	return m;
}

void mutexDestroy(pthread_mutex_t *m)
{
	int ret;

	if (m != NULL) {
		ret = pthread_mutex_destroy(m);
		if (ret != 0)
			TRACE_LOG(_SLOG_ERROR, "Mutex: Unable to destroy ('%s')", strerror(ret));
		free(m);
	}
}

void mutexLock(pthread_mutex_t *m)
{
	int ret;

	if (m != NULL) {
		ret = pthread_mutex_lock(m);
		if (ret != 0)
			TRACE_LOG(_SLOG_ERROR, "Mutex: Unable to lock ('%s')", strerror(ret));
	}
}

void mutexUnlock(pthread_mutex_t *m)
{
	int ret;

	if (m != NULL) {
		ret = pthread_mutex_unlock(m);
		if (ret != 0)
			TRACE_LOG(_SLOG_ERROR, "Mutex: Unable to unlock ('%s')", strerror(ret));
	}
}
