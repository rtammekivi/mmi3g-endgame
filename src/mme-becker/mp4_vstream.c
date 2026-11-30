#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp4_parser.h"
#include "mp4_meta.h"

void AoLog(int level, const char *fmt, ...);
int MP4Close(void *file);

struct mp4_resource {
    char *name;
    char *desc;
    int value;
    void *range;
    int type;
};

extern int mp4_instance __asm__("d_08225438");
extern char mp4_resource_template[] __asm__("d_081ea17c");

int64_t vstream_remaining(struct vstream *vs)
{
    if (!vs)
        return 0;
    return vs->end - vs->pos;
}

int vstream_open(struct vstream *vs, struct mp4_src *src, int64_t len, unsigned char type, unsigned char flag)
{
    int n;

    if (!vs)
        return -1;
    if (len % 2)
        return -1;
    vs->pos = 0;
    vs->base = 0;
    vs->src = src;
    vs->type = type;
    vs->flag = flag;
    vs->size = vs->src->vt->size(vs->src->cookie);
    vs->buf = malloc(20000);
    if (!vs->buf) {
        vs->end = 0;
        vs->limit = 0;
        return -1;
    }
    vs->end = len;
    vs->limit = len;
    n = 0;
    if (vs->flag == 1)
        n = vs->src->vt->read(vs->src->cookie, vs->buf, vs->limit);
    else if (vs->flag == 2)
        n = vs->src->vt->read2(vs->src->cookie, vs->buf, vs->limit);
    if (n != len) {
        vs->end = 0;
        vs->limit = 0;
        free(vs->buf);
        return -1;
    }
    return 0;
}

void vstream_close(struct vstream *vs)
{
    if (!vs)
        return;
    if (vs->buf)
        free(vs->buf);
    return;
}

int64_t vstream_fill(struct vstream *vs, uint64_t pos)
{
    int n;

    if (vs->src->vt->seek(vs->src->cookie, pos, 0) == -1)
        return -1;
    n = vs->src->vt->read(vs->src->cookie, vs->buf, vs->limit);
    vs->base = vs->pos = pos;
    vs->end = vs->pos + n;
    return n;
}

int64_t vstream_read(struct vstream *vs, void *buf, unsigned int n)
{
    int cnt;

    if (!vs)
        return 0;
    if (vs->pos + n > vs->end) {
        if (vs->type == 0) {
            n = vstream_remaining(vs);
        } else if (vs->flag == 1) {
            if (vstream_fill(vs, vs->pos) < 0)
                return -1;
        } else if (vs->flag == 2) {
            return -1;
        }
    }
    if (n > vstream_remaining(vs)) {
        if (vs->src->vt->seek(vs->src->cookie, vs->pos, 0) == -1)
            return -1;
        if ((cnt = vs->src->vt->read(vs->src->cookie, buf, n)) > 0)
            vstream_fill(vs, vs->pos + cnt);
        return cnt;
    } else {
        memcpy(buf, vs->buf + (int)(vs->pos - vs->base), n);
        vs->pos += n;
        return n;
    }
}

int64_t vstream_tell(struct vstream *vs)
{
    if (!vs)
        return -1;
    return vs->pos;
}

int vstream_seek(struct vstream *vs, uint64_t pos)
{
    if (!vs)
        return -1;
    if (pos <= vs->size) {
        if (pos > vs->end || pos < vs->base) {
            if (vstream_fill(vs, pos) < 0)
                return -1;
        } else {
            vs->pos = pos;
        }
        return 0;
    }
    return -1;
}

int64_t vstream_length(struct vstream *vs)
{
    if (!vs)
        return 0;
    return vs->size;
}

void mp4_post_event(struct mp4_filter *o, int ev, void *data, int len)
{
    if (o->priv->post) {
        AoLog(7, "mp4_parser %s posting event 0x%x with data = %p len = %d", o->name, ev, data, len);
        o->priv->post(o, ev, data, len);
    }
}

int MP4ReadCb_vstream(void *buf, int size, void *handle)
{
    uint64_t r;
    struct vstream *vs = handle;

    r = vstream_read(vs, buf, size);
    return r;
}

int MP4SeekCb_vstream(int64_t pos, void *handle)
{
    struct vstream *vs = handle;

    return vstream_seek(vs, pos);
}

