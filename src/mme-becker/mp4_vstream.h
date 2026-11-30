#ifndef MP4_VSTREAM_H
#define MP4_VSTREAM_H

#include <stdint.h>
#include <pthread.h>
#include <semaphore.h>

struct mmf_readlist;
struct mp4_list;
struct mp4_mmf;
struct mmf_graph;
struct mp4_track;
struct mp4_chunkref;
struct mmf_mra;
struct mp4_trk;
struct meta_tags;

struct mp4_vt {
    int pad0;
    int pad4;
    int64_t (*read2)(void *, void *, int64_t);
    int64_t (*read)(void *, void *, int64_t);
    int pad10;
    int64_t (*seek)(void *, int64_t, int);
    int pad18;
    int64_t (*size)(void *);
};

struct mp4_src {
    int pad;
    struct mp4_vt *vt;
    void *ctrl;
    void *cookie;
};

struct vstream {
    unsigned char *buf;
    int pad4;
    int64_t limit;
    uint64_t pos;
    uint64_t base;
    uint64_t end;
    uint64_t size;
    unsigned char type;
    unsigned char flag;
    char pad32[14];
    struct mp4_src *src;
};

struct mp4_priv {
    pthread_mutex_t lock;
    struct mmf_readlist *readlist;
    struct mp4_list *list;
    char pad10[0x18 - 0x10];
    int track;
    int pending;
    int64_t pending_pos;
    int speed;
    int f2c;
    int f30;
    char pad34[0x40 - 0x34];
    int f40;
    int f44;
    int f48;
    void *output;
    void *stream;
    void *stream_arg;
    struct mmf_mra *mra;
    void *f5c;
    struct mmf_buf *f60;
    int pad64;
    int64_t pos;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    struct mp4_track *tracks;
    int ntracks;
    int nchannels;
    void *f94;
    void *f98;
    int nrefs;
    struct mp4_chunkref *refs;
    void *file;
    char pada8[0xc0 - 0xa8];
    int64_t duration;
    int64_t fc8;
    uint64_t timescale;
    struct mp4_trk *trk;
    int *fdc;
    int cur_audio;
    int naudio;
    int cur_video;
    int nvideo;
    short *audio_tracks;
    void *ff4;
    short *video_tracks;
    void *ffc;
    int f100;
    pthread_mutex_t mutex;
    pthread_mutex_t state_mutex;
    int pad114;
    sem_t sem118;
    sem_t sem120;
    int state;
    int f12c;
    int trick_time;
    struct meta_tags *tags;
    char pad138[0x13c - 0x138];
    void *resources;
    void (*post)(void *, int, void *, int);
};

struct mp4_channel;

struct mp4_filter {
    int type;
    char *name;
    struct mp4_mmf *mmf;
    struct mp4_channel *channels;
    struct mp4_priv *priv;
    int f14;
    struct mmf_graph *graph;
};

int64_t vstream_remaining(struct vstream *vs);
int vstream_open(struct vstream *vs, struct mp4_src *src, int64_t len, unsigned char type, unsigned char flag);
void vstream_close(struct vstream *vs);
int64_t vstream_fill(struct vstream *vs, uint64_t pos);
int64_t vstream_read(struct vstream *vs, void *buf, unsigned int n);
int64_t vstream_tell(struct vstream *vs);
int vstream_seek(struct vstream *vs, uint64_t pos);
int64_t vstream_length(struct vstream *vs);
int vstream_read_box(struct vstream *vs, char *type);

#endif
