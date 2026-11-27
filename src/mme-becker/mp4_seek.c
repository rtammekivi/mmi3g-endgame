#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "mp4_parser.h"

void AoLog(int level, const char *fmt, ...);
int MmfAllocateMraPool(struct mmf_mra_pool **out, int count, int nelems);
int MmfAcquireReadList(struct mmf_readlist *rl, struct mp4_list **list);
int MmfStreamerSetListMode(struct mmf_readlist *rl, unsigned mode);
int MmfGetGraphClock(struct mmf_graph *graph, void **clock, void **timebase);

extern char s_current_audio_track[] __asm__("s_081ea284");
extern char s_current_video_track[] __asm__("s_081ea250");
extern char s_trick_play_time[] __asm__("s_081ea2d8");

int mp4_output_set_allocator(struct mp4_channel *ch, struct mp4_mba *mba, void *mbac)
{
    int count;
    int size;
    int bytes;
    int rc;

    if (ch == 0 || ch->filter == 0 || mba == 0 || mbac == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfae;
    if (!(ch->flags & 8))
        return 0xfb1;
    ch->link->mba = mba;
    ch->link->mbac = mbac;
    size = ch->link->track->f140;
    rc = mba->get(mbac, &count, &bytes);
    if (rc == 0)
        rc = MmfAllocateMraPool(&ch->link->pool, count + 1, bytes / size + 50);
    return rc;
}

int frame_from_time(struct mp4_filter *f, uint64_t t)
{
    int frame;

    frame = t / f->priv->timescale;
    return frame;
}

int mp4_time_to_offset(struct mp4_filter *f, int64_t time, int64_t *out, int track)
{
    int i;
    int j;
    int idx = 1;
    int64_t acc = 0;
    int64_t dur = f->priv->tracks[track].dur;

    for (i = 0; i < f->priv->tracks[track].nframes; i++) {
        acc += dur;
        if (acc > time) {
            if (i == 0) {
                idx = 0;
                break;
            } else {
                idx = i - 1;
                break;
            }
        }
    }
    if (i >= f->priv->tracks[track].nframes - 1) {
        *out = f->priv->f30;
        return 0;
    }
    acc = 0;
    for (i = 0; i < f->priv->tracks[track].nchunks; i++) {
        if (idx < f->priv->tracks[track].first[i]) {
            *out = f->priv->tracks[track].offs[i - 1];
            for (j = 0; j < f->priv->tracks[track].num[i - 1]; j++) {
                if (idx > f->priv->tracks[track].first[i - 1] + j)
                    *out += f->priv->tracks[track].sizes[f->priv->tracks[track].first[i - 1] + j];
            }
            return 0;
        }
    }
    *out = f->priv->tracks[track].offs[i - 1];
    for (j = 0; j < f->priv->tracks[track].num[i - 1]; j++) {
        if (idx > f->priv->tracks[track].first[i - 1] + j)
            *out += f->priv->tracks[track].sizes[f->priv->tracks[track].first[i - 1] + j];
    }
    return 0;
}

int mp4_time_to_position(struct mp4_filter *f, int64_t time, int64_t *out)
{
    if (f == 0 || out == 0)
        return 22;
    return mp4_time_to_offset(f, time, out, f->priv->f100);
}

int mp4_offset_to_time(struct mp4_filter *f, int64_t pos, int track, int64_t *out)
{
    int i;
    int j;
    int k;
    int m;
    int n;
    int cnt;
    int sum;
    int64_t a = 0;
    int64_t b = 0;
    int64_t dur;

    i = 0;
    k = 0;
    a = f->priv->tracks[f->priv->refs[i].track].offs[f->priv->refs[i].chunk];
    b = f->priv->tracks[f->priv->refs[i + 1].track].offs[f->priv->refs[i + 1].chunk];
    dur = f->priv->tracks[track].dur;
    if (pos < a) {
        *out = 0;
        return 0;
    }
    if (pos >= f->priv->f30) {
        *out = f->priv->duration;
        return 0;
    }
    while (i < f->priv->nrefs - 2) {
        if (b > pos && a <= pos) {
            k = i;
            break;
        }
        i++;
        a = f->priv->tracks[f->priv->refs[i].track].offs[f->priv->refs[i].chunk];
        b = f->priv->tracks[f->priv->refs[i + 1].track].offs[f->priv->refs[i + 1].chunk];
    }
    if (f->priv->refs[k].track == track) {
        a = f->priv->tracks[f->priv->refs[k].track].offs[f->priv->refs[k].chunk];
        n = f->priv->tracks[f->priv->refs[k].track].first[f->priv->refs[k].chunk];
        cnt = f->priv->tracks[f->priv->refs[k].track].num[f->priv->refs[k].chunk];
        sum = 0;
        for (j = 0; j < cnt; j++) {
            sum += f->priv->tracks[f->priv->refs[k].track].sizes[n + j];
            if (sum + a > pos)
                break;
            n++;
        }
        *out = n * dur;
    } else {
        for (i = 0; i < f->priv->tracks[track].nchunks - 1; i++) {
            a = f->priv->tracks[track].offs[i];
            b = f->priv->tracks[track].offs[i + 1];
            if (b > pos && a <= pos) {
                m = i;
                break;
            }
        }
        *out = (f->priv->tracks[track].first[m] + f->priv->tracks[track].num[m]) * dur;
    }
    return 0;
}

int mp4_position_to_time(struct mp4_filter *f, int64_t pos, int64_t *out)
{
    if (f == 0 || out == 0)
        return 22;
    return mp4_offset_to_time(f, pos, f->priv->f100, out);
}

int mp4_set_track(struct mp4_filter *f, int64_t unused)
{
    int track;

    if (track == -1) {
        f->priv->track = -1;
        return 22;
    }
    pthread_mutex_lock(&f->priv->lock);
    f->priv->track = track;
    pthread_mutex_unlock(&f->priv->lock);
    return 0;
}

int mp4_seek_capabilities(struct mp4_filter *f)
{
    return 2;
}

int mp4_set_input_position(struct mp4_filter *f, int64_t time, int flags)
{
    int rc;
    int64_t pos;

    AoLog(6, "MP4Parser->SetInputPosition()");
    if (f == 0 || time < 0 || flags != 0)
        return 22;
    rc = mp4_position_to_time(f, time, &pos);
    if (rc)
        return rc;
    rc = mp4_time_to_position(f, pos, &time);
    if (rc)
        return rc;
    pthread_mutex_lock(&f->priv->lock);
    if (f->priv->f2c) {
        f->priv->pending = 1;
        f->priv->pending_pos = pos;
        pthread_mutex_unlock(&f->priv->lock);
        return 0;
    }
    rc = MmfAcquireReadList(f->priv->readlist, &f->priv->list);
    if (rc) {
        pthread_mutex_unlock(&f->priv->lock);
        return rc;
    }
    f->priv->list->entries->type = 0;
    f->priv->list->entries->offset = time;
    f->priv->list->entries->size = f->mmf->f418;
    f->priv->list->entries->time = pos;
    f->priv->list->count = 1;
    pthread_mutex_unlock(&f->priv->lock);
    rc = MmfStreamerSetListMode(f->priv->readlist, 0);
    if (rc)
        return rc;
    return 0;
}

int mp4_trick_capabilities(struct mp4_filter *f)
{
    return 8;
}

int mp4_current_position(struct mp4_filter *f, int64_t *pos, int64_t *time)
{
    void *clock;
    struct mp4_timebase *tb;
    int rc;

    rc = MmfGetGraphClock(f->graph, &clock, (void **)&tb);
    if (rc)
        return rc;
    *time = tb->now(clock, 0);
    rc = mp4_time_to_position(f, *time, pos);
    if (rc == 0)
        return mp4_position_to_time(f, *pos, time);
    return rc;
}

int mp4_trick_forward(struct mp4_filter *f, int speed, int unused)
{
    int rc;
    int len;
    int64_t now;
    int64_t start;
    int64_t end;
    int64_t a0;
    int64_t v0;
    int64_t a1;
    int64_t v1;
    int64_t s;
    int64_t e;
    int64_t pos;

    if (f == 0)
        return 22;
    f->priv->speed = speed;
    rc = mp4_current_position(f, &pos, &now);
    if (rc)
        return rc;
    start = now;
    end = start + (int64_t)f->priv->trick_time * 1000;
    if (end > f->priv->duration)
        end = f->priv->duration;
    if (f->priv->naudio > 0 && f->priv->nvideo > 0) {
        mp4_time_to_offset(f, start, &a0, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, end, &a1, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, start, &v0, f->priv->video_tracks[f->priv->cur_video]);
        mp4_time_to_offset(f, end, &v1, f->priv->video_tracks[f->priv->cur_video]);
        s = min(a0, v0);
        e = max(a1, v1);
        len = e - s;
    } else if (f->priv->naudio > 0) {
        mp4_time_to_offset(f, start, &s, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, end, &e, f->priv->audio_tracks[f->priv->cur_audio]);
        len = e - s;
    } else {
        mp4_time_to_offset(f, start, &s, f->priv->video_tracks[f->priv->cur_video]);
        mp4_time_to_offset(f, end, &e, f->priv->video_tracks[f->priv->cur_video]);
        len = e - s;
    }
    pthread_mutex_lock(&f->priv->lock);
    rc = MmfAcquireReadList(f->priv->readlist, &f->priv->list);
    if (rc) {
        pthread_mutex_unlock(&f->priv->lock);
        return rc;
    }
    f->priv->list->entries->type = 0;
    f->priv->list->entries->offset = s;
    f->priv->list->entries->size = len;
    f->priv->list->entries->time = start;
    f->priv->list->count = 1;
    pthread_mutex_unlock(&f->priv->lock);
    rc = MmfStreamerSetListMode(f->priv->readlist, 1);
    if (rc)
        return rc;
    f->priv->f2c = 0x200;
    return 0;
}

int mp4_trick_rewind(struct mp4_filter *f, int speed, int unused)
{
    int rc;
    int len;
    int64_t now;
    int64_t start;
    int64_t end;
    int64_t a0;
    int64_t v0;
    int64_t a1;
    int64_t v1;
    int64_t s;
    int64_t e;
    int64_t pos;

    if (f == 0)
        return 22;
    f->priv->speed = speed;
    rc = mp4_current_position(f, &pos, &now);
    if (rc)
        return rc;
    start = now - (int64_t)f->priv->trick_time * 1000;
    end = now;
    if (start < 0)
        start = 0;
    if (f->priv->naudio > 0 && f->priv->nvideo > 0) {
        mp4_time_to_offset(f, start, &a0, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, end, &a1, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, start, &v0, f->priv->video_tracks[f->priv->cur_video]);
        mp4_time_to_offset(f, end, &v1, f->priv->video_tracks[f->priv->cur_video]);
        s = min(a0, v0);
        e = max(a1, v1);
        len = e - s;
    } else if (f->priv->naudio > 0) {
        mp4_time_to_offset(f, start, &s, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, end, &e, f->priv->audio_tracks[f->priv->cur_audio]);
        len = e - s;
    } else {
        mp4_time_to_offset(f, start, &s, f->priv->video_tracks[f->priv->cur_video]);
        mp4_time_to_offset(f, end, &e, f->priv->video_tracks[f->priv->cur_video]);
        len = e - s;
    }
    pthread_mutex_lock(&f->priv->lock);
    rc = MmfAcquireReadList(f->priv->readlist, &f->priv->list);
    if (rc) {
        pthread_mutex_unlock(&f->priv->lock);
        return rc;
    }
    f->priv->list->entries->type = 0;
    f->priv->list->entries->offset = s;
    f->priv->list->entries->size = len;
    f->priv->list->entries->time = start;
    f->priv->list->count = 1;
    pthread_mutex_unlock(&f->priv->lock);
    rc = MmfStreamerSetListMode(f->priv->readlist, 1);
    if (rc)
        return rc;
    f->priv->f2c = 0x400;
    return 0;
}

int mp4_trick_stop(struct mp4_filter *f)
{
    int64_t now;
    uint64_t off;
    uint64_t a;
    uint64_t v;
    int64_t pos;
    int rc;

    if (f == 0)
        return 22;
    rc = mp4_current_position(f, &pos, &now);
    if (rc)
        return rc;
    if (f->priv->naudio > 0 && f->priv->nvideo > 0) {
        mp4_time_to_offset(f, now, (int64_t *)&a, f->priv->audio_tracks[f->priv->cur_audio]);
        mp4_time_to_offset(f, now, (int64_t *)&v, f->priv->video_tracks[f->priv->cur_video]);
        off = min(a, v);
    } else if (f->priv->naudio > 0) {
        mp4_time_to_offset(f, now, (int64_t *)&off, f->priv->audio_tracks[f->priv->cur_audio]);
    } else {
        mp4_time_to_offset(f, now, (int64_t *)&off, f->priv->video_tracks[f->priv->cur_video]);
    }
    pthread_mutex_lock(&f->priv->lock);
    rc = MmfAcquireReadList(f->priv->readlist, &f->priv->list);
    if (rc) {
        pthread_mutex_unlock(&f->priv->lock);
        return rc;
    }
    f->priv->list->entries->type = 0;
    f->priv->list->entries->offset = off;
    f->priv->list->entries->size = f->mmf->f418;
    f->priv->list->entries->time = now;
    f->priv->list->count = 1;
    f->priv->pending = 0;
    pthread_mutex_unlock(&f->priv->lock);
    MmfStreamerSetListMode(f->priv->readlist, 0);
    f->priv->f2c = 0;
    return 0;
}

int mp4_get_next_read_list(struct mp4_channel *ch, struct mp4_list **out, struct mp4_list *list)
{
    struct mp4_filter *f;
    int rc;
    int len = 0;
    int64_t now = 0;
    int64_t start = 0;
    int64_t end;
    int64_t a0;
    int64_t v0;
    int64_t a1;
    int64_t v1;
    int64_t s = 0;
    int64_t e = 0;

    if (ch == 0 || out == 0)
        return 22;
    AoLog(6, "MP4Parser->GetNextReadList(), old list=0x%X\n", list);
    f = ch->filter;
    pthread_mutex_lock(&f->priv->lock);
    if (list) {
        if (list != f->priv->list) {
            pthread_mutex_unlock(&f->priv->lock);
            AoLog(6, "MP4Parser->GetNextReadList() returning on spurious reader call\n");
            return 0xfc4;
        }
        rc = MmfAcquireReadList(f->priv->readlist, &f->priv->list);
        if (rc) {
            pthread_mutex_unlock(&f->priv->lock);
            return rc;
        }
        if (f->priv->f2c == 0x400) {
            if (f->priv->pending) {
                start = f->priv->pending_pos;
                end = start + (int64_t)f->priv->trick_time * 1000;
                f->priv->pending = 0;
            } else {
                now = list->entries->time;
                start = now - (int64_t)f->priv->speed * 10 * f->priv->trick_time;
                end = start + (int64_t)f->priv->trick_time * 1000;
            }
            if (start < 0)
                start = 0;
            AoLog(6, "MP4Parser->GetNextReadList() oldstart=%lldms, newstart=%lldms, newend=%lldms\n",
                  list->entries->time / 1000, start / 1000, end / 1000);
            if (f->priv->naudio > 0 && f->priv->nvideo > 0) {
                mp4_time_to_offset(f, start, &a0, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, end, &a1, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, start, &v0, f->priv->video_tracks[f->priv->cur_video]);
                mp4_time_to_offset(f, end, &v1, f->priv->video_tracks[f->priv->cur_video]);
                s = min(a0, v0);
                e = max(a1, v1);
                len = e - s;
            } else if (f->priv->naudio > 0) {
                mp4_time_to_offset(f, start, &s, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, end, &e, f->priv->audio_tracks[f->priv->cur_audio]);
                len = e - s;
            } else {
                mp4_time_to_offset(f, start, &s, f->priv->video_tracks[f->priv->cur_video]);
                mp4_time_to_offset(f, end, &e, f->priv->video_tracks[f->priv->cur_video]);
                len = e - s;
            }
            len = e - s;
            f->priv->list->entries->type = 0;
            f->priv->list->entries->offset = s;
            f->priv->list->entries->time = start;
            f->priv->list->entries->size = len;
            f->priv->list->count = 1;
            if (start <= 0) {
                f->priv->list->entries->time = 0;
                f->priv->list->entries->size = -1;
            }
        } else if (f->priv->f2c == 0x200) {
            if (f->priv->pending) {
                start = f->priv->pending_pos;
                end = start + (int64_t)f->priv->trick_time * 1000;
                f->priv->pending = 0;
            } else {
                now = list->entries->time;
                start = now - (int64_t)f->priv->speed * 10 * f->priv->trick_time;
                end = start + (int64_t)f->priv->trick_time * 1000;
            }
            now = list->entries->time;
            start = now + (int64_t)f->priv->speed * 10 * f->priv->trick_time;
            end = start + (int64_t)f->priv->trick_time * 1000;
            AoLog(6, "MP4Parser->GetNextReadList() oldstart=%lldms, newstart=%lldms, newend=%lldms\n",
                  list->entries->time / 1000, start / 1000, end / 1000);
            if (f->priv->naudio > 0 && f->priv->nvideo > 0) {
                mp4_time_to_offset(f, start, &a0, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, end, &a1, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, start, &v0, f->priv->video_tracks[f->priv->cur_video]);
                mp4_time_to_offset(f, end, &v1, f->priv->video_tracks[f->priv->cur_video]);
                s = min(a0, v0);
                e = max(a1, v1);
            } else if (f->priv->naudio > 0) {
                mp4_time_to_offset(f, start, &s, f->priv->audio_tracks[f->priv->cur_audio]);
                mp4_time_to_offset(f, end, &e, f->priv->audio_tracks[f->priv->cur_audio]);
            } else {
                mp4_time_to_offset(f, start, &s, f->priv->video_tracks[f->priv->cur_video]);
                mp4_time_to_offset(f, end, &e, f->priv->video_tracks[f->priv->cur_video]);
            }
            len = e - s;
            f->priv->list->entries->type = 0;
            f->priv->list->entries->offset = s;
            f->priv->list->entries->size = len;
            f->priv->list->entries->time = start;
            f->priv->list->count = 1;
        } else {
            pthread_mutex_unlock(&f->priv->lock);
            return 0xfb9;
        }
    }
    *out = f->priv->list;
    pthread_mutex_unlock(&f->priv->lock);
    return 0;
}

void *mp4_get_resources(void *h)
{
    struct mp4_filter *a = h;
    struct mp4_filter *f;

    if (a && a->type == 2) {
        f = h;
        return f->priv->resources;
    }
    return 0;
}

int mp4_set_resource(void *h, const char *name, void *value)
{
    int old;
    int i;
    struct mp4_filter *a = h;
    int *v = value;
    struct mp4_filter *f;

    if (a && a->type == 2) {
        f = h;
        if (f->priv->f2c == 0) {
            if (strcmp(s_current_audio_track, name) == 0) {
                if (*v >= f->priv->naudio)
                    return 0xfc1;
                pthread_mutex_lock(&f->priv->mutex);
                old = f->priv->cur_audio;
                f->priv->cur_audio = *v;
                for (i = 0; i < f->priv->nchannels; i++) {
                    if (f->channels[i].link->track->id == f->priv->audio_tracks[old]) {
                        f->channels[i].link->f14 = 1;
                        f->channels[i].link->track->f158 = 0;
                        f->channels[i].link->track = &f->priv->tracks[f->priv->audio_tracks[f->priv->cur_audio]];
                        f->channels[i].link->track->f158 = 1;
                        AoLog(6, "MP4Parser: SetResource: Audio track switch to track %d",
                              f->channels[i].link->track->id);
                    }
                }
            } else if (strcmp(s_current_video_track, name) == 0) {
                if (*v >= f->priv->nvideo)
                    return 0xfc1;
                pthread_mutex_lock(&f->priv->mutex);
                old = f->priv->cur_video;
                f->priv->cur_video = *v;
                for (i = 0; i < f->priv->nchannels; i++) {
                    if (f->channels[i].link->track->id == f->priv->audio_tracks[old]) {
                        f->channels[i].link->f14 = 1;
                        f->channels[i].link->track->f268 = 0;
                        f->channels[i].link->track = &f->priv->tracks[f->priv->video_tracks[f->priv->cur_video]];
                        f->priv->f7c = 0;
                        f->priv->trk[i].f0 = -1;
                    }
                }
            } else if (strcmp(s_trick_play_time, name) == 0) {
                if (*v >= 0 && *v <= 1000)
                    f->priv->trick_time = *v;
                else
                    return 0xfc1;
            }
            if (f->priv->nvideo > 0 && f->priv->naudio > 0) {
                if (f->priv->tracks[f->priv->video_tracks[f->priv->cur_video]].f18
                    < f->priv->tracks[f->priv->audio_tracks[f->priv->cur_audio]].f18) {
                    f->priv->duration = f->priv->tracks[f->priv->audio_tracks[f->priv->cur_audio]].f18;
                    f->priv->f100 = f->priv->audio_tracks[f->priv->cur_audio];
                } else {
                    f->priv->duration = f->priv->tracks[f->priv->video_tracks[f->priv->cur_video]].f18;
                    f->priv->f100 = f->priv->video_tracks[f->priv->cur_video];
                }
                pthread_mutex_unlock(&f->priv->mutex);
                return 0;
            } else if (f->priv->naudio > 0) {
                f->priv->duration = f->priv->tracks[f->priv->audio_tracks[f->priv->cur_audio]].f18;
                f->priv->f100 = f->priv->audio_tracks[f->priv->cur_audio];
            } else if (f->priv->nvideo > 0) {
                f->priv->duration = f->priv->tracks[f->priv->video_tracks[f->priv->cur_video]].f18;
                f->priv->f100 = f->priv->video_tracks[f->priv->cur_video];
            } else {
                pthread_mutex_unlock(&f->priv->mutex);
                return 0xfc1;
            }
            pthread_mutex_unlock(&f->priv->mutex);
            return 0;
        }
    }
    return 0xfc0;
}
