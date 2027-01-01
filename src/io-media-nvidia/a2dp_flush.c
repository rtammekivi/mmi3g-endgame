#include "../io-media-generic/phone_move.h"

struct timespec {
    long tv_sec;
    long tv_nsec;
};

struct a2dp_graph {
    char pad[20];
    void *audio;
};

struct a2dp {
    char pad0[0x10];
    void *filter;
    char stop_mutex[0x18];
    char bt_mutex[8];
    char cond[0x1c];
    int state;
    char pad1[0x70 - 0x54];
    struct a2dp_graph *graph;
    char pad2[0x90 - 0x74];
    int speed;
};

enum { NEXT = 1, PREV, DEVICE, FF, REW, SCANEND, SEEK, PHONE, PAUSE, TRACK };
enum { SKIPPING = 1, PAUSED };
enum { PCM = 31, AAC };
enum { CUSHION_MS = 120, SKIP_MS = 600, SEEK_MS = 250, IDLE_MS = 1000, QUIET_RUN = 3 };
enum { AAC_BLOCK_MS = 21, SBC_BYTES_PER_MS = 41 };

int sprintf(char *s, const char *fmt, ...);
int clock_gettime(int clock, struct timespec *ts);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_signal(void *c);
int pthread_cond_broadcast(void *c);
int pthread_cond_wait(void *c, void *m);
int TimerTimeout(int id, int flags, const void *notify, const unsigned long long *ntime, unsigned long long *otime);
void iom_dbg_line(const char *line, int len);
int nv_bt_aac_silent(const unsigned char *p, unsigned n);
int nv_file_audio_flush(void *audio);
int nv_file_audio_resume(void *audio);

static struct {
    struct a2dp *ctx;
    volatile int req;
    volatile unsigned gen;
    long req_ms;
    int discard;
    long discard_ms;
    int dropped_ms;
    int limit_ms;
    int codec;
    long sound_ms;
    int paused;
    int discard_bytes;
    int detect;
    const char *signal;
    int heard;
    unsigned small_len;
    unsigned char small[24];
    int quiet;
    long quiet_ms;
    int quiet_bytes;
    int quiet_run;
    int cushion;
    unsigned cushion_abort;
    int primed;
    long begin_ms;
    int rd_bytes;
    int rd_bufs;
    int tx_bytes;
    int tx_bufs;
    long rd_ms;
    long iv;
    long key_ms;
    int scan;
} fl;

static struct {
    int count;
    unsigned owner;
} fl_lock __attribute__((section(".newdata"))) = { 0x80000000, 0xffffffff };

static struct {
    int count;
    unsigned owner;
} rate_cond __attribute__((section(".newdata"))) = { -5, 0xffffffff };

static struct {
    int count;
    unsigned owner;
} cushion_cond __attribute__((section(".newdata"))) = { -5, 0xffffffff };

static unsigned rate_gen;

