#ifndef PAL_H
#define PAL_H

typedef void *StarRec_PAL_Mutex;
typedef void *StarRec_PAL_Sema;
typedef void *StarRec_PAL_Thread;
typedef int (*StarRec_PAL_ThreadFunc)(void *arg);

void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);
void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);
int StarRec_PAL_strlen(const char *text);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
int StarRec_PAL_atoi32(const char *text);
int StarRec_PAL_GetEndianess(void);
void StarRec_PAL_msleep(unsigned int ms);

int StarRec_PAL_MutexInit(StarRec_PAL_Mutex *mutex);
int StarRec_PAL_MutexDeInit(StarRec_PAL_Mutex *mutex);
int StarRec_PAL_MutexWait(StarRec_PAL_Mutex mutex);
int StarRec_PAL_MutexSignal(StarRec_PAL_Mutex mutex);

int StarRec_PAL_SemaInit(StarRec_PAL_Sema *sema, int count);
int StarRec_PAL_SemaDeInit(StarRec_PAL_Sema *sema);
int StarRec_PAL_SemaWait(StarRec_PAL_Sema sema);
int StarRec_PAL_SemaSignal(StarRec_PAL_Sema sema);

int StarRec_PAL_ThreadInit(StarRec_PAL_Thread *thread, const char *name, int priority);
int StarRec_PAL_ThreadCreate(StarRec_PAL_Thread thread, StarRec_PAL_ThreadFunc func, void *arg);
int StarRec_PAL_ThreadWait(StarRec_PAL_Thread thread, int timeout);
int StarRec_PAL_ThreadDeInit(StarRec_PAL_Thread *thread);

#endif
