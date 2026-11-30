#ifndef MP4_PARSER_H
#define MP4_PARSER_H

#include <stdint.h>
#include <semaphore.h>
#include "mp4_vstream.h"

typedef void *MP4FileHandle;
typedef uint32_t MP4TrackId;

MP4TrackId MP4FindTrackId(MP4FileHandle file, uint16_t index, const char *type, uint8_t subType);
const char *MP4GetTrackMediaDataName(MP4FileHandle file, MP4TrackId trackId);
uint8_t MP4GetTrackEsdsObjectTypeId(MP4FileHandle file, MP4TrackId trackId);

struct mp4_mmf {
    int f0;
    void *f4;
    int f8;
    unsigned int flags;
    int f10;
    char pad14[0x418 - 0x14];
    int f418;
    char pad41c[0x470 - 0x41c];
    struct mp4_filter *filter;
    char pad474[0x47c - 0x474];
    void *f47c;
    char pad480[0x488 - 0x480];
};

struct mp4_timebase {
    void *pad[4];
    int64_t (*now)(void *, int);
};

struct mp4_chunkref {
    int track;
    int chunk;
    int f8;
};

struct mp4_entry {
    int type;
    int offset;
    int64_t time;
    int size;
    int pad14;
};

struct mp4_list {
    void *owner;
    int size;
    int count;
    int padc;
    struct mp4_entry *entries;
};

struct mp4_stts {
    int count;
    int delta;
};

struct mp4_pair {
    void *p0;
    void *p4;
    short f8;
    short len;
    short off;
    short fe;
};

struct mp4_track {
    int id;
    char pad4[0x10 - 4];
    int nframes;
    int timescale;
    int64_t f18;
    int64_t dur;
    char pad28[0x128 - 0x28];
    int nchunks;
    int64_t *offs;
    int *first;
    int *num;
    short *f138;
    int *sizes;
    int f140;
    int pad144;
    int f148;
    int *f14c;
    int stts_count;
    struct mp4_stts *stts;
    int f158;
    void *f15c;
    int f160;
    int pad164;
    short f168;
    char pad16a[0x264 - 0x16a];
    void *f264;
    short f268;
    char pad26a[0x270 - 0x26a];
    char n270;
    char n271;
    char pad272[2];
    struct mp4_pair *e274;
    struct mp4_pair *e278;
    int pad27c;
};

struct mp4_mba {
    void *pad[2];
    int (*get)(void *, int *, int *);
};

struct mp4_trk {
    int f0;
    int size;
    int kind;
    int fc;
    int64_t time;
    int f18;
    short f1c;
    short f1e;
};

struct mp4_link {
    struct mp4_track *track;
    sem_t sem;
    int waiting;
    int playing;
    int f14;
    struct mmf_mra_pool *pool;
    struct mmf_mra *mra;
    struct mp4_mba *mba;
    void *mbac;
    int nelem;
};

struct mp4_format {
    int f0;
    int fourcc;
    char pad8[0x408 - 8];
    int f408;
    char pad40c[0x460 - 0x40c];
};

struct mp4_channel {
    int f0;
    void *f4;
    int f8;
    unsigned int flags;
    struct mp4_format fmt;
    struct mp4_filter *filter;
    int pad474[3];
    struct mp4_link *link;
    int pad484;
};

#endif