static long now_ms(void)
{
    struct timespec ts;
    clock_gettime(2, &ts);
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static const char *reason_name(int reason)
{
    switch (reason) {
    case NEXT:
        return "next";
    case PREV:
        return "prev";
    case DEVICE:
        return "device";
    case FF:
        return "ff";
    case REW:
        return "rew";
    case SCANEND:
        return "scanend";
    case SEEK:
        return "seek";
    case PHONE:
        return "phone";
    case PAUSE:
        return "pause";
    }
    return "?";
}

static void discard_end(const char *why)
{
    char line[96];
    int was = fl.discard;

    if (!was)
        return;
    fl.discard = 0;
    fl.quiet = 0;
    iom_dbg_line(line, sprintf(line, "discard end %s: %s, %d bytes in %ldms\n", was == PAUSED ? "pause" : "skip", why,
                               fl.discard_bytes, now_ms() - fl.discard_ms));
}

static void skip_signal(const char *why)
{
    char line[112];

    pthread_mutex_lock(&fl_lock);
    if (fl.discard == SKIPPING && !fl.detect) {
        discard_end(why);
    } else if (fl.discard == SKIPPING && !fl.signal) {
        fl.signal = why;
        iom_dbg_line(line, sprintf(line, "skip signal: %s after %ldms, %d bytes; discarding to the silence\n", why,
                                   now_ms() - fl.discard_ms, fl.discard_bytes));
    }
    pthread_mutex_unlock(&fl_lock);
}

static void small_log(void)
{
    char line[96];
    char *o = line;
    unsigned i, n = fl.small_len < sizeof fl.small ? fl.small_len : sizeof fl.small;

    o += sprintf(o, "smallest block %u:", fl.small_len);
    for (i = 0; i < n; i++)
        o += sprintf(o, "%02x", fl.small[i]);
    *o++ = '\n';
    iom_dbg_line(line, o - line);
}

static void wake(struct a2dp *c)
{
    if (c && pthread_mutex_lock(c->bt_mutex) == 0) {
        pthread_cond_signal(c->cond);
        pthread_mutex_unlock(c->bt_mutex);
    }
}

void a2dp_flush_request(struct a2dp *c, int reason);

static int block_ms(unsigned len, int codec)
{
    return codec == AAC ? AAC_BLOCK_MS : len / SBC_BYTES_PER_MS;
}

static int discard_block(const unsigned char *data, unsigned len, int codec, int silent, long t)
{
    unsigned i;

    fl.codec = codec;
    fl.detect = silent >= 0;
    if (silent <= 0)
        fl.sound_ms = t;
    if (fl.discard == SKIPPING) {
        if (codec == PCM)
            discard_end("the source plays through");
        else if (silent == 0)
            fl.heard = 1;
        else if (silent > 0 && (fl.signal || fl.heard))
            discard_end(fl.signal ? "silence between the tracks" : "silence before the device's signal");
    }
    if (fl.discard == SKIPPING && fl.dropped_ms >= fl.limit_ms) {
        if (fl.detect)
            small_log();
        discard_end(!fl.detect ? "backstop, the device reported no new track"
                    : fl.signal  ? "backstop, no silence after the device's signal"
                                 : "backstop, no silence and no signal");
    }
    if (!fl.discard)
        return 0;
    if (fl.discard == SKIPPING && (!fl.small_len || len < fl.small_len)) {
        fl.small_len = len;
        for (i = 0; i < len && i < sizeof fl.small; i++)
            fl.small[i] = data[i];
    }
    fl.discard_bytes += len;
    fl.dropped_ms += block_ms(len, codec);
    fl.rd_ms = t;
    return 1;
}

void a2dp_read_begin(void)
{
    fl.begin_ms = now_ms();
}

int a2dp_count_rd(const unsigned char *data, unsigned len, int codec)
{
    char line[96];
    long t = now_ms();
    long wait = t - fl.begin_ms;
    long held = fl.rd_ms ? fl.begin_ms - fl.rd_ms : 0;
    int dry = fl.primed && wait > 500;
    int silent = codec == AAC ? nv_bt_aac_silent(data, len) : -1;
    int discarded;

    if (wait < 1000)
        fl.iv = (3 * fl.iv + wait) / 4;
    if (held > 200)
        iom_dbg_line(line, sprintf(line, "reader held %ldms by the decoder before %u bytes\n", held, len));
    pthread_mutex_lock(&fl_lock);
    discarded = discard_block(data, len, codec, silent, t);
    pthread_mutex_unlock(&fl_lock);
    if (discarded)
        return 1;
    if (fl.quiet) {
        fl.quiet_run = silent > 0 ? fl.quiet_run + 1 : 0;
        if (fl.quiet_run >= QUIET_RUN) {
            fl.quiet = 0;
            iom_dbg_line(line, sprintf(line, "phone quiet: silence %ldms after the phone's pause, %d bytes passed\n",
                                       t - fl.quiet_ms, fl.quiet_bytes));
            a2dp_flush_request(0, PHONE);
        } else
            fl.quiet_bytes += len;
    }
    if (dry || fl.cushion) {
        unsigned abort_gen;
        long end;
        int aborted;

        iom_dbg_line(line, sprintf(line, "cushion %dms before %u bytes, %s\n", CUSHION_MS, len,
                                   fl.cushion ? "after a flush" : "the source was dry"));
        pthread_mutex_lock(&fl_lock);
        fl.cushion = 0;
        abort_gen = fl.cushion_abort;
        end = now_ms() + CUSHION_MS;
        while (fl.cushion_abort == abort_gen && !fl.discard) {
            long rem = end - now_ms();
            unsigned long long ns;

            if (rem <= 0)
                break;
            ns = (unsigned long long)rem * 1000000ULL;
            TimerTimeout(2, 0x4000, 0, &ns, 0);
            if (pthread_cond_wait(&cushion_cond, &fl_lock) == 260)
                break;
        }
        aborted = fl.cushion_abort != abort_gen || fl.discard != 0;
        pthread_mutex_unlock(&fl_lock);
        if (aborted) {
            iom_dbg_line(line, sprintf(line, "cushion aborted, %u bytes dropped\n", len));
            fl.rd_ms = now_ms();
            return 1;
        }
    }
    fl.primed = 1;
    fl.rd_ms = now_ms();
    fl.rd_bytes += len;
    fl.rd_bufs++;
    return 0;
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

void a2dp_flush_request(struct a2dp *c, int reason)
{
    char line[96];
    int seek;

    if (reason == TRACK) {
        skip_signal("the device reports the new track");
        return;
    }
    pthread_mutex_lock(&fl_lock);
    if ((reason == PHONE && (fl.req || fl.discard)) || (fl.codec == PCM && reason != PAUSE)) {
        pthread_mutex_unlock(&fl_lock);
        return;
    }
    seek = fl.codec == AAC && fl.detect && fl.discard != PAUSED &&
           (reason == SEEK || reason == FF || reason == REW || reason == SCANEND);
    if (reason != DEVICE && reason != SEEK && reason != PHONE) {
        fl.key_ms = now_ms();
        fl.scan = reason == FF || reason == REW;
    }
    if (reason == NEXT || reason == PREV || reason == DEVICE || reason == PAUSE || seek) {
        discard_end("superseded");
        fl.quiet = 0;
        fl.discard_bytes = 0;
        fl.dropped_ms = 0;
        fl.signal = seek ? reason_name(reason) : 0;
        fl.limit_ms = seek ? SEEK_MS : SKIP_MS;
        fl.heard = 0;
        fl.small_len = 0;
        fl.discard_ms = now_ms();
        if (reason == PAUSE) {
            fl.paused = 1;
            fl.discard = PAUSED;
        } else if (fl.discard_ms - fl.sound_ms < IDLE_MS) {
            fl.discard = SKIPPING;
        }
    }
    if (!c)
        c = fl.ctx;
    fl.req_ms = now_ms();
    fl.req = reason;
    fl.gen++;
    fl.cushion_abort++;
    pthread_cond_broadcast(&cushion_cond);
    wake(c);
    pthread_mutex_unlock(&fl_lock);
    iom_dbg_line(line, sprintf(line, "flush req reason=%s graph=%d q=%d/%d discard=%d\n", reason_name(reason), c != 0,
                               fl.rd_bytes - fl.tx_bytes, fl.rd_bufs - fl.tx_bufs, fl.discard));
}

int a2dp_flush_pending(void)
{
    return fl.req != 0;
}

unsigned a2dp_status_begin(struct a2dp *c)
{
    unsigned gen;

    pthread_mutex_lock(&fl_lock);
    if (fl.ctx != c) {
        fl.ctx = c;
        fl.req = 0;
    }
    gen = fl.gen;
    pthread_mutex_unlock(&fl_lock);
    return gen;
}

unsigned a2dp_status_gen(void)
{
    return fl.gen;
}

void a2dp_status_wake(void)
{
    pthread_mutex_lock(&fl_lock);
    fl.gen++;
    wake(fl.ctx);
    pthread_mutex_unlock(&fl_lock);
}

long a2dp_mono_ms(void)
{
    return now_ms();
}

unsigned wms_rate_gen(void)
{
    unsigned gen;

    pthread_mutex_lock(&fl_lock);
    gen = rate_gen;
    pthread_mutex_unlock(&fl_lock);
    return gen;
}

void wms_rate_wake(void)
{
    pthread_mutex_lock(&fl_lock);
    rate_gen++;
    pthread_cond_broadcast(&rate_cond);
    pthread_mutex_unlock(&fl_lock);
}

int wms_rate_wait(unsigned gen, long deadline_ms)
{
    unsigned long long ns;
    long rem;
    int r = 0;

    pthread_mutex_lock(&fl_lock);
    while (rate_gen == gen) {
        rem = deadline_ms - now_ms();
        if (rem <= 0) {
            r = 260;
            break;
        }
        ns = (unsigned long long)rem * 1000000ULL;
        TimerTimeout(2, 0x4000, 0, &ns, 0);
        r = pthread_cond_wait(&rate_cond, &fl_lock);
        if (r == 260)
            break;
    }
    pthread_mutex_unlock(&fl_lock);
    return r;
}

void a2dp_prepare_log(int rate, long ms, int waits)
{
    char line[80];

    iom_dbg_line(line, sprintf(line, "prepare rate=%d after %ldms (%d wakes)\n", rate, ms, waits));
}

void a2dp_play_request(void)
{
    pthread_mutex_lock(&fl_lock);
    fl.quiet = 0;
    if (fl.paused)
        discard_end("play");
    fl.paused = 0;
    pthread_mutex_unlock(&fl_lock);
}

void a2dp_phone_plays(void)
{
    pthread_mutex_lock(&fl_lock);
    fl.quiet = 0;
    if (fl.paused)
        discard_end("the device plays");
    fl.paused = 0;
    pthread_mutex_unlock(&fl_lock);
    a2dp_flush_request(0, TRACK);
}

void a2dp_phone_pauses(void)
{
    pthread_mutex_lock(&fl_lock);
    if (!fl.discard && !fl.quiet) {
        fl.quiet_bytes = 0;
        fl.quiet_run = 0;
        fl.quiet_ms = now_ms();
        fl.quiet = 1;
    }
    pthread_mutex_unlock(&fl_lock);
}

void a2dp_position_jump(void)
{
    skip_signal("the device jumped back");
}

void a2dp_phone_moved(int from, int to, int dur)
{
    char line[96];
    int move = phone_move(from, to, dur);

    if (move == PHONE_SAME || !fl.ctx || !fl.primed || fl.scan || (fl.key_ms && now_ms() - fl.key_ms < PHONE_KEY_MS))
        return;
    iom_dbg_line(line, sprintf(line, "phone %s: %d -> %d of %d\n", move == PHONE_SKIP ? "skip" : "seek", from, to, dur));
    a2dp_flush_request(0, move == PHONE_SKIP ? DEVICE : SEEK);
}

void a2dp_cushion_abort(void)
{
    pthread_mutex_lock(&fl_lock);
    fl.cushion_abort++;
    pthread_cond_broadcast(&cushion_cond);
    pthread_mutex_unlock(&fl_lock);
}

void a2dp_flush_run(struct a2dp *c)
{
    char line[128];
    int reason;
    int q;
    int n;
    int r;
    long t0;

    pthread_mutex_lock(&fl_lock);
    if (fl.ctx != c) {
        fl.ctx = c;
        fl.req = 0;
    }
    reason = fl.req;
    fl.req = 0;
    pthread_mutex_unlock(&fl_lock);
    if (!reason)
        return;
    if (pthread_mutex_lock(c->stop_mutex) != 0)
        return;
    if ((c->state != 4 && (reason != PAUSE || c->state != 2)) || !c->graph || !c->graph->audio) {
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
        nv_file_audio_resume(c->graph->audio);
        fl.cushion = 1;
        fl.rd_ms = 0;
    }
    fl.tx_bytes = fl.rd_bytes;
    fl.tx_bufs = fl.rd_bufs;
    iom_dbg_line(line, sprintf(line, "flush reason=%s dropped=%d bufs=%d r=%d wait=%ldms took=%ldms\n",
                               reason_name(reason), q, n, r, t0 - fl.req_ms, now_ms() - t0));
    pthread_mutex_unlock(c->stop_mutex);
}

void a2dp_flush_end(struct a2dp *c)
{
    pthread_mutex_lock(&fl_lock);
    if (fl.ctx == c) {
        fl.ctx = 0;
        fl.req = 0;
        fl.rd_ms = 0;
        fl.codec = 0;
        fl.sound_ms = 0;
        fl.paused = 0;
        fl.discard = 0;
        fl.quiet = 0;
        fl.cushion = 0;
        fl.cushion_abort++;
        fl.primed = 0;
        pthread_cond_broadcast(&cushion_cond);
    }
    pthread_mutex_unlock(&fl_lock);
}
