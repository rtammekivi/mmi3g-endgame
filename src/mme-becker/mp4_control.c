#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <aoi/aoi_core.h>
#include <aoi/aoi_mime.h>
#include "mp4_meta.h"
#include "mp4_parser.h"

void AoLog(int level, const char *fmt, ...);
int MmfReleaseMra(struct mmf_mra *mra, void *iface);

extern char s_name[] __asm__("s_081ea4b4");
extern char mp4_deconstructor[] __asm__("d_08225470");
extern char mp4_stream_inspector[] __asm__("d_08225478");
extern char mp4_metadata_parser[] __asm__("d_082254ec");
extern char mp4_media_input[] __asm__("d_082254fc");
extern char mp4_media_output[] __asm__("d_08225518");
extern char mp4_time_converter[] __asm__("d_08225538");
extern char mp4_seeker[] __asm__("d_08225540");
extern char mp4_set_input_position[] __asm__("d_08225548");
extern char mp4_trick_play[] __asm__("d_0822554c");
extern char mp4_list_maker[] __asm__("d_0822555c");
extern char mp4_resource_access[] __asm__("d_08225560");

static const AOMimeInfo_t mp4_mimeinfo[] = {
    { "video/audio/x-mpeg", "mp4,m4a", "MPEG-4 video audio" },
    { 0, 0, 0 },
};

int mp4_rate_mimetype(char *mime)
{
    int i;

    i = 0;
    while (mp4_mimeinfo[i].mimetype) {
        if (strcmp(mp4_mimeinfo[i].mimetype, mime) == 0)
            return 80;
        i++;
    }
    return 0;
}

int mp4_flush(struct mp4_filter *f)
{
    int i;

    pthread_mutex_lock(&f->priv->mutex);
    f->priv->f7c = 0;
    for (i = 0; i < f->priv->nchannels; i++) {
        if (f->priv->trk[i].f0 != -1)
            f->priv->trk[i].f0 = -1;
    }
    if (f->priv->mra) {
        MmfReleaseMra(f->priv->mra, f->priv->stream);
        f->priv->mra = 0;
    }
    pthread_mutex_unlock(&f->priv->mutex);
    return 0;
}

int mp4_start(struct mp4_filter *f, int64_t start)
{
    int rc = 0;
    int err = 0;

    err = pthread_mutex_lock(&f->priv->state_mutex);
    if (err)
        return err;
    f->priv->state = 0x40;
    err = pthread_mutex_unlock(&f->priv->state_mutex);
    if (err && !rc)
        return err;
    return rc;
}

int mp4_stop(struct mp4_filter *f)
{
    int rc = 0;
    int i;
    int err = 0;

    if (f->priv->state == 16)
        return rc;
    err = pthread_mutex_lock(&f->priv->state_mutex);
    if (err)
        return err;
    f->priv->state = 16;
    for (i = 0; i < f->priv->nchannels; i++) {
        if (f->channels[i].link->waiting == 1)
            sem_post(&f->channels[i].link->sem);
    }
    err = pthread_mutex_unlock(&f->priv->state_mutex);
    if (err && !rc)
        return err;
    return rc;
}

int mp4_pause(struct mp4_filter *f)
{
    int rc = 0;
    int err = 0;

    err = pthread_mutex_lock(&f->priv->state_mutex);
    if (err)
        return err;
    if (f->priv->state & 0x785)
        f->priv->state = 0x40;
    err = pthread_mutex_unlock(&f->priv->state_mutex);
    if (err)
        return err;
    return rc;
}

int mp4_resume(struct mp4_filter *f, int64_t t)
{
    int rc = 0;
    int err = 0;

    err = pthread_mutex_lock(&f->priv->state_mutex);
    if (err)
        return err;
    f->priv->state = 0x100;
    err = pthread_mutex_unlock(&f->priv->state_mutex);
    if (err && !rc)
        return err;
    return rc;
}

int mp4_status(struct mp4_filter *f)
{
    int state = 16;
    int err = 0;

    switch (pthread_mutex_lock(&f->priv->state_mutex)) {
    case 0:
        state = f->priv->state;
        if ((err = pthread_mutex_unlock(&f->priv->state_mutex) != 0))
            state = 16;
    }
    return state;
}

int mp4_event_iterate(struct mp4_filter *f, int *type, int *cookie)
{
    switch (*cookie) {
    case 0:
        AoLog(7, "%s iterating through our postable event returning type = 0x%x %s", f->name, 4,
            "MM_EV_METADATA_UPDATE");
        *type = 4;
        break;
    default:
        AoLog(7, "%s iterating through our postable event END cookie = %d", f->name, *cookie);
        return -1;
    }
    (*cookie)++;
    return 0;
}

void mp4_event_register(struct mp4_filter *f, void (*post)(void *, int, void *, int))
{
    f->priv->post = post;
    AoLog(7, "%s filter 0x%x registering the %p event post function", f->name, f, post);
}

int mp4_event_interest(struct mp4_filter *f, int ev)
{
    AoLog(7, "icy_parser a client is interested in event 0x%x", ev);
    return 0;
}

int mp4_metadata_get(struct mp4_filter *f, struct meta_tags **tags)
{
    if (f == 0 || tags == 0)
        return 22;
    if (f->priv->tags)
        *tags = f->priv->tags;
    else
        return 0xfcc;
    return 0;
}

void mp4_metadata_release(struct mp4_filter *f)
{
}

int mp4_metadata_find(struct meta_tags *t, char *name, int index, char **value, int *a1, int *a0)
{
    return meta_find_tag(t, name, index, value, a1, a0);
}

int mp4_metadata_next(struct meta_tags *t, int *iter, char **name, char **value, int *a1, int *a0)
{
    return meta_next_tag(t, iter, name, value, a1, a0);
}

static void *mp4_mimetype_inspector[] = { mp4_rate_mimetype };
static void *mp4_media_flush[] = { mp4_flush };
static void *mp4_media_control[] = { mp4_start, mp4_stop, mp4_pause, mp4_resume, mp4_status };
static void *mp4_event_producer[] = { mp4_event_iterate, mp4_event_register, mp4_event_interest };
static void *mp4_metadata_reader[] = { mp4_metadata_get, mp4_metadata_release, mp4_metadata_find, mp4_metadata_next };

AOInterface_t mp4_parser_interfaces[] = {
    { s_name, 1, "mp4_parser" },
    { "Version", 100, 0 },
    { "MimeInfo", 100, (void *)mp4_mimeinfo },
    { "AODeConstructor", 100, mp4_deconstructor },
    { "MediaInput", 101, mp4_media_input },
    { "MediaOutput", 101, mp4_media_output },
    { "MediaFlush", 100, mp4_media_flush },
    { "MediaTimeConverter", 100, mp4_time_converter },
    { "MediaSeeker", 102, mp4_seeker },
    { "MediaTrickPlay", 100, mp4_trick_play },
    { "MediaListMaker", 100, mp4_list_maker },
    { "AOStreamInspector", 100, mp4_stream_inspector },
    { "AOMimetypeInspector", 100, mp4_mimetype_inspector },
    { "AOResourceAccess", 100, mp4_resource_access },
    { "AOMetadataParser", 100, mp4_metadata_parser },
    { "MediaControl", 101, mp4_media_control },
    { "MediaMetadataReader", 100, mp4_metadata_reader },
    { "MediaEventProducer", 100, mp4_event_producer },
    { "MediaSetInputPosition", 100, mp4_set_input_position },
    { 0, 0, 0 },
};
