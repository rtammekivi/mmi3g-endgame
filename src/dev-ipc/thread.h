#ifndef THREAD_H
#define THREAD_H

#include <pthread.h>
#include <sys/siginfo.h>
#include <sys/neutrino.h>

enum {
    THREAD_NONE,
    THREAD_STARTING,
    THREAD_RUNNING,
    THREAD_TERMINATING,
    THREAD_TERMINATED
};

typedef struct event {
    struct sigevent sig;
    struct event *next;
} event_t;

typedef struct thread {
    pthread_t id;
    int priority;
    void *arg;
    int state;
    event_t *events;
    void (*func)(struct thread *thread, void *arg);
} thread_t;

thread_t *threadCreate(void) __asm__("FUN_0804c300");
void eventDestroy(event_t *event) __asm__("FUN_0804c340");
int threadStart(thread_t *thread, void (*func)(thread_t *thread, void *arg), int priority, void *arg) __asm__("FUN_0804c380");
void threadSetState(thread_t *thread, int state) __asm__("FUN_0804c500");
void waitUntil(unsigned start, unsigned us) __asm__("FUN_0804c560");
int channelOpen(unsigned flags) __asm__("FUN_0804c660");
void channelClose(int chid) __asm__("FUN_0804c760");
int channelConnect(int chid) __asm__("FUN_0804c840");
void channelDisconnect(int coid) __asm__("FUN_0804c960");
int pulseReceive(thread_t *thread, int chid, struct _pulse *pulse, unsigned ms) __asm__("FUN_0804ca40");
event_t *eventCreate(int coid, int priority) __asm__("FUN_0804cc00");
void threadAddEvent(thread_t *thread, int coid, int priority) __asm__("FUN_0804cc60");
int pulseSend(thread_t *thread, event_t *event, int value) __asm__("FUN_0804cda0");
void threadSleep(unsigned us) __asm__("FUN_0804cea0");
void threadDestroy(thread_t *thread, unsigned timeout) __asm__("FUN_0804cfc0");

#endif
