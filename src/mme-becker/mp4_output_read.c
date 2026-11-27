#include <string.h>
#include <pthread.h>
#include "mp4_meta.h"
#include "mp4_parser.h"

struct mmf_buf {
    int f0;
    char *data;
};

struct mmf_stream_ops {
    void *pad[3];
    int (*alloc)(void *arg, struct mmf_buf **buf, int flags);
};

struct mp4_output_ops {
    void *pad[6];
    int (*next)(void *arg, struct mmf_mra **mra);
};

void AoLog(int level, const char *fmt, ...);
int MmfReleaseMra(struct mmf_mra *mra, void *iface);
int MmfAcquireMra(struct mmf_mra_pool *pool, struct mmf_mra **mra, int flags);
int MmfGetMraElementType(struct mmf_mra *mra, int idx, int *type);
int MmfGetMraPropertyElement(struct mmf_mra *mra, int idx, int *type, int *value, short *sub);
int MmfSetMraPropertyElement(struct mmf_mra *mra, int idx, int type, int value, short sub);
int MmfGetMraBufferElement(struct mmf_mra *mra, int idx, void **buf, int *offset, int *len);
int MmfSetMraBufferElement(struct mmf_mra *mra, int idx, void *iface, void *buf, void *data, int len);
int is_channel_playing(struct mp4_channel *ch);
int getOutputChannelsData(struct mp4_filter *f, int64_t pos, int len, struct mp4_trk *trk);
void mp4_post_event(struct mp4_filter *o, int ev, void *data, int len);

