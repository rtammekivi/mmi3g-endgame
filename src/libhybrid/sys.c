#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/slog.h>

typedef struct HGThread {
    pthread_t tid;
    int error;
} HGThread;

int hgThreadCreate(HGThread *t, void *(*fn)(void *), void *arg)
{
    pthread_t tid;

    t->error = pthread_create(&tid, 0, fn, arg);
    if (t->error != 0)
        return 0;
    t->tid = tid;
    return 1;
}

void hgThreadJoin(HGThread *t)
{
    pthread_join(t->tid, 0);
}

typedef struct HGCond {
    pthread_cond_t cond;
    pthread_mutex_t mutex;
} HGCond;

int hgMutexCreate(pthread_mutex_t *m);
void hgMutexDestroy(pthread_mutex_t *m);
int hgMutexLock(pthread_mutex_t *m);
int hgMutexUnlock(pthread_mutex_t *m);
static int hgCondInit(pthread_cond_t *c);
static void hgCondDestroy(pthread_cond_t *c);
static int hgCondWait(pthread_cond_t *c, pthread_mutex_t *m);
static int hgCondSignal(pthread_cond_t *c);
static int hgCondBroadcast(pthread_cond_t *c);

int hgCondCreate(HGCond *c)
{
    if (!hgMutexCreate(&c->mutex))
        return 0;
    if (hgCondInit(&c->cond))
        return 1;
    hgMutexDestroy(&c->mutex);
    return 0;
}

void hgCondFree(HGCond *c)
{
    hgMutexDestroy(&c->mutex);
    hgCondDestroy(&c->cond);
}

int hgCondLock(HGCond *c)
{
    return hgMutexLock(&c->mutex);
}

int hgCondUnlock(HGCond *c)
{
    return hgMutexUnlock(&c->mutex);
}

int hgCondWaitLocked(HGCond *c)
{
    return hgCondWait(&c->cond, &c->mutex);
}

int hgCondNotify(HGCond *c)
{
    return hgCondSignal(&c->cond);
}

int hgCondNotifyAll(HGCond *c)
{
    return hgCondBroadcast(&c->cond);
}

int hgMutexCreate(pthread_mutex_t *m)
{
    return pthread_mutex_init(m, 0) == 0;
}

void hgMutexDestroy(pthread_mutex_t *m)
{
    pthread_mutex_destroy(m);
}

int hgMutexLock(pthread_mutex_t *m)
{
    return pthread_mutex_lock(m);
}

int hgMutexUnlock(pthread_mutex_t *m)
{
    return pthread_mutex_unlock(m);
}

static int hgCondInit(pthread_cond_t *c)
{
    return pthread_cond_init(c, 0) == 0;
}

static void hgCondDestroy(pthread_cond_t *c)
{
    pthread_cond_destroy(c);
}

static int hgCondWait(pthread_cond_t *c, pthread_mutex_t *m)
{
    return pthread_cond_wait(c, m);
}

static int hgCondSignal(pthread_cond_t *c)
{
    return pthread_cond_signal(c);
}

static int hgCondBroadcast(pthread_cond_t *c)
{
    return pthread_cond_broadcast(c);
}

void hgPrint(const char *msg)
{
    fprintf(stdout, "%s\n", msg);
    fflush(stdout);
}

void hgPrintError(const char *msg)
{
    fprintf(stderr, "%s\n", msg);
    fflush(stderr);
    slogf(10000, 2, "%s", msg);
}

void hgPrintWarning(const char *msg)
{
    fprintf(stderr, "%s\n", msg);
    fflush(stderr);
}

void *hgSysMalloc(int size)
{
    return malloc(size);
}

void hgSysFree(void *p)
{
    free(p);
}

int hgSysNull(void)
{
    return 0;
}
