#include <stdlib.h>
#include <string.h>

#include "mpega_tags.h"

struct mpega_xing {
    int id;
    int layer;
    int mode;
    int rate;
    int f10;
    int flags;
    int frames;
    int bytes;
    int scale;
    int info;
    unsigned char toc[100];
};

extern const char s_duration[] __asm__("s_081f695c");
int mpega_frame_bitrate(unsigned char *h, int *rate) __asm__("FUN_0810a320");
int mpega_find_header(unsigned char *buf, int len, int *offset, unsigned char *ref);
int mpega_xing_parse(struct mpega_xing *x, unsigned char *h, int len);


#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])
int mpega_parse_frames(struct mpega_tags *t, long long remain, unsigned char *buf, long long len)
{
    struct mpega_xing x;
    int off;
    int sr;
    int fourcc;
    int br;
    int channels;
    long long dur;
    long long spf;
    long long secs;
    unsigned char *h;
    int lsf;
    int layer;

    memset(&x, 0, sizeof(x));
    dur = 0;
    if (mpega_find_header(buf, len, &off, NULL) != 0 || t->count > 98)
        return 0;
    h = buf + off;
    br = mpega_frame_bitrate(h, &sr);
    layer = 3 - ((h[1] & 6) >> 1);
    lsf = (((signed char)h[1] >> 3) ^ 1) & 1;
    channels = (h[3] & 0xc0) >> 6 == 3 ? 1 : 2;
    if (lsf) {
        if (layer == 0)
            fourcc = FCC("M2A1");
        else if (layer == 1)
            fourcc = FCC("M2A2");
        else if (sr >= 16000 && sr <= 24000 && layer == 2)
            fourcc = FCC("M2AP");
        else
            fourcc = FCC("M2A3");
    } else {
        if (layer == 0)
            fourcc = FCC("M1A1");
        else if (layer == 1)
            fourcc = FCC("M1A2");
        else
            fourcc = FCC("M1A3");
    }
    if (remain != 0) {
        remain -= t->f0 + off;
        if (br != 0)
            dur = remain * 8000 / br;
    }
    if (mpega_xing_parse(&x, h, len - off)) {
        sr = x.rate;
        channels = 2;
        if (x.mode == 3)
            channels = 1;
        if (x.flags & 3) {
            spf = 384;
            if (x.layer)
                spf = 1152;
            if (lsf)
                spf /= 2;
            if (sr != 0) {
                secs = x.frames * spf / sr;
                if (secs != 0) {
                    br = x.bytes / secs / 125;
                    dur = x.frames * spf * 1000000 / sr;
                }
            }
        }
    }

    if ((t->name[t->count] = strdup("TrackCount")) == NULL)
        return 0;
    if ((t->value[t->count] = malloc(4)) == NULL)
        return 0;
    t->b[t->count] = FCC("NUM4");
    *(int *)t->value[t->count] = 1;
    t->c[t->count] = 4;
    t->owned[t->count] = 1;
    if (++t->count > 98)
        return 0;

    if ((t->name[t->count] = strdup("MediaType")) == NULL)
        return 0;
    if ((t->value[t->count] = malloc(4)) == NULL)
        return 0;
    t->b[t->count] = FCC("NUM4");
    *(int *)t->value[t->count] = 0x80000004;
    t->c[t->count] = 4;
    t->owned[t->count] = 1;
    if (++t->count > 98)
        return 0;

    if ((t->name[t->count] = strdup("Fourcc")) == NULL)
        return 0;
    if ((t->value[t->count] = malloc(4)) == NULL)
        return 0;
    t->b[t->count] = FCC("NUM4");
    *(int *)t->value[t->count] = fourcc;
    t->c[t->count] = 4;
    t->owned[t->count] = 1;
    if (++t->count > 98)
        return 0;

    if (dur != 0) {
        if ((t->name[t->count] = strdup(s_duration)) == NULL)
            return 0;
        if ((t->value[t->count] = malloc(8)) == NULL)
            return 0;
        t->b[t->count] = FCC("NUM8");
        *(long long *)t->value[t->count] = dur;
        t->c[t->count] = 8;
        t->owned[t->count] = 1;
        if (++t->count > 98)
            return 0;
    }

    if (br != 0) {
        if ((t->name[t->count] = strdup("Bitrate")) == NULL)
            return 0;
        if ((t->value[t->count] = malloc(4)) == NULL)
            return 0;
        t->b[t->count] = FCC("NUM4");
        *(int *)t->value[t->count] = br * 1000;
        t->c[t->count] = 4;
        t->owned[t->count] = 1;
        if (++t->count > 98)
            return 0;
    }

    if (sr != 0) {
        if ((t->name[t->count] = strdup("Samplerate")) == NULL)
            return 0;
        if ((t->value[t->count] = malloc(4)) == NULL)
            return 0;
        t->b[t->count] = FCC("NUM4");
        *(int *)t->value[t->count] = sr;
        t->c[t->count] = 4;
        t->owned[t->count] = 1;
        if (++t->count > 98)
            return 0;
    }

    if ((t->name[t->count] = strdup("Channels")) == NULL)
        return 0;
    if ((t->value[t->count] = malloc(4)) == NULL)
        return 0;
    t->b[t->count] = FCC("NUM4");
    *(int *)t->value[t->count] = channels;
    t->c[t->count] = 4;
    t->owned[t->count] = 1;
    t->count++;
    return 1;
}
