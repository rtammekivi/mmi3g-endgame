#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include "stream_reader.h"

extern int stream_reader_count __asm__("d_08224bd4");

int MmfFreeMraPool(void *pool);

int stream_reader_destroy(struct sr_obj *o);

struct sr_obj *stream_reader_create(void)
{
    struct sr_obj *o;
    struct sr_ops *ops;
    char buf[20];
    int n;

    o = calloc(1, 0x1c);
    if (o != NULL) {
        n = stream_reader_count++;
        sprintf(buf, "StreamReader%d", n);
        if ((o->name = strdup(buf)) != NULL) {
            o->type = 2;
            if ((o->pad = calloc(1, 0x488)) != NULL) {
                if ((o->pad->name = strdup("RawDataOut")) != NULL) {
                    if ((o->pad->ops = calloc(1, 0x80)) != NULL) {
                        pthread_mutex_init(&o->pad->ops->m18, 0);
                        pthread_mutex_init(&o->pad->ops->m20, 0);
                        o->pad->type = 4;
                        o->pad->f10 = 0;
                        o->pad->f444 = 1;
                        o->pad->f8 = 2;
                        o->pad->cookie = o;
                        ops = o->pad->ops;
                        ops->f3c = 0x10;
                        ops->f48 = 0x10;
                        return o;
                    }
                }
            }
        }
        stream_reader_destroy(o);
    }
    return NULL;
}

int stream_reader_destroy(struct sr_obj *o)
{
    if (o == NULL)
        return 22;
    if (o->pad != NULL) {
        if (o->pad->name != NULL)
            free(o->pad->name);
        if (o->pad->ops != NULL) {
            pthread_mutex_destroy(&o->pad->ops->m18);
            pthread_mutex_destroy(&o->pad->ops->m20);
            free(o->pad->ops);
        }
        free(o->pad);
    }
    if (o->name != NULL)
        free(o->name);
    free(o);
    return 0;
}

void *AoGetInterface(void *ctrl, const char *name, int version, int index);
void *MmfGetStreamerInterface(void *ctrl, const char *name, int version, int index);

int stream_reader_attach(struct sr_obj *o, struct sr_src *src)
{
    struct sr_pad *p = o->pad;

    if (p->fc & 1)
        return 0xfad;
    p->ops->src = src;
    p->ops->seektime = AoGetInterface(src->ctrl, "MediaStreamerSeekTime", 100, 0);
    p->ops->res = MmfGetStreamerInterface(src->ctrl, "AOResourceAccess", 100, 0);
    if (src->vt->size(src->cookie) > 0)
        p->ops->pos = src->vt->size(src->cookie);
    return 0;
}

struct sr_src *stream_reader_source(struct sr_obj *o)
{
    if (o == NULL)
        return NULL;
    return o->pad->ops->src;
}

struct sr_pad *stream_reader_start(struct sr_obj *o, int *flag)
{
    struct sr_pad *p;
    int *c;

    if (o == NULL || flag == NULL || *flag != 0)
        return NULL;
    *flag = 1;
    p = o->pad;
    if (p->ops->stream == NULL) {
        if ((p->ops->stream = MmfGetStreamerInterface(p->ops->src->ctrl, "MediaStreamer", 100, 0)) != NULL) {
            (*p->ops->stream)(p->ops->src->cookie, &p->f10);
            if (p->f10 == 0)
                p->fc = 4;
        } else {
            p->fc = 4;
            c = (int *)((char *)p + 0x3fc);
            c[7] = 0x1000;
            c[8] = 1;
            c[11] = 0;
            c[10] = 0x300;
            c[9] = 1;
        }
    }
    return p;
}

int stream_reader_pad_enable(struct sr_pad *p)
{
    int r;

    if ((p->fc & 1) == 0) {
        r = 0;
        p->fc |= 1;
    } else {
        r = -1;
    }
    return r;
}

int stream_reader_pad_disable(struct sr_pad *p)
{
    p->fc &= ~1;
    if (p->ops->f8 != NULL)
        MmfFreeMraPool(p->ops->f8);
    p->ops->f8 = NULL;
    return 0;
}
