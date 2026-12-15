struct timespec {
    long tv_sec;
    long tv_nsec;
};

struct a2dp_graph {
    char pad[20];
    void *audio;
};

struct wms_filter {
    int type;
    char pad[12];
    void *dev;
};

struct a2dp {
    char pad0[0x10];
    struct wms_filter *filter;
    char stop_mutex[0x18];
    char bt_mutex[8];
    char cond[0x1c];
    int state;
    char pad1[0x70 - 0x54];
    struct a2dp_graph *graph;
    char pad2[0x90 - 0x74];
    int speed;
};

int sprintf(char *s, const char *fmt, ...);
int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);
int clock_gettime(int clock, struct timespec *ts);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_signal(void *c);
void iom_dbg_line(const char *line, int len);
int nv_file_audio_flush(void *audio);
int nv_file_audio_resume(void *audio);
int nv_file_audio_run(void *audio, int run);
int nv_file_audio_restart(void *audio);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

int a2dp_feed = 0;

static struct {
    void *audio;
    int stopped;
    int told;
    int flush;
    struct a2dp *ctx;
} feed;

static struct {
    struct a2dp *ctx;
    int req;
    long req_ms;
    int rd_bytes;
    int rd_bufs;
    int tx_bytes;
    int tx_bufs;
    long rd_ms;
    long iv;
    int gap;
    int hold;
    long hold_ms;
    long drop_ms;
    int drop_len;
    int drop_reason;
    int drop_bytes;
} fl;

