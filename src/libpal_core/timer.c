#include "pal.h"

typedef struct Timer {
    int (*callback)(struct Timer *timer, void *arg);
    unsigned int start;
    unsigned int interval;
    void *arg;
    struct Timer *next;
} Timer;

typedef struct TimerGroup {
    Timer *first;
    struct TimerGroup *next;
} TimerGroup;

typedef struct {
    TimerGroup *list;
    Mutex *mutex;
    Thread *thread;
    int running;
    int granularity;
    int refs;
} TimerMgr;

static TimerMgr *timerMgr = NULL;
static int timerFound = 0;
static int timerGroupFound = 0;

static void *timerThreadMain(void *arg);

int StarRec_PAL_TimerInitializeTiming(void)
{
    TimerMgr *m;

    if (timerMgr == NULL) {
        m = internStarRec_PAL_malloc(sizeof(TimerMgr));
        if (m == NULL)
            return 2;
        m->list = NULL;
        m->granularity = 250;
        m->refs = 1;
        if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
            internStarRec_PAL_free(m);
            return 2;
        }
        if (StarRec_PAL_ThreadInit(&m->thread, "timerThread", 3) != 0) {
            internStarRec_PAL_free(m);
            return 2;
        }
        m->running = 1;
        if (StarRec_PAL_ThreadCreate(m->thread, timerThreadMain, m) != 0) {
            if (StarRec_PAL_ThreadDeInit(&m->thread) != 0) {
                internStarRec_PAL_free(m);
                return 5;
            }
            internStarRec_PAL_free(m);
            return 2;
        }
        timerMgr = m;
    } else {
        timerMgr->refs++;
    }
    return 0;
}

int StarRec_PAL_TimerUninitializeTiming(void)
{
    void *value = NULL;
    int err = 0;
    TimerGroup *g;
    TimerGroup *gnext;
    Timer *t;
    Timer *tnext;

    if (timerMgr == NULL)
        return 5;
    if (--timerMgr->refs <= 0) {
        timerMgr->running = 0;
        if (StarRec_PAL_ThreadWait(timerMgr->thread, &value) != 0)
            err = 1;
        if (StarRec_PAL_ThreadDeInit(&timerMgr->thread) != 0)
            err = 1;
        if (StarRec_PAL_MutexWait(timerMgr->mutex) != 0)
            err = 1;
        g = timerMgr->list;
        while (g != NULL) {
            t = g->first;
            while (t != NULL) {
                tnext = t;
                t = t->next;
                internStarRec_PAL_free(tnext);
            }
            gnext = g;
            g = g->next;
            internStarRec_PAL_free(gnext);
        }
        if (StarRec_PAL_MutexSignal(timerMgr->mutex) != 0)
            err = 1;
        if (StarRec_PAL_MutexDeInit(&timerMgr->mutex) != 0)
            err = 1;
        internStarRec_PAL_free(timerMgr);
        timerMgr = NULL;
    }
    if (err == 1)
        return 5;
    return 0;
}

int StarRec_PAL_TimerInit(TimerGroup **group, int granularity)
{
    TimerGroup *g = NULL;
    TimerGroup *p;
    int found = 0;
    int err;

    if (group == NULL)
        return 1;
    *group = g;
    if (granularity <= 0)
        return 1;
    if (granularity % 250 != 0)
        return 4;
    if (timerMgr == NULL)
        return 3;
    err = StarRec_PAL_MutexWait(timerMgr->mutex);
    if (err != 0)
        return 5;
    g = internStarRec_PAL_malloc(sizeof(TimerGroup));
    if (g == NULL)
        return 2;
    g->next = (TimerGroup *)err;
    g->first = (Timer *)err;
    if (timerMgr->list == NULL) {
        timerMgr->list = g;
    } else {
        p = timerMgr->list;
        while (p != NULL && found == 0) {
            if (p->next == NULL) {
                p->next = g;
                found = 1;
            } else {
                p = p->next;
            }
        }
    }
    err = StarRec_PAL_MutexSignal(timerMgr->mutex);
    if (err != 0)
        return 5;
    *group = g;
    return 0;
}

static void *timerThreadMain(void *arg)
{
    TimerMgr *m = arg;
    unsigned int start;
    TimerGroup *g;
    Timer *t;
    int r;
    int wait;

    if (m == NULL)
        return NULL;
    while (m->running != 0) {
        start = StarRec_PAL_getCurrentTime();
        StarRec_PAL_MutexWait(m->mutex);
        if (m->running == 0) {
            StarRec_PAL_MutexSignal(m->mutex);
            continue;
        }
        for (g = m->list; g != NULL; g = g->next) {
            for (t = g->first; t != NULL; t = t->next) {
                if (t->start != 0 && StarRec_PAL_getCurrentTime() - t->start >= t->interval) {
                    r = t->callback(t, t->arg);
                    if (r == 0) {
                        t->start = StarRec_PAL_getCurrentTime();
                    } else if (r > 0) {
                        t->start = StarRec_PAL_getCurrentTime();
                        t->interval = r;
                    } else {
                        t->start = 0;
                    }
                }
            }
        }
        StarRec_PAL_MutexSignal(m->mutex);
        wait = 250 - (StarRec_PAL_getCurrentTime() - start);
        if (wait < 0)
            wait = 0;
        StarRec_PAL_msleep(wait);
    }
    return NULL;
}

