#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp4_meta.h"
#include "mp4_vstream.h"

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

extern char s_duration[] __asm__("s_081ea298");

typedef void *MP4FileHandle;
typedef unsigned int MP4TrackId;

struct avc_nal {
    unsigned char *data;
    unsigned char *buf;
    short len;
    short buflen;
    short offset;
    short pad;
};

struct avcc {
    char profile;
    char compat;
    char level;
    char nal_len;
    char nsps;
    char npps;
    char pad[2];
    struct avc_nal *sps;
    struct avc_nal *pps;
};

struct mp4_track_info {
    const char *type;
    int format;
    int rate;
    int channels;
    int bitrate;
};

struct mp4_sps {
    char pad[0x286];
    unsigned char aspect;
    char pad287;
};

int mp4_is_supported(struct vstream *vs);
int parse_avcc_box(unsigned char *p, struct avcc *a, short *offset);
int MP4ReadCb_vstream();
int MP4SeekCb_vstream();
int64_t MP4TellCb_vstream();
int64_t MP4LengthCb_vstream();
MP4FileHandle MP4ReadExternalIO(int (*read)(), int (*seek)(), int64_t (*tell)(), int64_t (*size)(), void *handle,
                                unsigned int verbosity);
int MP4Close(MP4FileHandle file);
int MP4GetMetadataByIndex(MP4FileHandle file, unsigned int index, char **name, unsigned char **value,
                          unsigned int *size);
int MP4GetMetadataTrack(MP4FileHandle file, unsigned short *track, unsigned short *total);
int MP4GetMetadataGenre(MP4FileHandle file, char **genre);
int MP4GetMetadataYear(MP4FileHandle file, char **year);
int MP4GetMetadataAlbum(MP4FileHandle file, char **album);
unsigned int MP4GetNumberOfTracks(MP4FileHandle file, const char *type, unsigned char subtype);
MP4TrackId MP4FindTrackId(MP4FileHandle file, unsigned short index, const char *type, unsigned char subtype);
unsigned int MP4GetTrackBitRate(MP4FileHandle file, MP4TrackId id);
uint64_t MP4GetTrackDuration(MP4FileHandle file, MP4TrackId id);
uint64_t MP4ConvertFromTrackDuration(MP4FileHandle file, MP4TrackId id, uint64_t duration, unsigned int scale);
const char *MP4GetTrackType(MP4FileHandle file, MP4TrackId id);
unsigned int MP4GetTrackTimeScale(MP4FileHandle file, MP4TrackId id);
int MP4GetTrackAudioChannels(MP4FileHandle file, MP4TrackId id);
double MP4GetTrackVideoFrameRate(MP4FileHandle file, MP4TrackId id);
const char *MP4GetTrackMediaDataName(MP4FileHandle file, MP4TrackId id);
unsigned short MP4GetTrackVideoWidth(MP4FileHandle file, MP4TrackId id);
unsigned short MP4GetTrackVideoHeight(MP4FileHandle file, MP4TrackId id);
int MP4GetTrackH264AVCC(MP4FileHandle file, MP4TrackId id, unsigned char **data, int *size);
int MP4ParseSPS(const unsigned char *data, unsigned int len, void *decode);
short MP4GetTrackLanguage(MP4FileHandle file, MP4TrackId id);
const char *iso639_code3_to_code2(const char *code3);

struct meta_symbol {
    char *key;
    char *name;
};

struct meta_symbol meta_pairs[] = {
    { "\251nam", "Name" },
    { "\251art", "Artist" },
    { "\251wrt", "Writer" },
    { "\251alb", "Album" },
    { "gnre", "Genre" },
    { "\251gen", "Genre" },
    { "trkn", "Track" },
    { "disk", "Disc" },
    { "\251day", "Year" },
    { "cpil", "Compilation" },
    { "tmpo", "Tempo" },
    { "\251too", "Tool" },
    { "\251cmt", "Comment" },
    { "END", "END" },
};

char *meta_trans_sybmol(char *key)
{
    int i;

    i = 0;
    while (strcmp(meta_pairs[i].key, "END") != 0) {
        if (stricmp(meta_pairs[i].key, key) == 0)
            return meta_pairs[i].name;
        i++;
    }
    return 0;
}

void *meta_strndup(void *src, int n)
{
    void *p;

    p = malloc(n + 1);
    if (!p)
        return 0;
    memcpy(p, src, n);
    return p;
}

void meta_tags_free(struct meta_tags *t)
{
    int i;

    if (!t)
        return;
    i = 0;
    while (i < t->count) {
        if (t->name[i])
            free(t->name[i]);
        if (t->value[i] && !t->owned[i])
            free(t->value[i]);
        i++;
    }
    free(t);
}

