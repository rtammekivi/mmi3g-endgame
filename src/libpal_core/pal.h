#ifndef PAL_H
#define PAL_H

#include <errno.h>
#include <inttypes.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <sys/mman.h>

typedef struct {
    pthread_mutex_t mutex;
    int external;
} Mutex;

typedef struct {
    pthread_t tid;
    char name[132];
    unsigned int prio;
} Thread;

unsigned int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
char *StarRec_PAL_strcat(char *dst, const char *src);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);
int StarRec_PAL_SemaInit(sem_t **sema, int count);
int StarRec_PAL_SemaWait(sem_t *sema);
int StarRec_PAL_SemaSignal(sem_t *sema);
int StarRec_PAL_SemaDeInit(sem_t **sema);
int StarRec_PAL_MutexInit(Mutex **mutex);
int StarRec_PAL_MutexWait(Mutex *mutex);
int StarRec_PAL_MutexSignal(Mutex *mutex);
int StarRec_PAL_MutexDeInit(Mutex **mutex);
int StarRec_PAL_ThreadInit(Thread **thread, const char *name, unsigned int prio);
int StarRec_PAL_ThreadCreate(Thread *t, void *(*fn)(void *), void *arg);
int StarRec_PAL_ThreadWait(Thread *t, void **value);
int StarRec_PAL_ThreadDeInit(Thread **thread);
void StarRec_PAL_msleep(unsigned int ms);
unsigned int StarRec_PAL_getCurrentTime(void);
unsigned int StarRec_Crc32Update(unsigned int crc, const void *buf, unsigned int size);
short StarRec_PAL_GetMaxBitLen_Int16(const short *data, unsigned int n);

#endif
