#include "sse.h"
#include "band_monitor.h"

typedef struct {
    unsigned short rate;
    unsigned short n;
    unsigned short bands;
    unsigned short div;
    float speed;
    float ratio;
    float limits[2];
} BandConfig;

extern int mem_scratch(SseMem *const m, const int size, const int count, void **const out);
extern int clear_rows(BandMonitor *);

int band_monitor_new(SseMem *const m, const BandConfig *cfg, BandMonitor **const out, BandLevels **levels)
{
    int ret;
    int i;
    BandMonitor *s = 0;
    int n = 0;
    BandLevels *o;

    if (out == 0 || levels == 0 || cfg == 0)
        ret = 0x101;
    else if (*out != 0 && *levels != 0)
        ret = 0x104;
    else if ((*out != 0 && *levels == 0) || (*out == 0 && *levels != 0))
        ret = 0x101;
    else {
        n = cfg->n;
        *levels = 0;
        *out = 0;
        ret = mem_bytes(m, sizeof(BandLevels), (void **)levels);
        o = *levels;
        if (ret == 0)
            ret = mem_alloc(m, n, 1, (void **)&o->flags[0]);
        if (ret == 0)
            ret = mem_alloc(m, n, 1, (void **)&o->flags[1]);
        if (ret == 0) {
            ret = mem_bytes(m, sizeof(BandMonitor), (void **)out);
            s = *out;
        }
    }
    if (ret == 0) {
        float ratio;
        int bands;

        s->n = n;
        s->frames = 0;
        s->speed = cfg->speed;
        s->ratio = cfg->ratio;
        s->limits[0] = cfg->limits[0];
        s->limits[1] = cfg->limits[1];
        bands = cfg->bands;
        s->bands = bands;
        ratio = (float)cfg->rate / (float)cfg->div;
        s->low = (short)(220.0f * ratio);
        s->high = (short)(4000.0f * ratio);
        s->high = n < s->high ? n : s->high;
        ret = mem_alloc(m, bands, sizeof(Band), (void **)&s->band);
    }
    if (ret == 0)
        ret = mem_scratch(m, n, 1, &s->scratch);
    if (ret == 0) {
        for (i = 0; ret == 0 && i < s->bands; i++) {
            ret = mem_alloc(m, n, 4, (void **)&s->band[i].power);
            if (ret == 0)
                ret = mem_alloc(m, n, 4, (void **)&s->band[i].smooth);
        }
    }
    if (ret == 0)
        ret = clear_rows(s);
    return ret;
}