void meta_lang_unpack(short code, char *lang)
{
    lang[0] = ((code & 0x7c00) >> 10) + 0x60;
    lang[1] = ((code & 0x3e0) >> 5) + 0x60;
    lang[2] = (code & 0x1f) + 0x60;
    lang[3] = 0;
}

struct meta_tags *mp4_read_metadata(struct mp4_src *src)
{
    MP4FileHandle file;
    struct meta_tags *t;
    unsigned int len;
    int i;
    int ntracks;
    int n;
    int unused;
    char *key;
    char *sym;
    char *genre;
    unsigned char *value;
    unsigned short track;
    unsigned short total;
    char buf[8];
    struct vstream vs;
    unsigned long long dur;
    MP4TrackId id;
    unsigned long long ms;
    int tmp;
    unsigned char *avcc_data;
    struct avcc avcc;
    int avcc_size;
    int have_year = 0;
    int have_album = 0;

    if (vstream_open(&vs, src, 500, 1, 2))
        return 0;
    if (!mp4_is_supported(&vs)) {
        vstream_close(&vs);
        return 0;
    }
    vstream_close(&vs);
    if ((t = (struct meta_tags *)calloc(1, sizeof(*t))) == 0)
        return 0;
    if (src->vt->seek(src->cookie, 0, 0) == -1)
        return t;
    if (vstream_open(&vs, src, 20000, 1, 1))
        return 0;
    file = MP4ReadExternalIO(MP4ReadCb_vstream, MP4SeekCb_vstream, MP4TellCb_vstream, MP4LengthCb_vstream, &vs, 0);
    if (file == 0) {
        src->vt->seek(src->cookie, 0, 0);
        vstream_close(&vs);
        return t;
    }
    t->count = 0;
    t->src = src;
    while (1) {
        if (MP4GetMetadataByIndex(file, t->count, &key, &value, &len)) {
            if (value == 0) {
                if ((value = strdup("")) == 0)
                    goto out;
                len = 1;
            }
            t->a1[t->count] = FCC("UTF8");
            sym = meta_trans_sybmol(key);
            if (sym) {
                n = strlen(sym);
                if ((t->name[t->count] = meta_strndup(sym, n)) == 0) {
                    free(value);
                    goto out;
                }
                t->name[t->count][n] = 0;
            } else {
                n = strlen(key);
                if ((t->name[t->count] = meta_strndup(key, n)) == 0) {
                    free(value);
                    goto out;
                }
                t->name[t->count][n] = 0;
            }
            strlwr(t->name[t->count]);
            if (strcmp(t->name[t->count], "track") == 0) {
                MP4GetMetadataTrack(file, &track, &total);
                sprintf(buf, "%d", track);
                if ((t->value[t->count] = strdup(buf)) == 0) {
                    free(value);
                    goto out;
                }
                len = strlen(buf);
            } else if (strcmp(t->name[t->count], "genre") == 0) {
                if (MP4GetMetadataGenre(file, &genre)) {
                    if ((t->value[t->count] = strdup(genre)) == 0) {
                        free(value);
                        goto out;
                    }
                    len = strlen(genre);
                    free(genre);
                } else {
                    if ((t->value[t->count] = strdup("")) == 0) {
                        free(value);
                        goto out;
                    }
                    len = strlen("");
                }
            } else {
                if (strcmp(t->name[t->count], "year") == 0)
                    have_year = 1;
                if (strcmp(t->name[t->count], "album") == 0)
                    have_album = 1;
                if ((t->value[t->count] = meta_strndup(value, len)) == 0) {
                    free(value);
                    goto out;
                }
                t->value[t->count][len] = 0;
            }
            t->a0[t->count] = len;
            t->count++;
            free(value);
            if (t->count > 0xf9)
                break;
        } else
            break;
    }
    {
        char *year;

        if (!have_year && MP4GetMetadataYear(file, &year)) {
            t->a1[t->count] = FCC("UTF8");
            if ((t->name[t->count] = strdup("Year")) == 0)
                goto out;
            t->a0[t->count] = strlen(year);
            if ((t->value[t->count] = strdup(year)) == 0)
                goto out;
            t->count++;
            free(year);
        }
    }
    {
        char *album;

        if (!have_album && MP4GetMetadataAlbum(file, &album)) {
            t->a1[t->count] = FCC("UTF8");
            if ((t->name[t->count] = strdup("Album")) == 0)
                goto out;
            t->a0[t->count] = strlen(album);
            if ((t->value[t->count] = strdup(album)) == 0)
                goto out;
            t->count++;
            free(album);
        }
    }
    ntracks = MP4GetNumberOfTracks(file, 0, 0);
    t->a1[t->count] = FCC("NUM4");
    if ((t->name[t->count] = strdup("TrackCount")) == 0)
        goto out;
    t->a0[t->count] = 4;
    if ((t->value[t->count] = calloc(1, 4)) == 0)
        goto out;
    *(int *)t->value[t->count] = ntracks;
    t->count++;
    unused = 0;
    for (i = 0; i < ntracks; i++) {
        const char *type;
        int format;
        int rate;
        int channels;
        int bitrate;

        format = 0;
        if (t->count > 0xef)
            goto out;
        id = MP4FindTrackId(file, i, 0, 0);
        bitrate = MP4GetTrackBitRate(file, id);
        dur = MP4GetTrackDuration(file, id);
        ms = MP4ConvertFromTrackDuration(file, id, dur, 1000) * 1000;
        type = MP4GetTrackType(file, id);
        if (strcmp(type, "soun") == 0) {
            format = 0x80000004;
            rate = MP4GetTrackTimeScale(file, id);
            channels = MP4GetTrackAudioChannels(file, id);
        } else if (strcmp(type, "vide") == 0) {
            format = 0x80000002;
            rate = MP4GetTrackVideoFrameRate(file, id);
            channels = 1;
        } else {
            format = 0;
            rate = 0;
            channels = 0;
        }
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("MediaType")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        *(int *)t->value[t->count] = format;
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("Bitrate")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        *(int *)t->value[t->count] = bitrate;
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("SampleRate")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        *(int *)t->value[t->count] = rate;
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("Channels")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        *(int *)t->value[t->count] = channels;
        t->count++;
        t->a1[t->count] = FCC("NUM8");
        if ((t->name[t->count] = strdup(s_duration)) == 0)
            goto out;
        t->a0[t->count] = 8;
        if ((t->value[t->count] = calloc(1, 8)) == 0)
            goto out;
        *(uint64_t *)t->value[t->count] = ms;
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("Fourcc")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        type = MP4GetTrackMediaDataName(file, id);
        *(int *)t->value[t->count] = FCC(type);
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("Width")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        tmp = 0;
        if (format & 2) {
            if ((tmp = MP4GetTrackVideoWidth(file, id)) != 0)
                *(int *)t->value[t->count] = tmp;
        } else
            *(int *)t->value[t->count] = 0;
        t->count++;
        t->a1[t->count] = FCC("NUM4");
        if ((t->name[t->count] = strdup("Height")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        tmp = 0;
        if (format & 2) {
            if ((tmp = MP4GetTrackVideoHeight(file, id)) != 0)
                *(int *)t->value[t->count] = tmp;
        } else
            *(int *)t->value[t->count] = 0;
        t->count++;
        if (MP4GetTrackH264AVCC(file, id, &avcc_data, &avcc_size) && parse_avcc_box(avcc_data, &avcc, 0) == 0) {
            t->a1[t->count] = FCC("NUM4");
            if ((t->name[t->count] = strdup("PixelAspectRatio")) == 0)
                goto out;
            {
                struct mp4_sps sps;

                if (MP4ParseSPS(avcc.sps->data, avcc.sps->len, &sps)) {
                    free(t->value[t->count]);
                    if ((t->value[t->count] = calloc(1, 4)) == 0)
                        goto out;
                    *t->value[t->count] = sps.aspect;
                } else {
                    if ((t->value[t->count] = calloc(1, 4)) == 0)
                        goto out;
                    else
                        *t->value[t->count] = 1;
                }
            }
            t->a0[t->count] = 4;
            t->count++;
        }
        t->a1[t->count] = FCC("UTF8");
        if ((t->name[t->count] = strdup("LanguageCode")) == 0)
            goto out;
        t->a0[t->count] = 4;
        if ((t->value[t->count] = calloc(1, 4)) == 0)
            goto out;
        tmp = 0;
        if ((tmp = MP4GetTrackLanguage(file, id)) != 0) {
            char lang[4];
            const char *iso;

            meta_lang_unpack(tmp, lang);
            iso = iso639_code3_to_code2(lang);
            if (iso)
                strcpy(t->value[t->count], iso);
            else
                strcpy(t->value[t->count], "--");
        } else {
            strcpy(t->value[t->count], "--");
        }
        t->count++;
    }
out:
    MP4Close(file);
    vstream_close(&vs);
    return t;
}

__asm__(".global s_081ea4b4\n\t.set s_081ea4b4, .LC1");
__asm__(".global s_081ea508\n\t.set s_081ea508, .LC35");
__asm__(".global s_081ea4f8\n\t.set s_081ea4f8, .LC33");
__asm__(".global s_081ea500\n\t.set s_081ea500, .LC34");
__asm__(".global s_081ea570\n\t.set s_081ea570, .LC44");