int64_t MP4TellCb_vstream(void *handle)
{
    struct vstream *vs = handle;

    return vstream_tell(vs);
}

int64_t MP4LengthCb_vstream(void *handle)
{
    struct vstream *vs = handle;

    return vstream_length(vs);
}

static char *ftyp_brands[] = { "qt  ", "mp41", "mp42", "M4A ", "M4V ", "3gp6", "isom", "MSNV", 0 };

int vstream_read_box(struct vstream *vs, char *type)
{
    int size;

    if (vstream_read(vs, &size, 4) != 4)
        return -1;
    size = ((size >> 24) & 0xff) | ((size >> 8) & 0xff00) | ((size & 0xff00) << 8) | ((size & 0xff) << 24);
    if (vstream_read(vs, type, 4) != 4)
        return -1;
    type[4] = 0;
    return size;
}

int mp4_is_supported(struct vstream *vs)
{
    char box[8];
    char brand[8];
    int n = 0;
    int i;

    n = vstream_read_box(vs, box);
    if (strcmp(box, "ftyp") == 0) {
        if (vstream_read(vs, brand, 4) != 4)
            return 0;
        brand[4] = 0;
        i = 0;
        while (ftyp_brands[i]) {
            if (strcmp(brand, ftyp_brands[i++]) == 0)
                return 1;
        }
        return 0;
    } else if (strcmp(box, "moov") == 0 || strcmp(box, "mdat") == 0 || strcmp(box, "free") == 0 ||
        strcmp(box, "junk") == 0 || strcmp(box, "pnot") == 0 || strcmp(box, "skip") == 0 ||
        strcmp(box, "pict") == 0 || strcmp(box, "wide") == 0) {
        return 1;
    }
    return 0;
}

int mp4_destroy(void *h)
{
    struct mp4_filter *f = h;
    int i;
    int j;

    if (f == 0)
        return 22;
    if (f->channels) {
        for (i = 0; i < f->priv->nchannels; i++) {
            if (f->channels[i].link) {
                if (f->channels[i].link)
                    sem_destroy(&f->channels[i].link->sem);
                free(f->channels[i].link);
            }
        }
        if (f->channels->f4)
            free(f->channels->f4);
        free(f->channels);
    }
    if (f->priv) {
        if (f->priv->tags) {
            meta_tags_free(f->priv->tags);
            f->priv->tags = 0;
        }
        pthread_mutex_destroy(&f->priv->lock);
        pthread_mutex_destroy(&f->priv->mutex);
        pthread_mutex_destroy(&f->priv->state_mutex);
        sem_destroy(&f->priv->sem118);
        sem_destroy(&f->priv->sem120);
        if (f->priv->file) {
            MP4Close(f->priv->file);
            f->priv->file = 0;
        }
        if (f->priv->tracks) {
            for (i = 0; i < f->priv->ntracks; i++) {
                if (f->priv->tracks[i].n270) {
                    for (j = 0; j < f->priv->tracks[j].n270; j++) {
                        if (f->priv->tracks[i].e274[j].p0)
                            free(f->priv->tracks[i].e274[j].p0);
                        if (f->priv->tracks[i].e274[j].p4)
                            free(f->priv->tracks[i].e274[j].p4);
                    }
                }
                if (f->priv->tracks[i].n271) {
                    for (j = 0; j < f->priv->tracks[i].n271; j++) {
                        if (f->priv->tracks[i].e278[j].p0)
                            free(f->priv->tracks[i].e278[j].p0);
                        if (f->priv->tracks[i].e278[j].p4)
                            free(f->priv->tracks[i].e278[j].p4);
                    }
                }
                if (f->priv->tracks[i].stsc)
                    free(f->priv->tracks[i].stsc);
                if (f->priv->tracks[i].sizes)
                    free(f->priv->tracks[i].sizes);
                if (f->priv->tracks[i].offs)
                    free(f->priv->tracks[i].offs);
                if (f->priv->tracks[i].num)
                    free(f->priv->tracks[i].num);
                if (f->priv->tracks[i].f138)
                    free(f->priv->tracks[i].f138);
                if (f->priv->tracks[i].first)
                    free(f->priv->tracks[i].first);
                if (f->priv->tracks[i].f15c)
                    free(f->priv->tracks[i].f15c);
                if (f->priv->tracks[i].f14c)
                    free(f->priv->tracks[i].f14c);
                if (f->priv->tracks[i].stts)
                    free(f->priv->tracks[i].stts);
            }
            if (f->priv->f94)
                free(f->priv->f94);
            if (f->priv->trk)
                free(f->priv->trk);
            if (f->priv->fdc)
                free(f->priv->fdc);
            if (f->priv->f98)
                free(f->priv->f98);
            free(f->priv->tracks);
        }
        if (f->priv->ffc)
            free(f->priv->ffc);
        if (f->priv->ff4)
            free(f->priv->ff4);
        if (f->priv->refs)
            free(f->priv->refs);
        if (f->priv->audio_tracks)
            free(f->priv->audio_tracks);
        if (f->priv->video_tracks)
            free(f->priv->video_tracks);
        if (f->priv->resources)
            free(f->priv->resources);
        free(f->priv);
    }
    if (f->mmf) {
        if (f->mmf->f4)
            free(f->mmf->f4);
        free(f->mmf);
    }
    if (f->name)
        free(f->name);
    free(f);
    return 0;
}