int mp4_output_read(struct mp4_channel *ch, struct mmf_mra **out)
{
    struct mp4_mmf *mmf;
    int type;
    int prop;
    struct mp4_filter *f;
    int state;
    int i;
    int err;
    int value;
    int idx = 0;
    int count;
    int reset = 0;
    int started = 0;
    int busy = -1;
    short sub;
    struct mp4_track *track;
    char *dst;

    f = ch->filter;
    ch->link->mra = 0;
    if (f->priv->tags && !f->priv->tags->posted) {
        f->priv->tags->posted = 1;
        mp4_post_event(f, 4, f->priv->tags->f13a8, 8);
    }
    mmf = f->mmf;
    for (i = 0; i < f->priv->nchannels; i++) {
        if (ch->link->track->id == f->channels[i].link->track->id) {
            idx = i;
            break;
        }
    }
    pthread_mutex_lock(&ch->filter->priv->mutex);
    pthread_mutex_lock(&ch->filter->priv->state_mutex);
    if (f->priv->state == 16) {
        if (ch->link->mra) {
            MmfReleaseMra(ch->link->mra, ch->link->mba);
            ch->link->mra = 0;
        }
        *out = ch->link->mra;
        pthread_mutex_unlock(&ch->filter->priv->state_mutex);
        pthread_mutex_unlock(&ch->filter->priv->mutex);
        return f->priv->state;
    }
    pthread_mutex_unlock(&ch->filter->priv->state_mutex);
    if (f->channels[idx].link->f14) {
        reset = 1;
        f->channels[idx].link->f14 = 0;
        f->priv->f7c = 0;
        f->channels[i].link->track->f268 = 0;
    }
    if (f->priv->f12c != 0x100) {
        f->priv->f12c = ((struct mp4_output_ops *)f->priv->output)->next(mmf->f47c, &f->priv->mra);
        if (f->priv->f12c != 0x100) {
            if (ch->link->mra) {
                MmfReleaseMra(ch->link->mra, ch->link->mba);
                ch->link->mra = 0;
            }
            *out = ch->link->mra;
            pthread_mutex_unlock(&ch->filter->priv->mutex);
            return f->priv->f12c;
        } else
            started = 1;
    }
    for (;;) {
        for (i = 0; i < f->priv->nchannels; i++) {
            if (f->priv->trk[i].f0 != -1)
                busy = 0;
        }
        if (busy == -1 && f->priv->f7c == 0 && f->priv->mra) {
            if (MmfGetMraElementType(f->priv->mra, f->priv->f78, &type) == 0) {
                do {
                    if (type != 1) {
                        if (MmfGetMraPropertyElement(f->priv->mra, f->priv->f78, &type, &value, &sub) == 0) {
                            if (type == 3)
                                memset(f->priv->fdc, 0, f->priv->nchannels * sizeof(int));
                            if (type == 9)
                                f->priv->pos = ((int64_t)sub << 32) | value;
                        }
                        for (i = 0; i < f->priv->nchannels; i++) {
                            if (!is_channel_playing(&f->channels[i]))
                                continue;
                            if (f->channels[i].link->mra == 0) {
                                MmfAcquireMra(f->channels[i].link->pool, &f->channels[i].link->mra, 0);
                                f->channels[i].link->nelem = 0;
                            }
                            err = MmfSetMraPropertyElement(f->channels[i].link->mra, f->channels[i].link->nelem++, type, value, sub);
                            if (err)
                                AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        }
                    } else {
                        MmfGetMraBufferElement(f->priv->mra, f->priv->f78, &f->priv->f5c, &f->priv->f84, &f->priv->f70);
                        f->priv->f7c = 0;
                        f->priv->f80 = 0;
                        f->priv->f74 = f->priv->f70;
                        f->priv->f7c = getOutputChannelsData(f, f->priv->pos, f->priv->f74, f->priv->trk);
                        f->priv->pos += f->priv->f7c;
                        f->priv->f74 -= f->priv->f7c;
                        for (i = 0; i < f->priv->nchannels; i++) {
                            if (f->priv->trk[i].f0 == -1) {
                                MmfReleaseMra(f->channels[i].link->mra, f->channels[i].link->mba);
                                f->channels[i].link->mra = 0;
                            } else
                                busy = 0;
                        }
                        f->priv->f78++;
                        break;
                    }
                    f->priv->f78++;
                } while (MmfGetMraElementType(f->priv->mra, f->priv->f78, &type) == 0);
            } else {
                MmfReleaseMra(f->priv->mra, f->priv->stream);
                f->priv->mra = 0;
            }
        }
        while (busy != -1) {
            if (f->priv->trk[idx].f0 != -1) {
                track = f->channels[idx].link->track;
                if (!is_channel_playing(&f->channels[idx]))
                    break;
                if (f->channels[idx].link->mra == 0) {
                    MmfAcquireMra(f->channels[idx].link->pool, &f->channels[idx].link->mra, 0);
                    f->channels[idx].link->nelem = 0;
                }
                if (f->priv->trk[idx].f1c != track->f268 && track->f160) {
                    if (f->priv->f60 == 0)
                        ((struct mmf_stream_ops *)f->priv->stream)->alloc(f->priv->stream_arg, &f->priv->f60, 0);
                    dst = f->priv->f60->data + track->f168;
                    memcpy(dst, track->f15c, track->f160);
                    err = MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, 0x1e, 0, 0);
                    if (err) {
                        AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        f->channels[idx].link->nelem--;
                    }
                    MmfSetMraBufferElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, f->priv->stream, f->priv->f60, dst, track->f160);
                    track->f268 = f->priv->trk[idx].f1c;
                    if (track->n270) {
                        dst = track->e274->off + f->priv->f60->data;
                        memcpy(dst, track->e274->p4, track->e274->len);
                        MmfSetMraBufferElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, f->priv->stream, f->priv->f60, dst, track->e274->len);
                    }
                    if (track->n271) {
                        dst = track->e278->off + f->priv->f60->data;
                        memcpy(dst, track->e278->p4, track->e278->len);
                        MmfSetMraBufferElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, f->priv->stream, f->priv->f60, dst, track->e278->len);
                    }
                }
                if (f->priv->trk[idx].kind == 0) {
                    f->priv->fdc[idx] = 0;
                    count = 0;
                    if (f->channels[idx].fmt.f0 & 2)
                        prop = 0xe;
                    else
                        prop = 0xf;
                    if (MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, prop, f->priv->trk[idx].time, f->priv->trk[idx].time >> 32)) {
                        AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        f->channels[idx].link->nelem--;
                    }
                } else if (f->priv->trk[idx].kind == 2) {
                    if (reset) {
                        f->priv->trk[idx].f0 = -1;
                        *out = ch->link->mra;
                        ch->link->mra = 0;
                        pthread_mutex_unlock(&ch->filter->priv->mutex);
                        return 0x100;
                    }
                    prop = 8;
                    count = (short)f->priv->fdc[idx];
                    f->priv->fdc[idx] = 0;
                    err = MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, prop, f->priv->trk[idx].fc, count);
                    if (err) {
                        AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        f->channels[idx].link->nelem--;
                    }
                } else {
                    prop = 7;
                    count = (short)f->priv->fdc[idx];
                    f->priv->fdc[idx] = f->priv->fdc[idx] + 1;
                    if (MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, prop, f->priv->trk[idx].fc, count)) {
                        AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        f->channels[idx].link->nelem--;
                    }
                    if (count == 0) {
                        if (f->channels[idx].fmt.f0 & 2)
                            prop = 0xe;
                        else
                            prop = 0xf;
                        if (MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, prop, f->priv->trk[idx].time, f->priv->trk[idx].time >> 32)) {
                            AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                            f->channels[idx].link->nelem--;
                        }
                    }
                }
                if (MmfSetMraBufferElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, f->priv->stream, f->priv->f5c, (void *)(f->priv->f84 + f->priv->f80 + f->priv->trk[idx].f0), f->priv->trk[idx].size)) {
                    AoLog(6, "MP4Parser MmfSetMraBufferElement() failed err = %d\n", err);
                    f->channels[idx].link->nelem--;
                }
                if (f->priv->trk[idx].f18) {
                    if (MmfSetMraPropertyElement(f->channels[idx].link->mra, f->channels[idx].link->nelem++, 2, 0, 0)) {
                        AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                        f->channels[idx].link->nelem--;
                    }
                }
                f->priv->trk[idx].f0 = -1;
                *out = ch->link->mra;
                ch->link->mra = 0;
                pthread_mutex_unlock(&ch->filter->priv->mutex);
                return 0x100;
            }
            busy = -1;
            for (i = 0; i < f->priv->nchannels; i++) {
                if (!is_channel_playing(&f->channels[i]))
                    continue;
                if (i != idx && f->priv->trk[i].f0 != -1) {
                    if (f->channels[i].link->waiting == 1)
                        sem_post(&f->channels[i].link->sem);
                    if (ch->link->waiting == 0) {
                        ch->link->waiting = 1;
                        pthread_mutex_unlock(&ch->filter->priv->mutex);
                        sem_wait(&ch->link->sem);
                        pthread_mutex_lock(&ch->filter->priv->mutex);
                        ch->link->waiting = 0;
                    }
                    pthread_mutex_lock(&ch->filter->priv->state_mutex);
                    if (f->priv->state == 16) {
                        if (ch->link->mra) {
                            MmfReleaseMra(ch->link->mra, ch->link->mba);
                            ch->link->mra = 0;
                        }
                        *out = ch->link->mra;
                        pthread_mutex_unlock(&ch->filter->priv->state_mutex);
                        pthread_mutex_unlock(&ch->filter->priv->mutex);
                        return f->priv->state;
                    }
                    pthread_mutex_unlock(&ch->filter->priv->state_mutex);
                    busy = 0;
                }
            }
        }
        if (f->priv->f7c > 0) {
            f->priv->f80 += f->priv->f7c;
            f->priv->f7c = getOutputChannelsData(f, f->priv->pos, f->priv->f74, f->priv->trk);
            f->priv->pos += f->priv->f7c;
            f->priv->f74 -= f->priv->f7c;
        } else {
            f->priv->f78 = 0;
            if (!started)
                f->priv->f12c = ((struct mp4_output_ops *)f->priv->output)->next(mmf->f47c, &f->priv->mra);
            if (f->priv->f12c != 0x100) {
                for (i = 0; i < f->priv->nchannels; i++) {
                    if (f->channels[i].link->waiting == 1)
                        sem_post(&f->channels[i].link->sem);
                }
                if (f->priv->f12c == 4) {
                    pthread_mutex_lock(&f->priv->state_mutex);
                    f->priv->state = f->priv->f12c;
                    pthread_mutex_unlock(&f->priv->state_mutex);
                }
                pthread_mutex_unlock(&ch->filter->priv->mutex);
                return f->priv->f12c;
            }
            while (MmfGetMraElementType(f->priv->mra, f->priv->f78, &type) == 0) {
                if (type != 1) {
                    if (MmfGetMraPropertyElement(f->priv->mra, f->priv->f78, &type, &value, &sub) == 0) {
                        if (type == 3)
                            memset(f->priv->fdc, 0, f->priv->nchannels * sizeof(int));
                        if (type == 9)
                            f->priv->pos = ((int64_t)sub << 32) | value;
                    }
                    for (i = 0; i < f->priv->nchannels; i++) {
                        if (!is_channel_playing(&f->channels[i]))
                            continue;
                        if (f->channels[i].link->mra == 0) {
                            MmfAcquireMra(f->channels[i].link->pool, &f->channels[i].link->mra, 0);
                            f->channels[i].link->nelem = 0;
                        }
                        err = MmfSetMraPropertyElement(f->channels[i].link->mra, f->channels[i].link->nelem++, type, value, sub);
                        if (err)
                            AoLog(6, "MP4Parser MmfSetMraPropertyElement() failed err = %d\n", err);
                    }
                } else {
                    MmfGetMraBufferElement(f->priv->mra, f->priv->f78, &f->priv->f5c, &f->priv->f84, &f->priv->f70);
                    f->priv->f7c = 0;
                    f->priv->f80 = 0;
                    f->priv->f74 = f->priv->f70;
                    f->priv->f7c = getOutputChannelsData(f, f->priv->pos, f->priv->f74, f->priv->trk);
                    f->priv->pos += f->priv->f7c;
                    f->priv->f74 -= f->priv->f7c;
                    for (i = 0; i < f->priv->nchannels; i++) {
                        if (f->priv->trk[i].f0 == -1) {
                            MmfReleaseMra(f->channels[i].link->mra, f->channels[i].link->mba);
                            f->channels[i].link->mra = 0;
                        }
                    }
                    f->priv->f78++;
                    break;
                }
                f->priv->f78++;
            }
        }
    }
    state = ch->filter->priv->state;
    pthread_mutex_unlock(&ch->filter->priv->mutex);
    return state;
}