int StarRec_PAL_TimerStart(TimerGroup *g, int interval, int (*callback)(Timer *timer, void *arg), void *arg,
                           int *id)
{
    Timer *t = NULL;
    Timer *p;
    int n = 0;

    if (g == NULL)
        return 1;
    if (interval <= 0)
        return 1;
    if (callback == NULL)
        return 1;
    if (id == NULL)
        return 1;
    if (StarRec_PAL_MutexWait(timerMgr->mutex) != 0)
        return 5;
    p = g->first;
    timerFound = 0;
    while (p != NULL && timerFound == 0) {
        n++;
        if (p->start == 0) {
            t = p;
            timerFound = 1;
        } else {
            p = p->next;
        }
    }
    if (t == NULL) {
        n = 1;
        t = internStarRec_PAL_calloc(1, sizeof(Timer));
        if (t == NULL)
            return 2;
        if (g->first == NULL) {
            g->first = t;
        } else {
            p = g->first;
            timerFound = 0;
            while (p != NULL && timerFound == 0) {
                n++;
                if (p->next == NULL) {
                    p->next = t;
                    timerFound = 1;
                } else {
                    p = p->next;
                }
            }
        }
        t->next = NULL;
    }
    t->start = StarRec_PAL_getCurrentTime();
    t->callback = callback;
    t->arg = arg;
    t->interval = interval;
    *id = n;
    if (StarRec_PAL_MutexSignal(timerMgr->mutex) != 0)
        return 5;
    return 0;
}

int StarRec_PAL_TimerStop(TimerGroup *g, int id)
{
    Timer *p;
    int err = 0;

    if (g == NULL)
        return 1;
    if (StarRec_PAL_MutexWait(timerMgr->mutex) != 0)
        err = 1;
    p = g->first;
    id--;
    while (id != 0 && p != NULL) {
        p = p->next;
        id--;
    }
    if (p != NULL)
        p->start = 0;
    if (StarRec_PAL_MutexSignal(timerMgr->mutex) != 0)
        err = 1;
    if (err == 1)
        return 5;
    return 0;
}

int StarRec_PAL_TimerDeInit(TimerGroup **group)
{
    TimerGroup *g;
    TimerGroup *p;
    Timer *t;
    Timer *next;

    if (group == NULL)
        return 1;
    if (*group == NULL)
        return 1;
    g = *group;
    StarRec_PAL_MutexWait(timerMgr->mutex);
    t = g->first;
    while (t != NULL) {
        next = t->next;
        internStarRec_PAL_free(t);
        t = next;
    }
    p = timerMgr->list;
    if (p == g) {
        timerMgr->list = g->next;
    } else {
        timerGroupFound = 0;
        while (p->next != NULL && timerGroupFound == 0) {
            if (p->next == g) {
                p->next = g->next;
                timerGroupFound = 1;
            } else {
                p = p->next;
            }
        }
    }
    internStarRec_PAL_free(g);
    g = NULL;
    *group = NULL;
    StarRec_PAL_MutexSignal(timerMgr->mutex);
    return 0;
}

int StarRec_PAL_TimerGetGranularity(void)
{
    return 250;
}

uint64_t StarRec_PAL_TimerGetTickResolution(void)
{
    return 1000000000;
}

uint64_t StarRec_PAL_TimerGetTickCount(void)
{
    struct timespec ts;
    uint64_t ret;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0)
        ret = (uint64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
    else
        ret = (uint64_t)-1;
    return ret;
}

int64_t StarRec_PAL_TimerDiffTickCounts(int64_t from, int64_t to)
{
    int64_t d;

    if (to >= from)
        d = to - from;
    else
        d = (from - to) * -1;
    return d;
}

typedef struct {
    int sec;
    int min;
    int hour;
    int mday;
    int mon;
    int year;
    int wday;
} PalTime;

int hb_clock_gettime(struct timespec *ts);

int StarRec_PAL_getRealTime(PalTime *t)
{
    struct timespec ts;
    struct tm *tm;
    int ret = 0;

    if (t == NULL) {
        ret = 1;
    } else if (hb_clock_gettime(&ts) == 0) {
        tm = localtime(&ts.tv_sec);
        if (tm == NULL) {
            ret = 5;
        } else {
            t->sec = tm->tm_sec;
            t->min = tm->tm_min;
            t->hour = tm->tm_hour;
            t->mday = tm->tm_mday;
            t->mon = tm->tm_mon + 1;
            t->year = tm->tm_year + 1900;
            t->wday = tm->tm_wday;
        }
    }
    return ret;
}
