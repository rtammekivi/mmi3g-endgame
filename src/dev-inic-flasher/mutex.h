#ifndef MUTEX_H
#define MUTEX_H

#include <pthread.h>

pthread_mutex_t *mutexCreate(void);
void mutexDestroy(pthread_mutex_t *m);
void mutexLock(pthread_mutex_t *m);
void mutexUnlock(pthread_mutex_t *m);

#endif
