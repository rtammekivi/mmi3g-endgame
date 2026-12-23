#include "sse.h"

typedef struct {
    float *mag, *smooth, *logs;
} Levels;

typedef struct {
    int n;
    float up, down;
    float *mag, *smooth, *logs;
    void *hooks;
} Tracker;

typedef struct {
    int n;
    float speed;
    short up, down;
} TrackerConfig;

extern float level_curve(short level, float speed);
extern int null_check(void *p);

int tracker_new(SseMem *mem, const TrackerConfig *config, Tracker **trackers, Levels **levels)
{
    int ret;
    Tracker *tracker = 0;
    Levels *out = 0;

    if (trackers == 0 || levels == 0 || config == 0)
        ret = 0x101;
    else if (*trackers != 0 && *levels != 0)
        ret = 0x104;
    else if ((*trackers != 0 && *levels == 0) || (*trackers == 0 && *levels != 0))
        ret = 0x101;
    else {
        *levels = 0;
        *trackers = 0;
        ret = mem_bytes(mem, sizeof(Levels), (void **)levels);
        out = *levels;
        if (ret == 0) {
            ret = mem_bytes(mem, sizeof(Tracker), (void **)trackers);
            tracker = *trackers;
        }
    }
    if (ret == 0)
        ret = mem_alloc(mem, config->n, 4, (void **)&tracker->mag);
    if (ret == 0)
        ret = mem_alloc(mem, config->n, 4, (void **)&tracker->smooth);
    if (ret == 0)
        ret = mem_alloc(mem, config->n, 4, (void **)&tracker->logs);
    if (ret == 0) {
        tracker->n = config->n;
        tracker->up = level_curve(config->up, config->speed);
        tracker->down = level_curve(config->down, config->speed);
        out->logs = tracker->logs;
        out->smooth = tracker->smooth;
        out->mag = tracker->mag;
        ret = null_check(tracker);
    }
    return ret;
}
