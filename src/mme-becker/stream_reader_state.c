#include "stream_reader.h"

void AoLog(int level, const char *fmt, ...);

int stream_reader_state_prepare(struct sr_obj *o)
{
    struct sr_ops *ops = o->pad->ops;

    pthread_mutex_lock(&ops->m20);
    ops->f48 = 0x40;
    pthread_mutex_unlock(&ops->m20);
    return 0;
}

int stream_reader_state_reset(struct sr_obj *o)
{
    struct sr_ops *ops = o->pad->ops;

    pthread_mutex_lock(&ops->m20);
    ops->f48 = 0x10;
    ops->f3c = 0x10;
    pthread_mutex_unlock(&ops->m20);
    return 0;
}

int stream_reader_state_prepare2(struct sr_obj *o)
{
    struct sr_ops *ops = o->pad->ops;

    pthread_mutex_lock(&ops->m20);
    ops->f48 = 0x40;
    pthread_mutex_unlock(&ops->m20);
    return 0;
}

int stream_reader_state_advance(struct sr_obj *o)
{
    struct sr_ops *ops = o->pad->ops;

    pthread_mutex_lock(&ops->m20);
    if (ops->f48 == 0x40)
        ops->f48 = 0x100;
    pthread_mutex_unlock(&ops->m20);
    return 0;
}

int stream_reader_state_get(struct sr_obj *o)
{
    struct sr_ops *ops = o->pad->ops;
    int r;

    pthread_mutex_lock(&ops->m20);
    if (ops->f3c == 4 && ops->f48 == 0x100)
        r = 4;
    else
        r = ops->f48;
    pthread_mutex_unlock(&ops->m20);
    return r;
}

int stream_reader_get_size(struct sr_obj *o)
{
    struct sr_src *src;
    int (**res)(void *);

    if (o != 0 && o->type == 2) {
        src = o->pad->ops->src;
        if (src != 0 && (res = o->pad->ops->res) != 0)
            return (*res)(src->cookie);
    }
    return 0;
}

int stream_reader_get_seekable(struct sr_obj *o)
{
    struct sr_src *src;
    int (**res)(void *);
    int r = 22;

    if (o != 0 && o->type == 2) {
        src = o->pad->ops->src;
        if (src != 0 && (res = o->pad->ops->res) != 0)
            r = res[1](src->cookie);
        else
            r = 0xfc0;
    }
    return r;
}

int stream_reader_next_event(void *ctx, int *out, int *idx)
{
    switch (*idx) {
    case 0:
        *out = 1;
        break;
    case 1:
        *out = 6;
        break;
    case 2:
        *out = 7;
        break;
    case 3:
        *out = 8;
        break;
    default:
        return -1;
    }
    *idx = *idx + 1;
    return 0;
}

void stream_reader_set_f68(struct sr_obj *o, int v)
{
    o->pad->ops->f68 = v;
}

int stream_reader_register_event(struct sr_obj *o, int ev)
{
    struct sr_ops *ops = o->pad->ops;

    switch (ev) {
    case 1:
        ops->f6c = ops->f68;
        break;
    case 6:
        ops->f70 = ops->f68;
        break;
    case 7:
        ops->f74 = ops->f68;
        break;
    case 8:
        ops->f78 = ops->f68;
        break;
    default:
        AoLog(3, "stream_reader a client is trying to register an unsupported event 0x%x", ev);
        return -1;
    }
    return 0;
}
