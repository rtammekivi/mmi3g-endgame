#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "conn.h"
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
int source_account(unsigned int id, unsigned int now, int size) __asm__("FUN_08045ca0");
int sources_stats(void) __asm__("FUN_08046340");
int fill_outbuff(conn_t *conn, const char *data, int size, int channel, int wait, int source) __asm__("FUN_08045f40");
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

int source_account(unsigned int id, unsigned int now, int size)
{
    struct sched_param param;
    int policy = 0;
    int i = 0;
    unsigned int elapsed;
    source_t *s;

    if (sources == NULL || !(mc_features & 0x40) || id >= sources->count)
        return 0;
    s = sources->list[id];
    elapsed = now - s->last;
    if (sources->current == id) {
        if (elapsed < 4 && (unsigned int)s->limit <= (unsigned int)s->sent) {
            param.sched_priority = 10;
            param.sched_curpriority = 10;
            pthread_getschedparam(s->thread, &policy, &param);
            sources->list[id]->flags |= 4;
            for (; i < sources->count; i++) {
                if (i != id && sources->list[i]->param.sched_priority < param.sched_priority) {
                    pthread_setschedparam(sources->list[i]->thread, sources->list[i]->policy, &param);
                    sources->list[i]->flags |= 2;
                    MC_DEBUG(1, 0x10000, "boosted     %d (% 2d/% 2d)\n", i, param.sched_priority, param.sched_curpriority);
                }
            }
            sources->list[id]->sent = 0;
        }
    }
    if (sources->list[id]->flags & 4) {
        pthread_setschedparam(sources->list[id]->thread, sources->list[id]->policy, &sources->list[id]->param);
        MC_DEBUG(0, 0x10000, "sched_yield %d (% 2d/% 2d/% 2d): % 3d ms, % 8d bytes, % 8d last send\n", id,
                 param.sched_priority, sources->list[id]->param.sched_priority, sources->list[id]->param.sched_curpriority,
                 elapsed, sources->list[id]->sent, sources->list[id]->last);
        sources->list[id]->flags = 0;
        sched_yield();
    } else if (sources->list[id]->flags & 2) {
        MC_DEBUG(1, 0x10000, "normal      %d (% 2d/% 2d) flags %08x\n", id, sources->list[id]->param.sched_priority,
                 sources->list[id]->param.sched_curpriority, sources->list[id]->flags);
        pthread_setschedparam(sources->list[id]->thread, sources->list[id]->policy, &sources->list[id]->param);
        sources->list[id]->flags = 0;
    }
    sources->list[id]->flags = 0;
    sources->list[id]->last = now;
    sources->list[id]->bytes += size;
    sources->list[id]->sent += size;
    sources->current = id;
    return 0;
}

int sources_stats(void)
{
    char buf[0x80];
    int len = 0;
    int i = 0;

    if (mc_verbosity > 0) {
        mc_timestamp(buf, &len);
        len += snprintf(buf + len, sizeof(buf) - len, "source stats\n");
    }
    if (mc_features & 0x40) {
        for (; i < sources->count; i++) {
            if (mc_verbosity > 0)
                len += snprintf(buf + len, sizeof(buf) - len, "\t%d\t% 8dbytes\n", i, sources->list[i]->bytes);
            sources->list[i]->bytes = 0;
            sources->list[i]->sent = 0;
        }
        if (mc_verbosity > 0)
            fill_outbuff(mc_config.conns[0], buf, len, mc_config.conns[0]->fcc[5], 1, 2);
    }
    return 0;
}
