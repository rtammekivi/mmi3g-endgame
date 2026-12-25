#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "iom.h"
#include "mmedia.h"
#include "phone_move.h"

#define NAME "a2dp_player"
#define NSEC 1000000000ULL
#define POLL_NSEC 100000000
#define PAUSE_MSEC 1500
#define FLUSH_MSEC 50
#define MM_STATUS_WRITER_STOPPED 0x10
#define DCMD_WMS_PLAYER_TIME 0x4010057c
#define DCMD_WMS_SCAN_END 0x50d
#define DCMD_WMS_SCAN_FORWARD 0x510
#define DCMD_WMS_SCAN_BACKWARD 0x511

struct player_time {
    int position;
    int duration;
    int reports;
    int playing;
};

struct a2dp_class {
    int last_id;
    int ngraphs;
    pthread_mutex_t mutex;
    const char *audio_writer;
    short hi_prio;
    short mid_prio;
};

struct a2dp {
    struct iom *iom;
    struct options *options;
    struct a2dp_class *gc;
    MmGraph_t *mm;
    AOIStream_t *stream;
    MmFilter_t *writer;
    MmFilter_t *wms;
    char *output;
    char *url;
    int id;
    int spare;
    pthread_t thread;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    iom_time_t time;
    iom_status_t status;
    char reserved[16];
    iom_audio_info_t audio;
    int fd;
    unsigned interval;
    unsigned told;
    unsigned read_at;
    unsigned paused_at;
    int position;
    int reports;
    int scan;
    char playing;
    char pausing;
    char paused;
    volatile char new_track;
};

static const char *setting(const struct options *global, const struct settings *s, const char *name)
{
    const char *v;

    if (!(v = option_get(s->options, name)) && (!global || !(v = option_get(global, name))))
        io_log(NAME, LOG_ERROR, "Couldn't find the '%s' setting", name);
    return v;
}

static int numeric_setting(const struct settings *s, const char *name)
{
    const char *v;
    char *end;
    long n;

    if (!(v = setting(s->defaults, s, name)))
        return -1;
    n = strtol(v, &end, 10);
    if (n < 1 || n > 0x7fff || *end) {
        io_log(NAME, LOG_ERROR, "Bad numerical value of the '%s' setting (%s)", name, v);
        return -1;
    }
    return n;
}

static void *a2dp_init(struct module *m)
{
    const struct options *global = module_options("mmf");
    const struct settings *s = m->settings;
    struct a2dp_class *gc;

    if (!(gc = malloc(sizeof(*gc))))
        return 0;
    gc->last_id = gc->ngraphs = 0;
    if (!(gc->audio_writer = setting(global, s, "audio_writer")))
        goto fail;
    if ((gc->hi_prio = numeric_setting(s, "audio-hi-prio")) < 0)
        goto fail;
    if ((gc->mid_prio = numeric_setting(s, "audio-mid-prio")) < 0)
        goto fail;
    if (pthread_mutex_init(&gc->mutex, 0) == 0)
        return gc;
fail:
    free(gc);
    return 0;
}

static void a2dp_cleanup(struct a2dp_class *gc)
{
    pthread_mutex_destroy(&gc->mutex);
    free(gc);
}

static void *a2dp_create(struct a2dp_class *gc, struct iom *iom, struct options *options)
{
    struct a2dp *g;

    if (!(g = calloc(1, sizeof(*g))))
        return 0;
    g->status.state = 0;
    g->status.speed = 1000;
    g->iom = iom;
    g->gc = gc;
    g->options = options;
    g->fd = -1;
    g->reports = -1;
    if (pthread_mutex_init(&g->mutex, 0) == 0) {
        if (pthread_cond_init(&g->cond, 0) == 0) {
            pthread_mutex_lock(&gc->mutex);
            g->id = ++gc->last_id;
            gc->ngraphs++;
            pthread_mutex_unlock(&gc->mutex);
            return g;
        }
        pthread_mutex_destroy(&g->mutex);
    }
    free(g);
    return 0;
}

static void a2dp_destroy(struct a2dp *g)
{
    struct a2dp_class *gc;

    if (g->mm) {
        if (g->output) {
            pthread_mutex_lock(&g->mutex);
            g->iom = 0;
            pthread_cond_signal(&g->cond);
            pthread_mutex_unlock(&g->mutex);
            pthread_join(g->thread, 0);
        }
        MmDestroyGraph(g->mm);
        if (g->stream)
            g->stream->streamer->Close(g->stream);
    }
    if (g->fd != -1)
        close(g->fd);
    free(g->output);
    pthread_cond_destroy(&g->cond);
    pthread_mutex_destroy(&g->mutex);
    gc = g->gc;
    free(g);
    pthread_mutex_lock(&gc->mutex);
    gc->ngraphs--;
    pthread_mutex_unlock(&gc->mutex);
}

