/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac __floatdisf=0x08295080 */
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

struct Mp4HandleRec {
    unsigned char *data;
};

struct Mp4Track;
struct Mp4Media;

struct Mp4VideoInfo {
    u32 width;
    u32 height;
    u32 size;
};

struct Mp4AudioInfo {
    u32 bitrate;
    u32 frame;
    u32 rate;
    u32 channels;
};

struct NvEsStreamInfo {
    int vtype;
    u32 width;
    u32 height;
    float fps;
    int x10;
    unsigned char profile;
    int cs0;
    int cs1;
    int cs2;
    int cs3;
    unsigned char level;
    int x2c;
    int x30;
    int atype;
    u32 channels;
    u32 rate;
    u32 bits;
    u32 bitrate;
    long long dur[2];
};

struct NvEsSink {
    virtual void f0();
    virtual void f1();
    virtual void Info(NvEsStreamInfo *info);
};

struct NvEsDmx {
    NvEsStreamInfo info;
    char *name;
    NvEsSink *sink;
    void *file;
    Mp4HandleRec *buf;
    unsigned char ntracks;
    int x6c;
    int need_hdr;
    int need_audio;
    int seeked;
    u32 max_bitrate;
    u32 avg_bitrate;
    int mode;
    unsigned char *hdr;
    unsigned hdr_len;
    void *obj[2];
    u32 ids[2];
    float rate[2];
    int type[2];
    long long dur[2];
    int eos[2];
    u32 scale[2];
    long long pos[2];
    long long seq[2];
};

void nv_es_reset(NvEsDmx *d) __asm__("FUN_08121260");
int mp4_file_close(void *f) __asm__("FUN_0812f480");
int mp4_file_open(void **f, const char *name, int flags) __asm__("FUN_0812f660");
int mp4_select_tracks(void *f, u32 *ids, unsigned char *count) __asm__("FUN_08122080");
int mp4_new_handle(u32 size, Mp4HandleRec **out) __asm__("FUN_081346c0");
int mp4_get_handle_size(Mp4HandleRec *h, u32 *out) __asm__("FUN_081348a0");
int mp4_dispose_handle(Mp4HandleRec *h) __asm__("FUN_081348e0");
int mp4_get_track(void *f, u32 id, Mp4Track **t) __asm__("FUN_0812fe20");
int mp4_track_media(Mp4Track *t, Mp4Media **m) __asm__("FUN_0812d240");
int mp4_track_reader(Mp4Track *t, void **r) __asm__("FUN_0812d7e0");
int mp4_rd_sample_entry(void *r, Mp4HandleRec **h, u32 *type) __asm__("FUN_0812e7e0");
int mp4_media_time_scale(Mp4Media *m, u32 *scale) __asm__("FUN_08131600");
int mp4_media_sample_count(Mp4Media *m, u32 *count) __asm__("FUN_081316e0");
int mp4_media_dts(Mp4Media *m, u32 n, u64 *dts, u64 *cts, s32 *dur) __asm__("FUN_08133220");
int mp4_media_decoder_info(Mp4Media *m, u32 index, u32 *object_type, u32 *stream_type, u32 *buffer_size,
                           u32 *upstream, u32 *max_bitrate, u32 *avg_bitrate, char **h) __asm__("FUN_08132100");
int mp4_rd_video_info(void *r, Mp4VideoInfo *out) __asm__("FUN_081309e0");
int mp4_rd_header(void *r, Mp4HandleRec **h) __asm__("FUN_08130960");
int mp4_rd_audio_info(void *r, Mp4AudioInfo *out) __asm__("FUN_08130b80");

