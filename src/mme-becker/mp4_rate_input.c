#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <semaphore.h>
#include "mp4_meta.h"
#include "mp4_parser.h"

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

extern char s_soun[] __asm__("s_081ea4f8");
extern char s_vide[] __asm__("s_081ea500");
extern char s_m4ac[] __asm__("s_081ea150");
extern char s_m1a3[] __asm__("s_081ea148");
extern char s_nolang[] __asm__("s_081ea570");

void AoLog(int level, const char *fmt, ...);
int MmfGetInputStream(struct mp4_channel *ch, struct mp4_src **src);
int MmfGetGraphParams(struct mmf_graph *graph, unsigned int *params);
struct meta_tags *mp4_read_metadata(struct mp4_src *src);
int parse_avcc_box(unsigned char *p, void *a, short *offset);
int supported_type(char *type);
int count_supported_formats(MP4FileHandle file, struct mp4_track *tracks, int ntracks);
int channel_from_fourcc(struct mp4_channel *ch, int n, int fourcc);
const char *iso639_code3_to_code2(const char *code3);
int MP4ReadCb_vstream();
int MP4SeekCb_vstream();
int64_t MP4TellCb_vstream();
int64_t MP4LengthCb_vstream();
MP4FileHandle MP4ReadExternalIO(int (*read)(), int (*seek)(), int64_t (*tell)(), int64_t (*size)(), void *handle,
                                unsigned int verbosity);
int MP4Close(MP4FileHandle file);
unsigned int MP4GetNumberOfTracks(MP4FileHandle file, const char *type, unsigned char subtype);
unsigned int MP4GetTrackMaxSampleSize(MP4FileHandle file, MP4TrackId id);
unsigned int MP4GetTrackNumberOfSamples(MP4FileHandle file, MP4TrackId id);
uint64_t MP4GetTrackDuration(MP4FileHandle file, MP4TrackId id);
uint64_t MP4ConvertFromTrackDuration(MP4FileHandle file, MP4TrackId id, uint64_t duration, unsigned int scale);
const char *MP4GetTrackType(MP4FileHandle file, MP4TrackId id);
unsigned int MP4GetStscNumEntries(MP4FileHandle file, MP4TrackId id);
int MP4GetStscTableEntry(MP4FileHandle file, MP4TrackId id, int index, int *first, int *spc, int *sdi);
int MP4GetStcoNumChunks(MP4FileHandle file, MP4TrackId id);
int MP4GetStcoChunkOffset(MP4FileHandle file, MP4TrackId id, int index);
unsigned int MP4GetSampleSize(MP4FileHandle file, MP4TrackId id, unsigned int sample);
short MP4GetTrackLanguage(MP4FileHandle file, MP4TrackId id);
int MP4GetTrackESConfiguration(MP4FileHandle file, MP4TrackId id, unsigned char **cfg, unsigned int *len);
unsigned int MP4AV_AacConfigGetSamplingRate(unsigned char *cfg);
unsigned char MP4AV_AacConfigGetChannels(unsigned char *cfg);
unsigned int MP4GetSttsNumEntries(MP4FileHandle file, MP4TrackId id);
int MP4GetSttsTableEntry(MP4FileHandle file, MP4TrackId id, int index, int *count, int *delta);
unsigned int MP4GetCttsNumEntries(MP4FileHandle file, MP4TrackId id);
int MP4GetCttsTableEntry(MP4FileHandle file, MP4TrackId id, int index, int *count, int *offset);
unsigned int MP4GetTrackTimeScale(MP4FileHandle file, MP4TrackId id);
unsigned int MP4GetTrackBitRate(MP4FileHandle file, MP4TrackId id);
int MP4GetTrackAudioChannels(MP4FileHandle file, MP4TrackId id);
int MP4GetTrackH264AVC1(MP4FileHandle file, MP4TrackId id, unsigned char **data, unsigned int *size);
int MP4GetTrackH264AVCC(MP4FileHandle file, MP4TrackId id, unsigned char **data, unsigned int *size);
double MP4GetTrackVideoFrameRate(MP4FileHandle file, MP4TrackId id);
unsigned short MP4GetTrackVideoWidth(MP4FileHandle file, MP4TrackId id);
unsigned short MP4GetTrackVideoHeight(MP4FileHandle file, MP4TrackId id);