static void send_status(struct a2dp *g, int state)
{
    g->status.state = state;
    iom_event_send(g->iom, IOM_EVENT_STATUS, &g->status, sizeof(g->status));
}

static int finalize(struct a2dp *g, const char *output)
{
    AOIStream_t *s;
    int err;

    if (strcmp(g->gc->audio_writer, "wavfile_writer") == 0) {
        if (!(s = AoOpenFilespec(output, "wb"))) {
            io_log(NAME, LOG_ERROR, "Couldn't open output stream %s", output);
            return EIO;
        }
        MmSetOutputStream(g->writer, s);
        io_log(NAME, LOG_DEBUG1, "Writing to %s", output);
    } else {
        if ((err = MmSetResourceValue(g->writer, "AudioDevice", output)))
            io_log(NAME, LOG_ERROR, "Couldn't set audio device to '%s' (%d), carrying on anyway", output, err);
    }
    if ((err = MmFinalizeGraph(g->mm))) {
        io_log(NAME, LOG_ERROR, "Couldn't finalize the graph (%d)", err);
        return EIO;
    }
    mmf_audio_info(g->mm, &g->audio);
    io_log(NAME, LOG_DEBUG1, "Graph finalized");
    return 0;
}

static int set_resource(MmFilter_t *f, const char *name, const void *value)
{
    int err;

    if ((err = MmSetResourceValue(f, name, value)))
        io_log(NAME, LOG_DEBUG2, "Filter didn't support setting the %s resource (%ld).", name, err);
    return err;
}

static MmChannel_t *attach_queue(MmGraph_t *mm, MmChannel_t *out, int size, int prio)
{
    MmFilter_t *q;
    MmChannel_t *in;

    if (!(q = MmFindFilter(mm, "queue_filter"))) {
        io_log(NAME, LOG_ERROR, "Couldn't create queue filter");
        return 0;
    }
    set_resource(q, "MM_QUEUE_THREAD_PRIORITY_BASE", &prio);
    prio = 0;
    set_resource(q, "MM_QUEUE_THREAD_PRIORITY_INCREMENT", &prio);
    set_resource(q, "MM_QUEUE_SIZE", &size);
    if (!(in = MmAcquireInputChannel(q, 0))) {
        io_log(NAME, LOG_ERROR, "Couldn't get queue input channel");
        goto fail;
    }
    if (MmAttachChannels(out, in)) {
        io_log(NAME, LOG_ERROR, "Couldn't attach to queue input channel");
        goto fail;
    }
    if ((out = MmAcquireOutputChannel(q, 0)))
        return out;
    io_log(NAME, LOG_ERROR, "Couldn't acquire queue output channel");
fail:
    MmDestroyFilter(q);
    return 0;
}

static int build(struct a2dp *g, AOIStream_t *stream, const char *url)
{
    MmGraph_t *mm = g->mm;
    MmFilter_t *reader, *writer;
    MmChannel_t *out, *in;
    const char *name;
    int prio;

    if (!(g->wms = MmFindFilter(mm, "wms_control"))) {
        io_log(NAME, LOG_ERROR, "Couldn't load the wms_control filter");
        return IOM_ENOTSUP;
    }
    MmSetResourceValue(g->wms, "MM_WMS_PATH", url);
    if (!(reader = MmFindMediaReader(mm, stream))) {
        io_log(NAME, LOG_ERROR, "Couldn't load the MediaReader filter");
        return IOM_ENOTSUP;
    }
    if (!(out = MmAcquireOutputChannel(reader, MEDIA_TYPE_AUDIO))
        && !(out = MmAcquireOutputChannel(reader, MEDIA_TYPE_COMPRESSED | MEDIA_TYPE_AUDIO))) {
        io_log(NAME, LOG_ERROR, "Couldn't get an output channel from the MediaReader filter");
        return IOM_ENOTSUP;
    }
    if (!(out = attach_queue(mm, out, 2, g->gc->mid_prio)))
        return IOM_ENOTSUP;
    name = g->gc->audio_writer;
    if (!(writer = MmFindFilter(mm, name))) {
        io_log(NAME, LOG_ERROR, "Couldn't find the %s filter", name);
        return IOM_ENOTSUP;
    }
    prio = g->gc->hi_prio;
    g->writer = writer;
    set_resource(writer, "AudioWriterThreadPrioBase", &prio);
    prio = 0;
    set_resource(writer, "AudioWriterThreadPrioInc", &prio);
    if (!(in = MmAcquireInputChannel(writer, MEDIA_TYPE_AUDIO))) {
        io_log(NAME, LOG_ERROR, "Couldn't acquire an input of the %s filter", name);
        return EIO;
    }
    if (MmAttachChannels(out, in)) {
        io_log(NAME, LOG_ERROR, "Couldn't attach to the input of the %s filter", name);
        return IOM_ENOTSUP;
    }
    return 0;
}