int nv_es_probe(NvEsDmx *d) __asm__("FUN_081212c0");
int nv_es_probe(NvEsDmx *d)
{
    u32 nsamp;
    void *rd;
    Mp4AudioInfo ainfo;
    u32 scale;
    Mp4VideoInfo vinfo;
    s32 dur;
    u64 dts;
    Mp4Track *trk;
    u64 cts;
    u32 hdr_len;
    u32 otype;
    Mp4HandleRec *hdr;
    int n;
    u32 count;
    int i;
    u32 stype;
    Mp4HandleRec *h;
    u32 bufsize;
    Mp4Media *media;
    unsigned int slot;
    int r;
    u32 fourcc;

    d->x6c = 1;
    d->need_hdr = 1;
    d->need_audio = 0;
    nv_es_reset(d);
    d->ntracks = 0;
    trk = 0;
    media = 0;
    h = 0;
    if (d->file) {
        mp4_file_close(d->file);
        d->file = 0;
    }
    r = mp4_file_open(&d->file, d->name, 0);
    if (r)
        goto fail;
    mp4_select_tracks(d->file, d->ids, &d->ntracks);
    if (__builtin_expect(d->ntracks == 0, 0))
        return 0x80000018;
    r = mp4_new_handle(0, &h);
    if (r)
        goto fail;
    otype = 0;
    n = d->ntracks;
    for (i = 0; i < d->ntracks; i++) {
        r = mp4_get_track(d->file, d->ids[i], &trk);
        if (r)
            goto fail;
        r = mp4_track_media(trk, &media);
        if (r)
            goto fail;
        r = mp4_track_reader(trk, &rd);
        if (r)
            goto fail;
        r = mp4_rd_sample_entry(rd, &h, &fourcc);
        if (r) {
            n--;
            continue;
        }
        switch (fourcc) {
        case 0x6d703461:
            d->type[1] = 4;
            slot = 1;
            break;
        case 0x73616d72:
            d->type[1] = 3;
            slot = 1;
            break;
        case 0x6d703476:
            d->type[0] = 0;
            slot = 0;
            break;
        case 0x73323633:
            d->type[0] = 1;
            slot = 0;
            break;
        case 0x61766331:
            d->type[0] = 2;
            slot = 0;
            break;
        default:
            n--;
            continue;
        }
        d->obj[slot] = rd;
        r = mp4_media_time_scale(media, &scale);
        if (r)
            goto fail;
        d->scale[slot] = scale;
        r = mp4_media_sample_count(media, &count);
        mp4_media_dts(media, count, &dts, &cts, &dur);
        d->dur[slot] = (dts + dur) * 1000000 / scale;
        nsamp = 0;
        mp4_media_sample_count(media, &nsamp);
        u32 *bufp = &bufsize;
        u32 *otp = &otype;
        d->rate[slot] = (float)(scale * nsamp) / (float)(dts + dur);
        mp4_media_decoder_info(media, 1, otp, &stype, bufp, 0, &d->max_bitrate, &d->avg_bitrate, 0);
        if (slot == 1 && d->type[1] == 4 && (otype == 0x69 || otype == 0x6b))
            d->type[1] = 6;
    }
    d->ntracks = n;
    if (__builtin_expect(d->ntracks == 0, 0))
        return 0x80000018;
    r = mp4_new_handle(0, &d->buf);
    if (r)
        goto fail;
    for (i = 0; i < 2; i++)
        d->info.dur[i] = d->dur[i];
    d->info.fps = d->rate[0];
    d->info.bitrate = d->avg_bitrate;
    d->info.bits = 16;
    d->info.atype = d->type[1];
    d->info.vtype = d->type[0];
    if (d->type[1] != 5) {
        if (d->type[1] != 4) {
            d->info.channels = 2;
            d->info.rate = d->scale[1];
        } else {
            r = mp4_rd_audio_info(d->obj[1], &ainfo);
            if (r)
                goto fail;
            d->info.channels = ainfo.channels;
            d->info.rate = ainfo.rate;
        }
    } else if (d->type[0] == 5) {
        d->info.rate = (u32)d->rate[0];
    }
    if (d->type[0] != 5) {
        r = mp4_rd_video_info(d->obj[0], &vinfo);
        if (r)
            goto fail;
        d->info.height = vinfo.height;
        d->info.width = vinfo.width;
        r = mp4_rd_header(d->obj[0], &hdr);
        if (r)
            goto fail;
        hdr_len = 0;
        r = mp4_get_handle_size(hdr, &hdr_len);
        if (r) {
            mp4_dispose_handle(hdr);
            goto fail;
        }
        if (d->type[0] == 2) {
            unsigned char *p = hdr->data;
            unsigned char *end = p + hdr_len;
            while (p + 4 < end) {
                register int hold __asm__("r6");
                __asm__("" : "=r"(hold) : "r"(p));
                const unsigned char *q = p;
                u32 len = *q++ << 24;
                __asm__("" : "=r"(q), "=r"(hold) : "0"(q), "1"(hold));
                len |= *q << 16;
                len |= p[2] << 8;
                len |= p[3];
                p += 4;
                if (len) {
                    if ((*p & 0x1f) == 7)
                        goto found;
                    p += len;
                }
            }
            r = 1;
            __asm__("" : : "r"(r));
            mp4_dispose_handle(hdr);
            goto fail;
        found:
            d->info.profile = p[1];
            d->info.cs0 = (p[2] & 0x80) != 0;
            d->info.cs1 = (p[2] >> 6) & 1;
            d->info.cs2 = (p[2] >> 5) & 1;
            d->info.cs3 = (p[2] >> 4) & 1;
            d->info.level = p[3];
        }
        r = mp4_dispose_handle(hdr);
        if (r)
            goto fail;
    }
    d->sink->Info(&d->info);
fail:
    if (__builtin_expect(h && mp4_dispose_handle(h), 0))
        return 0x8000000a;
    return r ? 0x8000000a : 0;
}
