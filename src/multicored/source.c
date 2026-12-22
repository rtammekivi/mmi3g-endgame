#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "mc_log.h"

typedef struct source {
    unsigned int last;
    int f4;
    int limit;
    int sent;
    int bytes;
    unsigned int flags;
    pthread_t thread;
    int policy;
    struct sched_param param;
} source_t;

typedef struct sources {
    source_t **list;
    unsigned int count;
    unsigned int current;
} sources_t;

extern sources_t *sources __asm__("d_0806005c");

sources_t *sources_init(unsigned int count) __asm__("FUN_08045bc0");
int source_set_thread(pthread_t thread, int source, int limit) __asm__("FUN_080464c0");
int sources_dump(void) __asm__("FUN_08046500");

sources_t *sources_init(unsigned int count)
{
    sources_t *s;
    int i = 0;

    s = malloc(sizeof(*s));
    if (s != NULL) {
        s->list = malloc(count * sizeof(source_t *));
        if (s->list == NULL) {
            free(s);
            return NULL;
        }
        for (; i < count; i++) {
            s->list[i] = malloc(sizeof(source_t));
            memset(s->list[i], 0, sizeof(source_t));
        }
        s->count = count;
        s->current = 0;
    }
    sources = s;
    return s;
}

int source_set_thread(pthread_t thread, int source, int limit)
{
    source_t *s;

    if (sources == NULL)
        return -1;
    s = sources->list[source];
    s->limit = limit;
    s->thread = thread;
    return pthread_getschedparam(thread, &s->policy, &s->param) ? -1 : 0;
}

int sources_dump(void)
{
    int i;

    for (i = 0; i < sources->count; i++)
        MC_DEBUG(0, 0x10000, "Source %d, prio %02d\n", i, sources->list[i]->param.sched_priority);
    return 0;
}
