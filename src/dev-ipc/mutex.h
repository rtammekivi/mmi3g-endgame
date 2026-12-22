#ifndef MUTEX_H
#define MUTEX_H

#include <pthread.h>

pthread_mutex_t *mutexCreate(void) __asm__("FUN_08047880");
void mutexDestroy(pthread_mutex_t *mutex) __asm__("FUN_080479c0");
void mutexLock(pthread_mutex_t *mutex) __asm__("FUN_08047b00");
void mutexUnlock(pthread_mutex_t *mutex) __asm__("FUN_08047be0");

#endif