int mp4_rate_input(struct mp4_channel *ch, struct mp4_format *fmt, int flag)
{
    struct vstream vs;
    struct mp4_src *stream;
    struct mp4_filter *filter = ch->filter;
    uint64_t dur;
    int ret;
    short cfgoff = 0;
    int maxsize = 0;
    int nfmt = 0;
    int minsize = 0x7fffffff;
    unsigned int params;
    unsigned char *cfg = 0;
    unsigned int cfglen;
    const char *name;
    const char *type;
    int i;
    int j;
    int k;
    int e;
    int first;
    int nch;
    unsigned int fourcc;
    int na;
    int nv;
    char fmtname[8];
    int rate;
    unsigned int nchan;
    struct mp4_track *trk;
    int id;
    int tmp;
    char lang[4];
    const char *p;
    short langcode;
    char *q;
    int64_t minoff;

    if (ch == 0 || ch->filter == 0 || fmt == 0)
        return 22;
    if ((ret = MmfGetInputStream(ch, &stream)) != 0)
        return ret;
    if (stream->vt->seek(stream->cookie, 0, 0) == -1)
        return 0xfa2;
    if (MmfGetGraphParams(filter->graph, &params) == 0 && (params & 1)) {
        filter->priv->tags = mp4_read_metadata(stream);
        stream->vt->seek(stream->cookie, 0, 0);
    }
    filter->priv->state = 16;
    filter->priv->f12c = 0x100;
    if (vstream_open(&vs, stream, 20000, 1, 1) != 0)
        return 0x30;
    filter->priv->file = MP4ReadExternalIO(MP4ReadCb_vstream, MP4SeekCb_vstream, MP4TellCb_vstream,
                                           MP4LengthCb_vstream, &vs, 0);
    if (filter->priv->file == 0) {
        vstream_close(&vs);
        return 0x30;
    }
    filter->priv->ntracks = MP4GetNumberOfTracks(filter->priv->file, 0, 0);
    if (filter->priv->ntracks <= 0) {
        MP4Close(filter->priv->file);
        filter->priv->file = 0;
        vstream_close(&vs);
        return 0x30;
    }
    filter->priv->tracks = calloc(1, filter->priv->ntracks * sizeof(struct mp4_track));
    filter->priv->nvideo = MP4GetNumberOfTracks(filter->priv->file, "video", 0);
    filter->priv->naudio = MP4GetNumberOfTracks(filter->priv->file, "audio", 0);
    filter->priv->cur_audio = 0;
    filter->priv->cur_video = 0;
    if (filter->priv->naudio > 0) {
        filter->priv->ff4 = calloc(1, filter->priv->naudio * 4);
        filter->priv->audio_tracks = calloc(1, filter->priv->naudio * sizeof(short));
        nfmt++;
    }
    if (filter->priv->nvideo > 0) {
        filter->priv->ffc = calloc(1, filter->priv->nvideo * sizeof(short));
        filter->priv->video_tracks = calloc(1, filter->priv->nvideo * sizeof(short));
        nfmt++;
    }
    filter->priv->f30 = stream->vt->size(stream->cookie);
    filter->priv->nrefs = 0;
    filter->priv->nchannels = count_supported_formats(filter->priv->file, filter->priv->tracks, filter->priv->ntracks);
    if (filter->priv->nchannels == 0) {
        AoLog(6, "mp4_parser:  No supported formats");
        MP4Close(filter->priv->file);
        filter->priv->file = 0;
        vstream_close(&vs);
        return 0x30;
    }
    filter->channels = calloc(1, filter->priv->nchannels * sizeof(struct mp4_channel));
    filter->priv->trk = calloc(1, filter->priv->nchannels * sizeof(struct mp4_trk));
    filter->priv->fdc = calloc(1, filter->priv->nchannels * sizeof(int));
    for (i = 0; i < filter->priv->nchannels; i++) {
        filter->channels[i].link = calloc(1, sizeof(struct mp4_link));
        if (filter->channels[i].link == 0) {
            MP4Close(filter->priv->file);
            filter->priv->file = 0;
            vstream_close(&vs);
            return 12;
        }
        sem_init(&filter->channels[i].link->sem, 0, 0);
        filter->priv->trk[i].f0 = -1;
    }
    if (filter->priv->tracks == 0) {
        MP4Close(filter->priv->file);
        filter->priv->file = 0;
        vstream_close(&vs);
        return 12;
    }
    filter->priv->f94 = calloc(1, filter->priv->nchannels * sizeof(short));
    filter->priv->f98 = calloc(1, filter->priv->nchannels * sizeof(short));
    nch = 0;
    na = 0;
    nv = 0;
    AoLog(6, "MP4Parser: Max Sample size is %u, Max file offset is %llu\n", 0x40000, 0x400000000000LL);
    for (i = 0; i < filter->priv->ntracks; i++) {
        rate = 0;
        nchan = 0;
        trk = &filter->priv->tracks[i];
        id = MP4FindTrackId(filter->priv->file, i, 0, 0);
        trk->id = i;
        name = MP4GetTrackMediaDataName(filter->priv->file, id);
        trk->maxsize = MP4GetTrackMaxSampleSize(filter->priv->file, id);
        trk->nframes = MP4GetTrackNumberOfSamples(filter->priv->file, id);
        AoLog(6, "MP4Parser: num_frames[%d] = %d \n", id, trk->nframes);
        trk->f8 = 1;
        dur = MP4GetTrackDuration(filter->priv->file, id);
        trk->f18 = MP4ConvertFromTrackDuration(filter->priv->file, id, dur, 1000) * 1000;
        AoLog(6, "MP4Parser: Track duration '%d' and %d found on trackid %d\n", (int)dur, (int)trk->f18, id);
        strcpy(fmtname, name);
        fourcc = FCC(strupr(fmtname));
        type = MP4GetTrackType(filter->priv->file, id);
        if (strcmp(type, s_soun) == 0) {
            tmp = MP4GetTrackEsdsObjectTypeId(filter->priv->file, id);
            switch (tmp) {
            case 0x40:
                fourcc = FCC("M4AC");
                strcpy(fmtname, s_m4ac);
                break;
            case 0x6b:
                fourcc = FCC("M1A3");
                strcpy(fmtname, s_m1a3);
                break;
            default:
                fourcc = 0;
                break;
            }
        }
        if (supported_type(fmtname)) {
            if ((trk->sizes = calloc(1, trk->nframes * 4 + 1)) == 0) {
                MP4Close(filter->priv->file);
                filter->priv->file = 0;
                vstream_close(&vs);
                return 12;
            }
            trk->nstsc = MP4GetStscNumEntries(filter->priv->file, id);
            trk->stsc = calloc(1, trk->nstsc * sizeof(struct mp4_stsc));
            for (j = 0; j < trk->nstsc; j++) {
                if (MP4GetStscTableEntry(filter->priv->file, id, j, &trk->stsc[j].first, &trk->stsc[j].spc, &tmp) == -1) {
                    AoLog(6, "MP4Parser: Error reading stsc from mp4 file\n");
                    MP4Close(filter->priv->file);
                    filter->priv->file = 0;
                    vstream_close(&vs);
                    return 0x30;
                }
                trk->stsc[j].sdi = tmp;
            }
            if ((trk->nchunks = MP4GetStcoNumChunks(filter->priv->file, id)) <= 0) {
                AoLog(6, "MP4Parser: Error reading stco from mp4 file");
                MP4Close(filter->priv->file);
                filter->priv->file = 0;
                vstream_close(&vs);
                return 0x30;
            }
            filter->priv->nrefs += trk->nchunks;
            trk->offs = calloc(1, trk->nchunks * sizeof(int64_t));
            trk->num = calloc(1, trk->nchunks * sizeof(int));
            trk->first = calloc(1, trk->nchunks * sizeof(int));
            trk->f138 = calloc(1, trk->nchunks * sizeof(short));
            e = 0;
            first = 0;
            for (k = 0; k < trk->nchunks; k++) {
                trk->offs[k] = MP4GetStcoChunkOffset(filter->priv->file, id, k + 1);
                if (trk->offs[k] <= 0) {
                    AoLog(6, "MP4Parser: Error reading chunk offset entry");
                    MP4Close(filter->priv->file);
                    filter->priv->file = 0;
                    vstream_close(&vs);
                    return 0x30;
                }
                if (trk->nstsc > e + 1 && trk->stsc[e + 1].first == k + 1)
                    e++;
                trk->num[k] = trk->stsc[e].spc;
                trk->f138[k] = trk->stsc[e].sdi;
                trk->first[k] = first;
                first += trk->num[k];
            }
            for (j = 1; j <= trk->nframes; j++) {
                trk->sizes[j - 1] = MP4GetSampleSize(filter->priv->file, id, j);
                if (maxsize < trk->sizes[j - 1])
                    maxsize = trk->sizes[j - 1];
                else if (trk->sizes[j - 1] < minsize)
                    minsize = trk->sizes[j - 1];
            }
            trk->f144 = maxsize;
            trk->f140 = minsize;
            if (strcmp(type, s_soun) == 0) {
                p = 0;
                langcode = MP4GetTrackLanguage(filter->priv->file, id);
                if (langcode != 0) {
                    meta_lang_unpack(langcode, lang);
                    p = iso639_code3_to_code2(lang);
                    if (p != 0)
                        memcpy(&((char *)filter->priv->ff4)[na * 4], p, 2);
                    else
                        memcpy(&((char *)filter->priv->ff4)[na * 4], s_nolang, 2);
                } else
                    memcpy(&((char *)filter->priv->ff4)[na * 4], s_nolang, 2);
                if (MP4GetTrackESConfiguration(filter->priv->file, id, &cfg, &cfglen)) {
                    trk->f15c = calloc(1, cfglen);
                    trk->f160 = cfglen;
                    trk->ncfg++;
                    memcpy(trk->f15c, cfg, cfglen);
                    free(cfg);
                    trk->f168 = cfgoff;
                    cfgoff += cfglen;
                    if (trk->f168 + cfglen > fmt->f408) {
                        AoLog(6, "MP4Parser: Not enough space in mmbuffer for decoder configs\n");
                        MP4Close(filter->priv->file);
                        filter->priv->file = 0;
                        vstream_close(&vs);
                        return 12;
                    }
                    rate = MP4AV_AacConfigGetSamplingRate(trk->f15c);
                    nchan = MP4AV_AacConfigGetChannels(trk->f15c);
                }
                trk->stts_count = MP4GetSttsNumEntries(filter->priv->file, id);
                trk->timescale = MP4GetTrackTimeScale(filter->priv->file, id);
                if (trk->stts_count > 0) {
                    trk->stts = calloc(1, trk->stts_count * sizeof(struct mp4_stts));
                    for (j = 0; j < trk->stts_count; j++) {
                        if (MP4GetSttsTableEntry(filter->priv->file, id, j, &trk->stts[j].count, &trk->stts[j].delta) != 0) {
                            AoLog(6, "MP4Parser: Error reading stts from mp4 file\n");
                            MP4Close(filter->priv->file);
                            filter->priv->file = 0;
                            vstream_close(&vs);
                            return 0x30;
                        }
                    }
                    trk->dur = ((int64_t)1000000 * trk->stts[0].delta + (trk->timescale >> 1)) / trk->timescale;
                }
                AoLog(6, "MP4Parser: trackAudioLang '%s'", &((char *)filter->priv->ff4)[na * 4]);
                filter->priv->audio_tracks[na] = i;
                na++;
            }
            if (strcmp(type, s_vide) == 0) {
                ((short *)filter->priv->ffc)[nv] = MP4GetTrackLanguage(filter->priv->file, id);
                AoLog(6, "MP4Parser: trackVideoLang '0x%x'\n", ((short *)filter->priv->ffc)[nv]);
                filter->priv->video_tracks[nv] = i;
                nv++;
            }
            if (channel_from_fourcc(filter->channels, nch, fourcc) == -1
                && (strcmp(type, s_vide) == 0 || strcmp(type, s_soun) == 0)) {
                filter->channels[nch].fmt.fourcc = fourcc;
                filter->channels[nch].fmt.f438 = MP4GetTrackDuration(filter->priv->file, id);
                AoLog(6, "MP4Parser: track duration again: %d track: %d\n", (int)filter->channels[nch].fmt.f438, id);
                filter->channels[nch].fmt.f440 = MP4GetTrackBitRate(filter->priv->file, id);
                filter->channels[nch].f0 = 4;
                filter->channels[nch].filter = filter;
                filter->channels[nch].f8 = 2;
                if (strcmp(type, s_soun) == 0) {
                    p = (const char *)&filter->channels[nch].fmt;
                    ((struct mp4_format *)p)->f0 = 0x80000004;
                    if ((filter->channels[nch].f4 = strdup("EncodedAudioOut")) == 0) {
                        MP4Close(filter->priv->file);
                        filter->priv->file = 0;
                        vstream_close(&vs);
                        return 12;
                    }
                    ((struct mp4_format *)p)->f10 = rate == 0 ? MP4GetTrackTimeScale(filter->priv->file, id) : rate;
                    ((struct mp4_format *)p)->f8 = nchan == 0 ? MP4GetTrackAudioChannels(filter->priv->file, id) : nchan;
                    if (trk->ncfg) {
                        q = (char *)filter->channels[nch].fmt.f1c;
                        ((struct mp4_format *)p)->f10 = rate;
                        ((struct mp4_format *)p)->f8 = nchan;
                        switch (*(unsigned char *)trk->f15c >> 3) {
                        case 1:
                            *q = 1;
                            break;
                        case 2:
                            *q = 2;
                            break;
                        case 3:
                            *q = 3;
                            break;
                        case 4:
                            *q = 4;
                            break;
                        case 5:
                            *q = 5;
                            break;
                        case 6:
                            *q = 6;
                            break;
                        default:
                            *q = 0xff;
                            break;
                        }
                        *(filter->channels[nch].fmt.f1c + 1) = 0;
                    }
                    AoLog(6, "MP4Parser: audio track duration frame: %d track: %d\n",
                          (int)filter->priv->tracks[nch].dur, id);
                    ((struct mp4_format *)p)->f408 = fmt->f408;
                    ((struct mp4_format *)p)->f40c = fmt->f40c;
                    ((struct mp4_format *)p)->f434 = 2;
                    ((struct mp4_format *)p)->f410 = 2;
                    ((short *)filter->priv->f94)[nch] = na - 1;
                    filter->channels[nch].link->track = &filter->priv->tracks[i];
                    nch++;
                } else if (strcmp(type, s_vide) == 0) {
                    if (MP4GetTrackH264AVC1(filter->priv->file, id, &cfg, &cfglen)) {
                        trk->f15c = calloc(1, cfglen);
                        trk->f160 = cfglen;
                        trk->ncfg++;
                        memcpy(trk->f15c, cfg, cfglen);
                        free(cfg);
                        trk->f168 = cfgoff;
                        cfgoff += cfglen;
                        MP4GetTrackH264AVCC(filter->priv->file, id, &cfg, &cfglen);
                        if ((ret = parse_avcc_box(cfg, trk->avcc, &cfgoff)) != 0)
                            return ret;
                        if (cfgoff > fmt->f408) {
                            AoLog(6, "MP4Parser: Not enough space in mmbuffer for decoder configs\n");
                            MP4Close(filter->priv->file);
                            filter->priv->file = 0;
                            vstream_close(&vs);
                            return 12;
                        }
                    }
                    trk->f148 = MP4GetCttsNumEntries(filter->priv->file, id);
                    trk->stts_count = MP4GetSttsNumEntries(filter->priv->file, id);
                    trk->timescale = MP4GetTrackTimeScale(filter->priv->file, id);
                    if (trk->stts_count > 0) {
                        trk->stts = calloc(1, trk->stts_count * sizeof(struct mp4_stts));
                        for (j = 0; j < trk->stts_count; j++) {
                            if (MP4GetSttsTableEntry(filter->priv->file, id, j, &trk->stts[j].count, &trk->stts[j].delta) != 0) {
                                AoLog(6, "MP4Parser: Error reading stts from mp4 file\n");
                                MP4Close(filter->priv->file);
                                filter->priv->file = 0;
                                vstream_close(&vs);
                                return 0x30;
                            }
                        }
                        trk->dur = ((int64_t)1000000 * trk->stts[0].delta + (trk->timescale >> 1)) / trk->timescale;
                    }
                    if (trk->f148 > 0) {
                        q = 0;
                        p = 0;
                        trk->f14c = calloc(1, trk->nframes * sizeof(int));
                        for (j = 0; j < trk->nframes; j++) {
                            if (q == 0) {
                                if (MP4GetCttsTableEntry(filter->priv->file, id, (int)p, (int *)&q, &trk->f14c[j]) != 0) {
                                    AoLog(6, "MP4Parser: Error reading ctts from mp4 file\n");
                                    MP4Close(filter->priv->file);
                                    filter->priv->file = 0;
                                    vstream_close(&vs);
                                    return 0x30;
                                }
                                p++;
                            } else
                                trk->f14c[j] = trk->f14c[j - 1];
                            q--;
                        }
                    }
                    filter->channels[nch].fmt.f0 = 0x80000002;
                    if ((filter->channels[nch].f4 = strdup("EncodedVideoOut")) == 0)
                        return 12;
                    filter->channels[nch].fmt.f14 = MP4GetTrackVideoFrameRate(filter->priv->file, id);
                    filter->channels[nch].fmt.f8 = MP4GetTrackVideoWidth(filter->priv->file, id);
                    filter->channels[nch].fmt.fc = MP4GetTrackVideoHeight(filter->priv->file, id);
                    AoLog(6, "MP4Parser: video track duration frame: %d track: %d\n",
                          (int)filter->priv->tracks[nch].dur, id);
                    filter->channels[nch].fmt.f408 = fmt->f408;
                    filter->channels[nch].fmt.f40c = fmt->f40c;
                    filter->channels[nch].fmt.f434 = 2;
                    filter->channels[nch].fmt.f410 = 2;
                    ((short *)filter->priv->f94)[nch] = nv - 1;
                    filter->channels[nch].link->track = &filter->priv->tracks[i];
                    nch++;
                } else
                    AoLog(6, "MP4Parser: Ignoring track type '%s' found on trackid %d\n", type, id);
            } else {
                type = MP4GetTrackType(filter->priv->file, id);
                if (strcmp(type, s_soun) == 0) {
                    trk->stts_count = MP4GetSttsNumEntries(filter->priv->file, id);
                    trk->timescale = MP4GetTrackTimeScale(filter->priv->file, id);
                    if (trk->stts_count > 0) {
                        trk->stts = calloc(1, trk->stts_count * sizeof(struct mp4_stts));
                        for (j = 0; j < trk->stts_count; j++) {
                            if (MP4GetSttsTableEntry(filter->priv->file, id, j, &trk->stts[j].count, &trk->stts[j].delta) != 0) {
                                AoLog(6, "MP4Parser: Error reading stts from mp4 file\n");
                                MP4Close(filter->priv->file);
                                filter->priv->file = 0;
                                vstream_close(&vs);
                                return 0x30;
                            }
                        }
                        trk->dur = ((int64_t)1000000 * trk->stts[0].delta + (trk->timescale >> 1)) / trk->timescale;
                    }
                    AoLog(6, "MP4Parser: audio track duration frame: %d track: %d\n",
                          (int)filter->priv->tracks[nch].dur, id);
                } else if (strcmp(type, s_vide) == 0) {
                    trk->f148 = MP4GetCttsNumEntries(filter->priv->file, id);
                    trk->stts_count = MP4GetSttsNumEntries(filter->priv->file, id);
                    trk->timescale = MP4GetTrackTimeScale(filter->priv->file, id);
                    if (trk->stts_count > 0) {
                        trk->stts = calloc(1, trk->stts_count * sizeof(struct mp4_stts));
                        for (j = 0; j < trk->stts_count; j++) {
                            if (MP4GetSttsTableEntry(filter->priv->file, id, j, &trk->stts[j].count, &trk->stts[j].delta) != 0) {
                                AoLog(6, "MP4Parser: Error reading stts from mp4 file\n");
                                MP4Close(filter->priv->file);
                                filter->priv->file = 0;
                                vstream_close(&vs);
                                return 0x30;
                            }
                        }
                        trk->dur = ((int64_t)1000000 * trk->stts[0].delta + (trk->timescale >> 1)) / trk->timescale;
                    }
                    if (trk->f148 > 0) {
                        q = 0;
                        p = 0;
                        trk->f14c = calloc(1, trk->nframes * sizeof(int));
                        for (j = 0; j < trk->nframes; j++) {
                            if (q == 0) {
                                if (MP4GetCttsTableEntry(filter->priv->file, id, (int)p, (int *)&q, &trk->f14c[j]) != 0) {
                                    AoLog(6, "MP4Parser: Error reading ctts from mp4 file\n");
                                    MP4Close(filter->priv->file);
                                    filter->priv->file = 0;
                                    vstream_close(&vs);
                                    return 0x30;
                                }
                                p++;
                            } else
                                trk->f14c[j] = trk->f14c[j - 1];
                            q--;
                        }
                    }
                    AoLog(6, "MP4Parser: video track duration frame: %d track: %d\n",
                          (int)filter->priv->tracks[nch].dur, id);
                }
            }
        } else {
            if (strcmp(type, s_soun) == 0)
                filter->priv->naudio--;
            else if (strcmp(type, s_vide) == 0)
                filter->priv->nvideo--;
        }
        if (strcmp(type, s_soun) == 0) {
        } else if (strcmp(type, s_vide) == 0) {
        }
    }
    for (i = 0; i < nch; i++) {
        AoLog(6, "MP4Parser: Output channel %d: ", i);
        if (filter->channels[i].fmt.f0 & 2)
            AoLog(6, "video, ");
        else if (filter->channels[i].fmt.f0 & 4) {
        }
        AoLog(6, "'");
        for (j = 3; j >= 0; j--) {
        }
        AoLog(6, "'\n");
    }
    if (filter->priv->naudio > 0 && filter->priv->nvideo > 0) {
        filter->priv->tracks[filter->priv->audio_tracks[0]].f158 = 1;
        filter->priv->tracks[filter->priv->video_tracks[0]].f158 = 1;
        if (filter->priv->tracks[filter->priv->video_tracks[0]].f18 < filter->priv->tracks[filter->priv->audio_tracks[0]].f18) {
            filter->priv->duration = filter->priv->tracks[filter->priv->audio_tracks[0]].f18;
            filter->priv->f100 = filter->priv->audio_tracks[0];
        } else {
            filter->priv->duration = filter->priv->tracks[filter->priv->video_tracks[0]].f18;
            filter->priv->f100 = filter->priv->video_tracks[0];
        }
    } else if (filter->priv->naudio > 0) {
        filter->priv->tracks[filter->priv->audio_tracks[0]].f158 = 1;
        filter->priv->duration = filter->priv->tracks[filter->priv->audio_tracks[0]].f18;
        filter->priv->f100 = filter->priv->audio_tracks[0];
    } else if (filter->priv->nvideo > 0) {
        filter->priv->tracks[filter->priv->video_tracks[0]].f158 = 1;
        filter->priv->duration = filter->priv->tracks[filter->priv->video_tracks[0]].f18;
        filter->priv->f100 = filter->priv->video_tracks[0];
    } else {
        MP4Close(filter->priv->file);
        vstream_close(&vs);
        filter->priv->file = 0;
        return 0x30;
    }
    if (filter->priv->duration == -1) {
        MP4Close(filter->priv->file);
        vstream_close(&vs);
        filter->priv->file = 0;
        return 0xfc3;
    }
    MP4Close(filter->priv->file);
    filter->priv->file = 0;
    vstream_close(&vs);
    if (flag) {
        p = 0;
        for (q = 0; (int)q < filter->priv->ntracks; q++)
            p += filter->priv->tracks[(int)q].maxsize;
        fmt->f408 = (int)p;
        fmt->f40c += 2;
    }
    filter->priv->f40 = fmt->f408;
    stream->vt->seek(stream->cookie, 0, 0);
    filter->priv->refs = calloc(1, filter->priv->nrefs * sizeof(struct mp4_chunkref));
    if (filter->priv->ntracks == 1) {
        for (i = 0; i < filter->priv->nrefs; i++) {
            filter->priv->refs[i].track = 0;
            filter->priv->refs[i].chunk = i;
        }
    } else {
        q = calloc(1, filter->priv->ntracks * sizeof(int));
        if (q == 0) {
            MP4Close(filter->priv->file);
            vstream_close(&vs);
            filter->priv->file = 0;
            return 0xfc3;
        }
        for (i = 0; i < filter->priv->nrefs; i++) {
            tmp = 0;
            minoff = 0x7fffffffffffffffLL;
            id = 0;
            for (p = 0; (int)p < filter->priv->ntracks; p++) {
                trk = (struct mp4_track *)((int *)q)[(int)p];
                if (filter->priv->tracks[(int)p].offs == 0) {
                } else {
                    if (filter->priv->tracks[(int)p].offs[(int)trk] < minoff) {
                        id = (int)p;
                        minoff = filter->priv->tracks[(int)p].offs[(int)trk];
                        tmp = (int)trk;
                    }
                }
            }
            filter->priv->refs[i].track = id;
            filter->priv->refs[i].chunk = tmp;
            ((int *)q)[id]++;
        }
        free(q);
        for (i = 0; i < filter->priv->nrefs - 1; i++) {
            if (filter->priv->tracks[filter->priv->refs[i].track].offs[filter->priv->refs[i].chunk]
                > filter->priv->tracks[filter->priv->refs[i + 1].track].offs[filter->priv->refs[i + 1].chunk]) {
            }
        }
    }
    return 0;
}