static long now_ms(void)
{
    struct timespec ts;
    clock_gettime(0, &ts);
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static const char *reason_name(int reason)
{
    switch (reason) {
    case 1:
        return "next";
    case 2:
        return "prev";
    case 3:
        return "trackchg";
    case 4:
        return "ff";
    case 5:
        return "rew";
    case 6:
        return "scanend";
    case 7:
        return "seek";
    case 8:
        return "gap";
    case 9:
        return "pause";
    }
    return "?";
}

static int drop_window(void)
{
    char b[8];
    int fd = open("/fs/tmpfs/a2dp_drop", 0);
    int n, i, v = 0;

    if (fd < 0)
        return 600;
    n = read(fd, b, sizeof b);
    close(fd);
    for (i = 0; i < n && b[i] >= '0' && b[i] <= '9'; i++)
        v = v * 10 + b[i] - '0';
    return v > 3000 ? 3000 : v;
}

static void drop_end(long t)
{
    char line[64];

    iom_dbg_line(line, sprintf(line, "flush drop end bytes=%d after=%ldms\n", fl.drop_bytes, t - fl.drop_ms));
    fl.drop_ms = 0;
}

int a2dp_count_rd(unsigned len)
{
    long t = now_ms();
    long d = t - fl.rd_ms;

    if (fl.rd_ms && d < 1000)
        fl.iv = (3 * fl.iv + d) / 4;
    fl.rd_ms = t;
    fl.gap = 0;
    if (fl.drop_ms) {
        if (t - fl.drop_ms < fl.drop_len) {
            fl.drop_bytes += len;
            return 1;
        }
        drop_end(t);
    }
    if (fl.hold && !fl.hold_ms)
        fl.hold_ms = t;
    fl.rd_bytes += len;
    fl.rd_bufs++;
    return 0;
}

void a2dp_play_request(void)
{
    if (fl.drop_ms && fl.drop_reason == 9)
        drop_end(now_ms());
}

void a2dp_count_tx(unsigned len)
{
    fl.tx_bytes += len;
    fl.tx_bufs++;
}

int a2dp_queued(void)
{
    return fl.rd_bytes - fl.tx_bytes;
}

static void feed_tell(struct a2dp *c, int run)
{
    struct wms_filter *f = c->filter;
    char line[48];

    if (feed.told == !run)
        return;
    if (!f || !f->dev || wms_dcmd(f->dev, 0x80040531, &run, 4) != 0)
        return;
    feed.told = !run;
    iom_dbg_line(line, sprintf(line, "feed clock %d\n", run));
}

static void feed_note(struct a2dp *c, int what)
{
    struct wms_filter *f = c->filter;

    if (f && f->dev)
        wms_dcmd(f->dev, 0x80040531, &what, 4);
}

static void feed_flush(struct a2dp *c, void *audio)
{
    char line[80];
    long t0 = now_ms();
    int seek;
    int live = -1;

    feed_note(c, 3);
    seek = nv_file_audio_restart(audio);
    if (seek != 0 && (live = nv_file_audio_flush(audio)) == 0)
        nv_file_audio_resume(audio);
    feed_note(c, 2);
    iom_dbg_line(line, sprintf(line, "feed flush seek=%d live=%d took=%ldms\n", seek, live, now_ms() - t0));
}

static void feed_clock(struct a2dp *c)
{
    void *audio;
    int run;

    if (pthread_mutex_lock(c->stop_mutex) != 0)
        return;
    feed.ctx = c;
    audio = c->graph ? c->graph->audio : 0;
    run = c->speed != 0;
    if (audio != feed.audio) {
        feed.audio = audio;
        feed.stopped = 0;
    }
    if (feed.flush) {
        feed.flush = 0;
        if (audio)
            feed_flush(c, audio);
    }
    if (audio && run == feed.stopped && nv_file_audio_run(audio, run) == 0)
        feed.stopped = !run;
    feed_tell(c, !feed.stopped);
    pthread_mutex_unlock(c->stop_mutex);
}

void a2dp_flush_request(struct a2dp *c, int reason)
{
    char line[96];

    if (a2dp_feed) {
        if (reason == 3) {
            feed.flush = 1;
            c = feed.ctx;
            if (c && pthread_mutex_lock(c->bt_mutex) == 0) {
                pthread_cond_signal(c->cond);
                pthread_mutex_unlock(c->bt_mutex);
            }
        }
        return;
    }
    fl.req_ms = now_ms();
    fl.req = reason;
    if (!c)
        c = fl.ctx;
    if (reason == 1 || reason == 2 || reason == 9) {
        fl.drop_len = drop_window();
        fl.drop_reason = reason;
        fl.drop_bytes = 0;
        fl.drop_ms = fl.drop_len ? fl.req_ms : 0;
    }
    iom_dbg_line(line, sprintf(line, "flush req reason=%s graph=%d q=%d/%d drop=%d\n", reason_name(reason), c != 0,
                               fl.rd_bytes - fl.tx_bytes, fl.rd_bufs - fl.tx_bufs, fl.drop_ms ? fl.drop_len : 0));
    if (c && pthread_mutex_lock(c->bt_mutex) == 0) {
        pthread_cond_signal(c->cond);
        pthread_mutex_unlock(c->bt_mutex);
    }
}

static void a2dp_hold_end(struct a2dp *c)
{
    char line[64];
    int r;

    if (pthread_mutex_lock(c->stop_mutex) != 0)
        return;
    r = c->graph && c->graph->audio ? nv_file_audio_resume(c->graph->audio) : -1;
    fl.hold = 0;
    iom_dbg_line(line, sprintf(line, "flush resume r=%d held=%ldms\n", r, now_ms() - fl.hold_ms));
    pthread_mutex_unlock(c->stop_mutex);
}

void a2dp_flush_run(struct a2dp *c)
{
    char line[128];
    int reason;
    int q;
    int n;
    int r;
    long t0;

    if (a2dp_feed) {
        feed_clock(c);
        return;
    }
    if (fl.ctx != c) {
        fl.ctx = c;
        fl.req = 0;
        fl.rd_ms = 0;
        fl.gap = 0;
        fl.hold = 0;
        fl.drop_ms = 0;
        return;
    }
    reason = fl.req;
    if (!reason && !fl.gap && fl.rd_ms && now_ms() - fl.rd_ms > 2 * fl.iv + 150) {
        reason = 8;
        fl.gap = 1;
        fl.req_ms = fl.rd_ms;
    }
    if (!reason) {
        if (fl.hold && fl.hold_ms && now_ms() - fl.hold_ms >= 250)
            a2dp_hold_end(c);
        return;
    }
    fl.req = 0;
    if (pthread_mutex_lock(c->stop_mutex) != 0)
        return;
    if ((c->state != 4 && ((reason != 8 && reason != 9) || c->state != 2)) || !c->graph || !c->graph->audio) {
        iom_dbg_line(line, sprintf(line, "flush skip reason=%s state=%d audio=%d\n", reason_name(reason), c->state,
                                   c->graph && c->graph->audio));
        pthread_mutex_unlock(c->stop_mutex);
        return;
    }
    q = fl.rd_bytes - fl.tx_bytes;
    n = fl.rd_bufs - fl.tx_bufs;
    t0 = now_ms();
    r = nv_file_audio_flush(c->graph->audio);
    if (r == 0) {
        fl.hold = 1;
        fl.hold_ms = 0;
    }
    fl.tx_bytes = fl.rd_bytes;
    fl.tx_bufs = fl.rd_bufs;
    iom_dbg_line(line, sprintf(line, "flush reason=%s dropped=%d bufs=%d r=%d wait=%ldms took=%ldms\n",
                               reason_name(reason), q, n, r, t0 - fl.req_ms, now_ms() - t0));
    pthread_mutex_unlock(c->stop_mutex);
}

void a2dp_flush_end(struct a2dp *c)
{
    feed.audio = 0;
    feed.stopped = 0;
    feed.told = 0;
    feed.flush = 0;
    feed.ctx = 0;
    if (fl.ctx == c) {
        fl.ctx = 0;
        fl.req = 0;
        fl.rd_ms = 0;
        fl.gap = 0;
        fl.hold = 0;
        fl.drop_ms = 0;
    }
}
