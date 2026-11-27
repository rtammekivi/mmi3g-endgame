#include "stream_reader.h"

int stream_reader_set_seek_target(struct sr_obj *o, int v)
{
    struct sr_pad *p;

    if (o == 0)
        return 22;
    p = o->pad;
    pthread_mutex_lock(&p->ops->m18);
    p->ops->f2c = 1;
    p->ops->f28 = v;
    pthread_mutex_unlock(&p->ops->m18);
    return 0;
}

int stream_reader_set_f14(struct sr_obj *o, int v)
{
    struct sr_pad *p;

    if (o == 0)
        return 22;
    p = o->pad;
    pthread_mutex_lock(&p->ops->m18);
    p->ops->f14 = v;
    pthread_mutex_unlock(&p->ops->m18);
    return 0;
}

unsigned int stream_reader_get_mode(struct sr_obj *o)
{
    unsigned int v = o->pad->f458;

    if ((v & 0xc) == 0)
        v = 2;
    return v;
}

int reader_seek(struct sr_pad *p, int64_t t, int whence, int64_t off);

int stream_reader_seek_pad(struct sr_obj *o, int64_t t, int unused, int64_t off)
{
    struct sr_pad *p = o->pad;
    int rc;

    if (off == -1)
        return 0;
    pthread_mutex_lock(&p->ops->m18);
    rc = reader_seek(p, t, 0, off);
    if (rc == 0) {
        p->ops->f30 = 0;
        p->ops->f34 = 0;
        p->ops->f38 = 1;
    }
    pthread_mutex_unlock(&p->ops->m18);
    return rc;
}
