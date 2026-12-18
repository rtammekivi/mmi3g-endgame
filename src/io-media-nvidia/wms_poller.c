/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 select=0x080453b4 __get_errno_ptr=0x08045684 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct wms_sigevent {
    int sigev_notify;
    int sigev_coid;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct wms_pulse {
    unsigned short type;
    unsigned short subtype;
    signed char code;
    unsigned char zero[3];
    int value;
    int scoid;
};

struct wms_priv {
    int fd;
    char path[0x800];
    volatile int quit;
    struct { int x[4]; } mutex;
    int connected;
    int media;
    int system;
    int battery;
    char pad[0x834 - 0x828];
    int flags;
    char pad838[0x854 - 0x838];
    int params;
    char pad858[0x870 - 0x858];
    int pos;
    int dur;
    long pause_due;
    long base;
    int chid;
    int coid;
};

struct wms {
    int type;
    char *name;
    int pad[2];
    struct wms_priv *priv;
    int pad2;
    void *graph;
};

extern const char msg_select[] __asm__("s_082a2bf8");
extern const char msg_thread_exit[] __asm__("s_082a2a94");
extern const char msg_stream[] __asm__("s_082a2c20");
extern const char msg_position[] __asm__("s_082a2c48");
extern const char msg_command[] __asm__("s_082a2c74");
extern const char msg_track[] __asm__("s_082a2c9c");
extern const char msg_connect[] __asm__("s_082a2cc4");
extern const char msg_media[] __asm__("s_082a2cec");
extern const char msg_battery[] __asm__("s_082a2d14");
extern const char msg_battery_err[] __asm__("s_082a2d3c");
extern const char msg_system[] __asm__("s_082a2d6c");
extern const char msg_params[] __asm__("s_082a2d94");
extern const char msg_not_set[] __asm__("s_082a2dc8");

void *memset(void *p, int c, unsigned n);
void AoLog(int level, const char *fmt, ...);
int ionotify(int fd, int action, int flags, const void *ev);
int MsgReceivePulse(int chid, void *pulse, int bytes, void *info);
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
int *__get_errno_ptr(void);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");
void wms_notify(struct wms *h, int ev, int a, int b) __asm__("FUN_08088dc0");
int wms_get_params(void *graph, int *params) __asm__("FUN_080959e0");
void a2dp_flush_request(void *c, int reason);
void a2dp_phone_plays(void);
void a2dp_position_jump(void);
void a2dp_status_wake(void);
void wms_rate_wake(void);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

struct timespec {
    long tv_sec;
    long tv_nsec;
};

int clock_gettime(int clock, struct timespec *ts);

static long mono_ms(void)
{
    struct timespec ts;

    if (clock_gettime(2, &ts) != 0)
        return -1;
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000 + 1;
}

static void pause_apply(struct wms *h)
{
    long t;
    char line[64];

    if (!h->priv->pause_due || ((t = mono_ms()) != -1 && t < h->priv->pause_due))
        return;
    h->priv->pause_due = 0;
    pthread_mutex_lock(&h->priv->mutex);
    if (h->priv->media == 2 || h->priv->media == 3)
        h->priv->flags = 64;
    pthread_mutex_unlock(&h->priv->mutex);
    a2dp_status_wake();
    iom_dbg_line(line, sprintf(line, "phone pause applied flags=%x\n", h->priv->flags));
}

static void position(struct wms *h)
{
    int tp[2];
    char line[64];
    int r;
    int had;
    int old;

    pthread_mutex_lock(&h->priv->mutex);
    had = h->priv->dur > 0;
    old = h->priv->media == 1 ? h->priv->base + mono_ms() : h->priv->pos;
    r = wms_dcmd(h->priv, 0x4008056e, tp, 8);
    if (r == 0) {
        h->priv->pos = tp[0];
        h->priv->dur = tp[1];
        h->priv->base = tp[0] - mono_ms();
    } else
        h->priv->dur = 0;
    pthread_mutex_unlock(&h->priv->mutex);
    if (r == 0) {
        if (had && tp[0] >= 0 && (tp[0] + 1000 < old || (tp[0] == 0 && old > 0)))
            a2dp_position_jump();
        iom_dbg_line(line, sprintf(line, "pos event %d %d\n", tp[0], tp[1]));
    } else
        iom_dbg_line(line, sprintf(line, "pos event r=%d\n", r));
}

void wms_media_set(struct wms *h, int media)
{
    if (media == 1 && h->priv->media != 1)
        h->priv->base = h->priv->pos - mono_ms();
    else if (media != 1 && h->priv->media == 1)
        h->priv->pos = h->priv->base + mono_ms();
    h->priv->media = media;
}

int a2dp_phone_time(void *filter, long long *pos, long long *dur)
{
    struct wms *h = filter;
    int p;
    int d;

    if (!h || !h->priv)
        return -1;
    d = h->priv->dur;
    p = h->priv->media == 1 ? h->priv->base + mono_ms() : h->priv->pos;
    if (d <= 0 || p < 0)
        return -1;
    *pos = p < d ? p : d;
    *dur = d;
    return 0;
}

void *wms_poller(struct wms *h) __asm__("FUN_0808a020");

void *wms_poller(struct wms *h)
{
    struct wms_sigevent ev;
    struct wms_pulse pulse;
    unsigned long long ns;
    unsigned state = 0;
    int armed = 0;
    int conn;
    int media;
    int batt;
    int sys;
    int r;
    int old;
    char line[128];

    iom_dbg_line(line, sprintf(line, "player poller: event-driven on %.64s\n", h->priv->path));
    for (;;) {
        pause_apply(h);
        if (h->priv->quit != 0)
            goto exit;
        if (!armed) {
            memset(&ev, 0, sizeof(ev));
            ev.sigev_notify = 4;
            ev.sigev_coid = h->priv->coid;
            ev.sigev_code = 1;
            ev.sigev_priority = -1;
            r = ionotify(h->priv->fd, 3, 0x40000000, &ev);
            if (r == -1) {
                r = *__get_errno_ptr();
                AoLog(2, msg_select, h->priv->path, r);
                if (r == 9) {
                    iom_dbg_line(line, sprintf(line, "player poller: device gone, thread ends\n"));
                    AoLog(2, msg_thread_exit);
                    goto exit;
                }
                if (h->priv->quit != 0)
                    goto exit;
                ns = 100000000ULL;
                TimerTimeout(2, 0x20, 0, &ns, 0);
                MsgReceivePulse(h->priv->chid, &pulse, sizeof(pulse), 0);
                continue;
            }
            if (!(r & 0x40000000)) {
                armed = 1;
                continue;
            }
        } else {
            if (h->priv->pause_due) {
                long t = mono_ms();
                long rem = t == -1 ? 0 : h->priv->pause_due - t;
                if (rem <= 0)
                    continue;
                ns = (unsigned long long)rem * 1000000ULL;
                TimerTimeout(2, 0x20, 0, &ns, 0);
            }
            r = MsgReceivePulse(h->priv->chid, &pulse, sizeof(pulse), 0);
            if (r == -1) {
                r = *__get_errno_ptr();
                if (r == 260 || r == 4)
                    continue;
                AoLog(2, msg_select, h->priv->path, r);
                if (h->priv->quit != 0)
                    goto exit;
                continue;
            }
            if (h->priv->quit != 0 || pulse.code == 2)
                goto exit;
            if (pulse.code == -35 && pulse.value == h->priv->fd) {
                iom_dbg_line(line, sprintf(line, "player poller: device gone, thread ends\n"));
                AoLog(2, msg_thread_exit);
                goto exit;
            }
            if (pulse.code != 1)
                continue;
            armed = 0;
        }
        state = 0;
        pthread_mutex_lock(&h->priv->mutex);
        if (wms_dcmd(h->priv, 0x400405c8, &state, 4) != 0) {
            AoLog(2, msg_thread_exit);
            pthread_mutex_unlock(&h->priv->mutex);
            goto exit;
        }
        pthread_mutex_unlock(&h->priv->mutex);
        if (state == 0)
            continue;
        if (state & 4) {
            AoLog(2, msg_stream);
            iom_dbg_line(line, sprintf(line, "stream event\n"));
        }
        if (state & 32)
            AoLog(2, msg_position);
        if (state & (16 | 32))
            position(h);
        if (state & 8)
            AoLog(2, msg_command);
        if (state & 16) {
            AoLog(2, msg_track);
            wms_notify(h, 4, 0, 0);
            a2dp_flush_request(0, 10);
        }
        if (state & 256)
            a2dp_flush_request(0, 3);
        if (state & 512)
            a2dp_flush_request(0, 7);
        if (state & 1) {
            AoLog(2, msg_connect);
            pthread_mutex_lock(&h->priv->mutex);
            if (wms_dcmd(h->priv, 0x4004051e, &conn, 4) != 0) {
                AoLog(2, msg_thread_exit);
                pthread_mutex_unlock(&h->priv->mutex);
                goto exit;
            }
            h->priv->connected = conn;
            pthread_mutex_unlock(&h->priv->mutex);
        }
        if (state & 2) {
            AoLog(2, msg_media);
            pthread_mutex_lock(&h->priv->mutex);
            if (wms_dcmd(h->priv, 0x4004051f, &media, 4) != 0) {
                AoLog(2, msg_thread_exit);
                pthread_mutex_unlock(&h->priv->mutex);
                goto exit;
            }
            wms_media_set(h, media);
            old = h->priv->flags;
            if (media == 1) {
                h->priv->pause_due = 0;
                h->priv->flags = 0x100;
            } else if ((media == 2 || media == 3) && !h->priv->pause_due && h->priv->flags != 64) {
                h->priv->pause_due = mono_ms();
                h->priv->pause_due = h->priv->pause_due == -1 ? 1 : h->priv->pause_due + 1500;
            }
            pthread_mutex_unlock(&h->priv->mutex);
            if (media == 1) {
                a2dp_phone_plays();
                a2dp_status_wake();
            }
            iom_dbg_line(line, sprintf(line, "phone state=%d flags=%x->%x\n", media, old, h->priv->flags));
        }
        if (state & (1 | 2 | 4))
            wms_rate_wake();
        if (state & 64) {
            AoLog(2, msg_battery);
            pthread_mutex_lock(&h->priv->mutex);
            if (wms_dcmd(h->priv, 0x4004057a, &batt, 4) == 0)
                h->priv->battery = batt;
            else
                AoLog(2, msg_battery_err);
            pthread_mutex_unlock(&h->priv->mutex);
        }
        if (state & 128) {
            AoLog(2, msg_system);
            pthread_mutex_lock(&h->priv->mutex);
            if (wms_dcmd(h->priv, 0x4004057b, &sys, 4) == 0)
                h->priv->system = sys;
            else {
                AoLog(2, msg_thread_exit);
                pthread_mutex_unlock(&h->priv->mutex);
                goto exit;
            }
            pthread_mutex_unlock(&h->priv->mutex);
        }
        r = wms_get_params(h->graph, &h->priv->params);
        if (r)
            AoLog(2, msg_params, r);
        if (h->priv->quit != 0)
            goto exit;
    }
exit:
    wms_rate_wake();
    return 0;
}
