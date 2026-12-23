#ifndef BAND_MONITOR_H
#define BAND_MONITOR_H

typedef struct {
    float *power;
    float *smooth;
    float level;
    float peaks[7];
    float floors[7];
    int hold;
} Band;

typedef struct {
    int (*fn)(int id, int a, int b, int type, void *data, int arg);
    int arg;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[4];
} Hooks;

typedef struct {
    int n;
    float speed;
    int frames;
    int bands;
    Band *band;
    float ratio;
    float limits[2];
    short low;
    short high;
    void *scratch;
    Hooks *hooks;
} BandMonitor;

typedef struct {
    float ratio;
    char *flags[2];
    float low;
    float high;
    float level[2];
} BandLevels;

#endif