static void track_changed(void *mm, int32_t event, void *data, uint32_t size, void *arg)
{
    struct a2dp *g = arg;

    g->new_track = 1;
    pthread_cond_signal(&g->cond);
}

static unsigned mono_ms(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void car_plays(struct a2dp *g)
{
    g->pausing = 0;
    g->paused = 0;
}

static void flush_writer(struct a2dp *g)
{
    struct media_control *c;
    int i;

    if (!(c = AoGetInterface(((const AOICtrl_t **)g->writer)[5], "MediaControl", 101, 0)))
        return;
    c->stop(g->writer);
    for (i = 0; i < FLUSH_MSEC && c->status(g->writer) != MM_STATUS_WRITER_STOPPED; i++)
        delay(1);
    c->start(g->writer, 0);
    c->resume(g->writer);
}

static void follow_player(struct a2dp *g, const struct player_time *t)
{
    unsigned now = mono_ms();
    int from = g->position + (g->playing ? now - g->read_at : 0);

    if (t->reports != g->reports && g->status.state == IOM_PLAYING && g->status.speed == 1000
        && phone_move(from, t->position, g->time.total) != PHONE_SAME)
        flush_writer(g);

    if (t->playing)
        car_plays(g);
    else if (g->playing) {
        g->pausing = 1;
        g->paused_at = now;
    }
    if (g->pausing && now - g->paused_at >= PAUSE_MSEC) {
        g->pausing = 0;
        g->paused = 1;
    }
    if (t->reports != g->reports) {
        g->position = t->position > 0 ? t->position : 0;
        g->told = now - g->interval;
    } else if (g->playing && t->playing)
        g->position += now - g->read_at;
    if (g->position > t->duration)
        g->position = t->duration > 0 ? t->duration : 0;
    g->time.cur = g->position;
    g->time.total = t->duration > 0 ? t->duration : 0;
    g->playing = t->playing;
    g->reports = t->reports;
    g->read_at = now;
    if (g->interval && g->status.state > IOM_STOPPED && now - g->told >= g->interval) {
        g->told = now;
        iom_event_send(g->iom, IOM_EVENT_TIME, &g->time, sizeof(g->time));
    }
}

static void *status_thread(void *arg)
{
    struct a2dp *g = arg;
    struct timespec ts;
    uint64_t nsec;
    uint32_t status;
    int state, speed, known;
    struct player_time t;

    pthread_mutex_lock(&g->mutex);
    while (g->iom && !g->output)
        pthread_cond_wait(&g->cond, &g->mutex);
    while (g->iom) {
        pthread_mutex_unlock(&g->mutex);
        known = g->fd != -1 && devctl(g->fd, DCMD_WMS_PLAYER_TIME, &t, sizeof(t), 0) == 0;
        pthread_mutex_lock(&g->mutex);
        if (!g->iom)
            break;
        if (known)
            follow_player(g, &t);
        if (g->new_track) {
            g->new_track = 0;
            iom_event_send(g->iom, IOM_EVENT_TRACK_INFO, &g->time, sizeof(g->time));
        }
        state = IOM_PLAYING;
        status = MmStatus(g->wms);
        speed = g->status.speed;
        switch (status) {
        case 0x01:
        case 0x02:
        case MM_STATUS_STOPPED:
        case 0x08:
        case 0x10:
            state = IOM_STOPPED;
            break;
        case MM_STATUS_PAUSED:
        case 0x40:
            state = IOM_PAUSED;
            speed = 0;
            break;
        case MM_STATUS_PLAYING:
        case 0x100:
            speed = g->scan ? g->scan : 1000;
            break;
        case 0x200:
            if (speed <= 1000)
                speed = 2000;
            break;
        case 0x400:
            if (speed >= 0)
                speed = -2000;
            break;
        default:
            io_log(NAME, LOG_ERROR, "Strange filter status (%d)", status);
            break;
        }
        if (state == IOM_PLAYING && g->paused && !g->scan) {
            state = IOM_PAUSED;
            speed = 0;
        }
        if (state != g->status.state || speed != g->status.speed) {
            g->status.speed = speed;
            send_status(g, state);
        }
        clock_gettime(CLOCK_REALTIME, &ts);
        nsec = ts.tv_nsec + POLL_NSEC;
        ts.tv_nsec = nsec % NSEC;
        ts.tv_sec += nsec / NSEC;
        pthread_cond_timedwait(&g->cond, &g->mutex, &ts);
    }
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static int a2dp_set_device(struct a2dp *g, const char *device)
{
    static const char scheme[] = "wms:";
    AOIStream_t *s;
    char *url;
    size_t len;
    int err;

    if (g->mm) {
        err = EBUSY;
        goto done;
    }
    len = strlen(device) + sizeof(scheme);
    if (!(url = malloc(len))) {
        err = ENOMEM;
        goto done;
    }
    if (!(g->mm = MmCreateGraph(NAME))) {
        io_log(NAME, LOG_ERROR, "Can't allocate memory for graph");
        err = ENOMEM;
        goto free_url;
    }
    memcpy(url, scheme, sizeof(scheme) - 1);
    strcpy(url + sizeof(scheme) - 1, device);
    if (!(s = AoOpenFilespec(url, "rb"))) {
        err = errno;
        io_log(NAME, LOG_ERROR, "Couldn't open '%s'", url);
        goto destroy;
    }
    strcpy(url, device);
    if ((err = build(g, s, url)))
        goto close;
    if ((err = MmEventSubscribe(g->mm, MM_EVENT_TRACK, track_changed, g)))
        io_log(NAME, LOG_ERROR, "No track events from the player (%d)", err);
    if (g->output && (err = finalize(g, g->output)))
        goto close;
    g->fd = open(device, O_RDONLY);
    pthread_mutex_lock(&g->mutex);
    if ((err = pthread_create(&g->thread, 0, status_thread, g))) {
        pthread_mutex_unlock(&g->mutex);
        goto close;
    }
    send_status(g, IOM_STOPPED);
    g->stream = s;
    g->url = url;
    pthread_mutex_unlock(&g->mutex);
    mmf_audio_info(g->mm, &g->audio);
    return 0;
close:
    s->streamer->Close(s);
destroy:
    MmDestroyGraph(g->mm);
    g->mm = 0;
free_url:
    free(url);
done:
    return err;
}

static int set_speed(struct a2dp *g, int speed)
{
    if (speed == 0)
        return MmPause(g->mm);
    if (speed < 0)
        return devctl(g->fd, DCMD_WMS_SCAN_BACKWARD, 0, 0, 0);
    if (speed > 1000)
        return devctl(g->fd, DCMD_WMS_SCAN_FORWARD, 0, 0, 0);
    if (g->scan)
        return devctl(g->fd, DCMD_WMS_SCAN_END, 0, 0, 0);
    return MmResume(g->mm);
}

static int a2dp_play(struct a2dp *g)
{
    int err;

    if ((err = pthread_mutex_lock(&g->mutex)) == 0) {
        car_plays(g);
        if (g->status.state == IOM_STOPPED) {
            if (!g->output)
                err = EINVAL;
            else if (!(err = MmStart(g->mm, 0))
                     && (!g->status.speed || !(err = set_speed(g, g->status.speed)))) {
                send_status(g, g->status.speed ? IOM_PLAYING : IOM_PAUSED);
                pthread_cond_signal(&g->cond);
            }
        }
        pthread_mutex_unlock(&g->mutex);
    }
    return err;
}

static int a2dp_stop(struct a2dp *g)
{
    pthread_mutex_lock(&g->mutex);
    if (g->status.state > IOM_STOPPED) {
        MmStop(g->mm);
        send_status(g, IOM_STOPPED);
    }
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static int a2dp_get_status(struct a2dp *g, iom_status_t *status)
{
    pthread_mutex_lock(&g->mutex);
    *status = g->status;
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static int a2dp_set_play_speed(struct a2dp *g, int speed)
{
    pthread_mutex_lock(&g->mutex);
    if (speed != g->status.speed) {
        if (speed)
            car_plays(g);
        if (g->status.state > IOM_STOPPED) {
            if (set_speed(g, speed)) {
                pthread_mutex_unlock(&g->mutex);
                return EIO;
            }
            send_status(g, speed ? IOM_PLAYING : IOM_PAUSED);
            pthread_cond_signal(&g->cond);
        }
        g->status.speed = speed;
        g->scan = speed < 0 || speed > 1000 ? speed : 0;
    }
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static int a2dp_send_command(struct a2dp *g, int command)
{
    const char *name;

    if (g->mm) {
        switch (command) {
        default:
            return IOM_ENOTSUP;
        case 0:
            name = "MM_WMS_NEXT";
            break;
        case 1:
            name = "MM_WMS_PREV";
            break;
        }
        MmSetResourceValue(g->wms, name, 0);
    }
    return 0;
}

static int a2dp_attach_output(struct a2dp *g, const char *output, int *id)
{
    char *s;
    int err;

    if (g->output) {
        io_log(NAME, LOG_ERROR, "Multiple audio devices unsupported");
        err = EBUSY;
    } else if (!(s = strdup(output))) {
        io_log(NAME, LOG_ERROR, "attach_output() out of memory");
        err = ENOMEM;
    } else if (g->mm && (err = finalize(g, s))) {
        free(s);
    } else {
        g->output = s;
        *id = 0;
        err = 0;
    }
    return err;
}

static int a2dp_detach_output(struct a2dp *g, int id)
{
    int err;

    pthread_mutex_lock(&g->mutex);
    if (id || !g->output)
        err = EINVAL;
    else if (g->mm)
        err = EBUSY;
    else {
        free(g->output);
        g->output = 0;
        err = 0;
    }
    pthread_mutex_unlock(&g->mutex);
    return err;
}

static int a2dp_set_volume(struct a2dp *g, int id, const iom_volume_t *v)
{
    int volume = v->volume;
    int balance = v->balance;
    int mute = v->mute;
    int err;

    pthread_mutex_lock(&g->mutex);
    if (!g->mm || id || !g->output)
        err = EINVAL;
    else {
        MmSetResourceValue(g->mm, "Volume", &volume);
        MmSetResourceValue(g->mm, "Balance", &balance);
        MmSetResourceValue(g->mm, "Mute", &mute);
        err = 0;
    }
    pthread_mutex_unlock(&g->mutex);
    return err;
}

static int a2dp_get_volume(struct a2dp *g, int id, iom_volume_t *v)
{
    int volume, balance, mute;
    int *p;
    int err;

    pthread_mutex_lock(&g->mutex);
    if (!g->writer)
        err = EINVAL;
    else {
        volume = (p = MmGetResourceValue(g->writer, "Volume")) ? *p : 0;
        balance = (p = MmGetResourceValue(g->writer, "Balance")) ? *p : 0;
        mute = (p = MmGetResourceValue(g->writer, "Mute")) ? *p : 0;
        v->volume = volume;
        v->balance = balance;
        v->mute = mute;
        err = 0;
    }
    pthread_mutex_unlock(&g->mutex);
    return err;
}

static int a2dp_set_time_notification(struct a2dp *g, unsigned interval)
{
    pthread_mutex_lock(&g->mutex);
    g->interval = interval;
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static int a2dp_get_time_notification(struct a2dp *g, unsigned *interval)
{
    *interval = g->interval;
    return 0;
}

static int a2dp_get_time(struct a2dp *g, iom_time_t *t)
{
    pthread_mutex_lock(&g->mutex);
    if (g->mm) {
        *t = g->time;
    }
    pthread_mutex_unlock(&g->mutex);
    return 0;
}

static void *a2dp_get_track_info(struct a2dp *g, int index, iom_trackinfo_t *info)
{
    if (index || !g->mm)
        return 0;
    info->trkid = g->time.trkid;
    info->audio = &g->audio;
    info->metadata = 0;
    return info;
}

static int a2dp_get_capabilities(struct a2dp *g, unsigned *caps)
{
    *caps = 2;
    return 0;
}

static const struct graph_class a2dp_player;

static int a2dp_module_init(struct dll *dll, void *opts)
{
    return graph_register(dll, &a2dp_player, opts);
}

static const struct graph_funcs graph = {
    a2dp_create,
    a2dp_destroy,
    0,
    0,
    0,
    0,
    0,
    a2dp_play,
    a2dp_stop,
    a2dp_get_time,
    a2dp_get_status,
    a2dp_set_play_speed,
    a2dp_send_command,
    a2dp_set_time_notification,
    a2dp_get_time_notification,
    0,
    0,
    0,
    a2dp_get_track_info,
    0,
    0,
    a2dp_get_capabilities,
};

static const struct output_funcs output = {
    a2dp_attach_output,
    a2dp_detach_output,
    a2dp_set_volume,
    a2dp_get_volume,
};

static const struct device_funcs device = {
    a2dp_set_device,
};

static const struct graph_class a2dp_player = {
    NAME,
    1,
    a2dp_init,
    a2dp_cleanup,
    &graph,
    &output,
    0,
    &device,
};

const struct module_funcs temic_bluetooth = {
    a2dp_module_init,
};
