#include <string.h>
#include <pthread.h>
#include "mp4_parser.h"

int MmfAllocateReadlist(struct mmf_readlist **out, struct mp4_mmf *filter, int nlists, int nentries);
int MmfFreeReadlist(struct mmf_readlist *rl);
int MmfAcquireReadList(struct mmf_readlist *rl, struct mp4_list **list);
int MmfFreeMraPool(struct mmf_mra_pool *pool);
int mp4_rate_input(struct mp4_channel *ch, struct mp4_format *fmt, int arg) __asm__("FUN_080ace80");

int mp4_input_rate_format(struct mp4_channel *ch, struct mp4_format *fmt, int arg, int *cookie)
{
    if (arg) {
        if (*cookie)
            return 0;
        (*cookie)++;
    }
    if (mp4_rate_input(ch, fmt, arg) == 0)
        return 80;
    return 0;
}

int mp4_input_set_format(struct mp4_channel *ch, struct mp4_format *fmt)
{
    if (ch == 0 || fmt == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfa9;
    if (ch->flags & 2)
        return 0xfab;
    memcpy(&ch->fmt, fmt, sizeof(ch->fmt));
    return 0;
}

int mp4_input_set_output(struct mp4_channel *ch, void *output)
{
    if (ch == 0 || output == 0)
        return 22;
    ch->filter->priv->output = output;
    ch->flags |= 2;
    return 0;
}

int mp4_input_set_stream(struct mp4_channel *ch, void *stream, void *arg)
{
    if (ch == 0 || ch->filter == 0 || stream == 0 || arg == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfa9;
    if (!(ch->flags & 2))
        return 0xfac;
    ch->filter->priv->stream = stream;
    ch->filter->priv->stream_arg = arg;
    return 0;
}

struct mp4_channel *IterateOutputChannels(struct mp4_filter *f, int *iter)
{
    if (*iter >= f->priv->nchannels)
        return 0;
    return &f->channels[(*iter)++];
}

int mp4_output_acquire(struct mp4_channel *ch)
{
    int rc;

    if (ch->flags & 1)
        return 0xfad;
    rc = MmfAllocateReadlist(&ch->filter->priv->readlist, ch->filter->mmf, 2, 2);
    if (rc)
        return rc;
    rc = MmfAcquireReadList(ch->filter->priv->readlist, &ch->filter->priv->list);
    if (rc)
        return rc;
    ch->flags |= 1;
    pthread_mutex_lock(&ch->filter->priv->mutex);
    ch->link->playing = 1;
    pthread_mutex_unlock(&ch->filter->priv->mutex);
    return 0;
}

int mp4_output_release(struct mp4_channel *ch)
{
    if (ch == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfaf;
    ch->flags &= ~1;
    MmfFreeReadlist(ch->filter->priv->readlist);
    ch->filter->priv->readlist = 0;
    if (ch->link->pool)
        MmfFreeMraPool(ch->link->pool);
    ch->link->pool = 0;
    return 0;
}

int mp4_output_iterate_formats(struct mp4_channel *ch, struct mp4_format *fmt, int *cookie)
{
    struct mp4_filter *f;

    f = ch->filter;
    if (*cookie >= f->priv->nchannels)
        return 0;
    (*cookie)++;
    memcpy(fmt, &ch->fmt, sizeof(ch->fmt));
    return 100;
}

int mp4_output_verify_format(struct mp4_channel *ch, struct mp4_format *a, struct mp4_format *b)
{
    if (b->f408 != a->f408)
        return 0;
    return 100;
}

int mp4_output_set_format(struct mp4_channel *ch, struct mp4_format *fmt)
{
    if (ch == 0 || fmt == 0)
        return 22;
    if (!(ch->flags & 1))
        return 0xfae;
    if (ch->flags & 8)
        return 0xfb0;
    memcpy(&ch->fmt, fmt, sizeof(ch->fmt));
    ch->flags |= 8;
    return 0;
}

int64_t mp4_frame_to_time(int frame, struct mp4_track *t)
{
    int i = 0;
    int prev = 0;
    int cum = 0;
    int64_t time = 0;

    while (i < t->stts_count) {
        cum += t->stts[i].count;
        if (frame > cum) {
            time += t->stts[i].count * t->stts[i].delta;
            i++;
            prev = cum;
        } else {
            time += (frame - prev) * t->stts[i].delta;
            break;
        }
    }
    return time;
}
