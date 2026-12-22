#ifndef STATS_H
#define STATS_H

typedef struct channel_stats {
    unsigned f0;
    unsigned f4;
    unsigned rxXoff;
    unsigned rxXon;
    unsigned f10;
    unsigned f14;
    unsigned f18;
    unsigned txXoff;
    unsigned txXon;
    unsigned f24;
    unsigned f28;
    unsigned f2c;
} channel_stats_t;

typedef struct stats {
    unsigned startTime;
    unsigned attachTime;
    unsigned loopTime;
    unsigned fc;
    unsigned irqMin;
    unsigned irqMax;
    unsigned irqTotal;
    unsigned rxWatchdog;
    unsigned txWatchdog;
    channel_stats_t *channels;
} stats_t;

extern stats_t stats __asm__("d_08052738");

#endif