void *mp4_create(void *arg)
{
    struct mp4_filter *f;
    char name[32];
    struct mp4_resource *r;
    int base;

    if ((f = (struct mp4_filter *)calloc(1, sizeof(*f))) == 0)
        return 0;
    sprintf(name, "MP4Parser%d", mp4_instance++);
    if ((f->name = strdup(name)) == 0)
        return (void *)mp4_destroy(f);
    f->type = 2;
    if ((f->priv = calloc(1, sizeof(struct mp4_priv))) == 0) {
        if (f->name)
            free(f->name);
        return 0;
    }
    if (pthread_mutex_init(&f->priv->lock, 0) != 0) {
        if (f->priv)
            free(f->priv);
        if (f->name)
            free(f->name);
        return 0;
    }
    if (pthread_mutex_init(&f->priv->mutex, 0) != 0) {
        if (f->priv)
            free(f->priv);
        if (f->name)
            free(f->name);
        return 0;
    }
    if (pthread_mutex_init(&f->priv->state_mutex, 0) != 0) {
        if (f->priv)
            free(f->priv);
        if (f->name)
            free(f->name);
        return 0;
    }
    if (sem_init(&f->priv->sem118, 0, 0) != 0) {
        pthread_mutex_destroy(&f->priv->lock);
        pthread_mutex_destroy(&f->priv->mutex);
        pthread_mutex_destroy(&f->priv->state_mutex);
        if (f->priv)
            free(f->priv);
        if (f->name)
            free(f->name);
        return 0;
    }
    if (sem_init(&f->priv->sem120, 0, 0) != 0) {
        pthread_mutex_destroy(&f->priv->lock);
        pthread_mutex_destroy(&f->priv->mutex);
        pthread_mutex_destroy(&f->priv->state_mutex);
        sem_destroy(&f->priv->sem118);
        if (f->priv)
            free(f->priv);
        if (f->name)
            free(f->name);
        return 0;
    }
    if ((f->priv->resources = malloc(0xb4)) == 0)
        return (void *)mp4_destroy(f);
    memcpy(f->priv->resources, mp4_resource_template, 0xb4);
    for (r = f->priv->resources; r->name; r++) {
        base = (int)f->priv;
        r->value = base + r->value;
    }
    if ((f->mmf = calloc(1, sizeof(struct mp4_mmf))) == 0)
        return (void *)mp4_destroy(f);
    if ((f->mmf->f4 = strdup("MP4AudioIn")) == 0)
        return (void *)mp4_destroy(f);
    f->mmf->f0 = 4;
    f->mmf->filter = f;
    f->mmf->flags |= 0x10;
    f->mmf->f8 = 1;
    f->mmf->f10 = 0x80000004;
    f->priv->pad114 = -1;
    f->priv->f44 = 1;
    f->priv->f48 = 1;
    f->priv->ff4 = 0;
    f->priv->ffc = 0;
    f->priv->f2c = 0;
    f->priv->trick_time = 300;
    return f;
}
