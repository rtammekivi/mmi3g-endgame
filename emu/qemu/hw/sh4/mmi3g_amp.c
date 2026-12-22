/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/bswap.h"
#include "qemu/audio.h"
#include "qapi/error.h"
#include "mmi3g_most.h"

#define RATE 44100
#define TICK_NS 10000000
#define FIFO_FRAMES (RATE * 4)
#define PREBUF_FRAMES (RATE / 20)
#define SINKS 8
#define VOL_MAX 63
#define VOL_DEFAULT 16
#define PAN_MAX 7
#define BASS_HZ 100
#define TREBLE_HZ 10000
#define LIVE_FRAMES (RATE / 2)
#define HEADER_EVERY (RATE / 4)

typedef struct {
    FILE *f;
    uint32_t bytes;
    uint32_t since;
} Wav;

typedef struct {
    double b0, b1, b2, a1, a2;
} Biquad;

typedef struct {
    double x1, x2, y1, y2;
} BiquadState;

typedef struct {
    bool on, mute, started;
    int16_t *fifo;
    unsigned rd, n;
    double vol, target, step, g, g_vol;
    int8_t g_gain;
    int8_t gain, level, balance, fader;
    BiquadState eq[2][2];
    Wav wav;
} Sink;

struct MMI3GAmp {
    Sink sink[SINKS + 1];
    int8_t bass, treble;
    Biquad eq[2];
    char *dir;
    unsigned seq;
    Wav out;
    QEMUTimer *timer;
    int64_t t0;
    uint64_t done;
    AudioBackend *be;
    SWVoiceOut *voice;
    int16_t *live;
    unsigned live_rd, live_n;
    bool live_tried;
};

static void wav_header(Wav *w)
{
    uint8_t h[44];

    memcpy(h, "RIFF", 4);
    stl_le_p(h + 4, 36 + w->bytes);
    memcpy(h + 8, "WAVEfmt ", 8);
    stl_le_p(h + 16, 16);
    stw_le_p(h + 20, 1);
    stw_le_p(h + 22, 2);
    stl_le_p(h + 24, RATE);
    stl_le_p(h + 28, RATE * 4);
    stw_le_p(h + 32, 4);
    stw_le_p(h + 34, 16);
    memcpy(h + 36, "data", 4);
    stl_le_p(h + 40, w->bytes);
    fseek(w->f, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), w->f);
    fseek(w->f, 0, SEEK_END);
    fflush(w->f);
}

static void wav_open(MMI3GAmp *a, Wav *w, const char *name)
{
    g_autofree char *path = NULL;

    if (!a->dir) {
        return;
    }
    path = g_strdup_printf("%s/%s-%03u.wav", a->dir, name, a->seq++);
    w->f = fopen(path, "wb");
    w->bytes = w->since = 0;
    if (w->f) {
        wav_header(w);
    }
}

static void wav_write(Wav *w, const int16_t *st, unsigned frames)
{
    uint8_t b[4 * RATE / 100 + 4];

    if (!w->f) {
        return;
    }
    for (unsigned i = 0; i < frames * 2; i++) {
        stw_le_p(b + 2 * i, st[i]);
    }
    fwrite(b, 1, frames * 4, w->f);
    w->bytes += frames * 4;
    w->since += frames;
    if (w->since >= HEADER_EVERY) {
        w->since = 0;
        wav_header(w);
    }
}

static void wav_close(Wav *w)
{
    if (w->f) {
        wav_header(w);
        fclose(w->f);
        w->f = NULL;
    }
}

static void shelf(Biquad *q, bool high, double f0, double db)
{
    double A = pow(10, db / 40), w0 = 2 * M_PI * f0 / RATE;
    double c = cos(w0), alpha = sin(w0) / 2 * M_SQRT2;
    double sa = 2 * sqrt(A) * alpha, s = high ? -1 : 1;
    double a0 = (A + 1) + s * (A - 1) * c + sa;

    q->b0 = A * ((A + 1) - s * (A - 1) * c + sa) / a0;
    q->b1 = s * 2 * A * ((A - 1) - s * (A + 1) * c) / a0;
    q->b2 = A * ((A + 1) - s * (A - 1) * c - sa) / a0;
    q->a1 = -s * 2 * ((A - 1) + s * (A + 1) * c) / a0;
    q->a2 = ((A + 1) + s * (A - 1) * c - sa) / a0;
}

static double biquad(const Biquad *q, BiquadState *z, double x)
{
    double y = q->b0 * x + q->b1 * z->x1 + q->b2 * z->x2 - q->a1 * z->y1 -
               q->a2 * z->y2;

    z->x2 = z->x1;
    z->x1 = x;
    z->y2 = z->y1;
    z->y1 = y;
    return y;
}

static void live_cb(void *opaque, int avail)
{
    MMI3GAmp *a = opaque;

    while (avail >= 4 && a->live_n) {
        unsigned n = MIN(MIN(a->live_n, LIVE_FRAMES - a->live_rd), avail / 4);
        size_t w = audio_be_write(a->be, a->voice, a->live + 2 * a->live_rd,
                                  n * 4);

        if (!w) {
            break;
        }
        n = w / 4;
        a->live_rd = (a->live_rd + n) % LIVE_FRAMES;
        a->live_n -= n;
        avail -= w;
    }
}

static void live_open(MMI3GAmp *a)
{
    struct audsettings as = { RATE, 2, AUDIO_FORMAT_S16, 0 };
    Error *err = NULL;

    a->live_tried = true;
    a->be = audio_be_by_name("amp", &err);
    if (!a->be) {
        error_free(err);
        return;
    }
    a->live = g_new0(int16_t, LIVE_FRAMES * 2);
    a->voice = audio_be_open_out(a->be, NULL, "mmi3g-amp", a, live_cb, &as);
    if (a->voice) {
        audio_be_set_active_out(a->be, a->voice, true);
    }
}

static void live_push(MMI3GAmp *a, const int16_t *st, unsigned frames)
{
    for (unsigned i = 0; i < frames; i++) {
        unsigned wr = (a->live_rd + a->live_n) % LIVE_FRAMES;

        if (a->live_n == LIVE_FRAMES) {
            a->live_rd = (a->live_rd + 1) % LIVE_FRAMES;
            a->live_n--;
        }
        a->live[2 * wr] = st[2 * i];
        a->live[2 * wr + 1] = st[2 * i + 1];
        a->live_n++;
    }
}

static Sink *sink_get(MMI3GAmp *a, uint8_t nr)
{
    return nr && nr <= SINKS ? &a->sink[nr] : NULL;
}

static double sink_step(Sink *k, double pan[2])
{
    double fader = k->fader > 0 ? 1 - (double)k->fader / PAN_MAX : 1;

    pan[0] = pan[1] = fader;
    pan[k->balance > 0] *= 1 - (double)abs(k->balance) / PAN_MAX;
    if (k->vol != k->target) {
        k->vol = k->vol < k->target ? MIN(k->vol + k->step, k->target)
                                    : MAX(k->vol - k->step, k->target);
    }
    if (k->mute || k->vol <= 0) {
        return 0;
    }
    if (k->vol != k->g_vol || k->gain != k->g_gain) {
        k->g = pow(10, (k->vol - VOL_MAX + k->gain) / 20);
        k->g_vol = k->vol;
        k->g_gain = k->gain;
    }
    return k->g;
}

static bool sink_at_rest(const Sink *k)
{
    for (unsigned c = 0; c < 2; c++) {
        for (unsigned i = 0; i < 2; i++) {
            const BiquadState *z = &k->eq[c][i];

            if (z->x1 || z->x2 || z->y1 || z->y2) {
                return false;
            }
        }
    }
    return true;
}

static void amp_tick(void *opaque)
{
    MMI3GAmp *a = opaque;
    int64_t now = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    uint64_t due = (uint64_t)(now - a->t0) * RATE / NANOSECONDS_PER_SECOND;
    int16_t out[2 * RATE / 100], part[2 * RATE / 100];
    double mix[2 * RATE / 100];

    while (a->done < due) {
        unsigned n = MIN(due - a->done, RATE / 100);

        memset(mix, 0, sizeof(mix));
        for (unsigned nr = 1; nr <= SINKS; nr++) {
            Sink *k = &a->sink[nr];

            if (!k->on) {
                continue;
            }
            if (!k->started && k->n >= PREBUF_FRAMES) {
                k->started = true;
            }
            for (unsigned f = 0; f < n; f++) {
                double pan[2], g;

                if (!(k->started && k->n) && sink_at_rest(k)) {
                    for (; f < n; f++) {
                        sink_step(k, pan);
                        part[2 * f] = part[2 * f + 1] = 0;
                    }
                    k->started = false;
                    break;
                }
                g = sink_step(k, pan);

                for (unsigned c = 0; c < 2; c++) {
                    double x = 0, y;

                    if (k->started && k->n) {
                        x = k->fifo[2 * k->rd + c];
                    }
                    y = biquad(&a->eq[0], &k->eq[c][0], x * g * pan[c]);
                    y = biquad(&a->eq[1], &k->eq[c][1], y);
                    mix[2 * f + c] += y;
                    part[2 * f + c] = lrint(CLAMP(y, -32768, 32767));
                }
                if (k->started && k->n) {
                    k->rd = (k->rd + 1) % FIFO_FRAMES;
                    k->n--;
                } else {
                    k->started = false;
                }
            }
            wav_write(&k->wav, part, n);
        }
        for (unsigned i = 0; i < 2 * n; i++) {
            out[i] = lrint(CLAMP(mix[i], -32768, 32767));
        }
        wav_write(&a->out, out, n);
        if (a->voice) {
            live_push(a, out, n);
        }
        a->done += n;
    }
    timer_mod(a->timer, now + TICK_NS);
}

static void out_start(MMI3GAmp *a)
{
    if (timer_pending(a->timer)) {
        return;
    }
    if (!a->live_tried) {
        live_open(a);
    }
    if (!a->out.f) {
        wav_open(a, &a->out, "amp-out");
    }
    a->t0 = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);
    a->done = 0;
    timer_mod(a->timer, a->t0 + TICK_NS);
}

void mmi3g_amp_connect(MMI3GAmp *a, uint8_t nr)
{
    g_autofree char *name = g_strdup_printf("amp-sink%u", nr);
    Sink *k = sink_get(a, nr);

    if (!k) {
        return;
    }
    wav_close(&k->wav);
    k->on = true;
    k->mute = false;
    k->started = false;
    k->rd = k->n = 0;
    memset(k->eq, 0, sizeof(k->eq));
    wav_open(a, &k->wav, name);
    out_start(a);
}

void mmi3g_amp_disconnect(MMI3GAmp *a, uint8_t nr)
{
    Sink *k = sink_get(a, nr);

    if (k) {
        wav_close(&k->wav);
        k->on = false;
    }
}

unsigned mmi3g_amp_sink_bytes(MMI3GAmp *a, uint8_t nr)
{
    Sink *k = sink_get(a, nr);

    return k ? k->wav.bytes : 0;
}

void mmi3g_amp_mute(MMI3GAmp *a, uint8_t nr, bool on)
{
    Sink *k = sink_get(a, nr);

    if (k) {
        k->mute = on;
    }
}

void mmi3g_amp_volume(MMI3GAmp *a, uint8_t nr, uint8_t vol, unsigned ms)
{
    Sink *k = sink_get(a, nr);

    if (!k) {
        return;
    }
    k->target = MIN(vol, VOL_MAX);
    k->step = ms ? fabs(k->target - k->vol) * 1000 / ms / RATE : 0;
    if (!ms) {
        k->vol = k->target;
    }
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u volume %u"
                  " in %u ms\n", qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL),
                  nr, vol, ms);
}

void mmi3g_amp_level(MMI3GAmp *a, uint8_t nr, int level, int balance,
                     int fader)
{
    Sink *k = sink_get(a, nr);

    if (!k) {
        return;
    }
    if (level != INT_MIN) {
        k->level = level;
    }
    k->balance = CLAMP(balance, -PAN_MAX, PAN_MAX);
    k->fader = CLAMP(fader, -PAN_MAX, PAN_MAX);
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp sink %u level %d"
                  " balance %d fader %d\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), nr, k->level,
                  k->balance, k->fader);
}

void mmi3g_amp_input_gain(MMI3GAmp *a, uint8_t nr, int8_t db)
{
    Sink *k = sink_get(a, nr);

    if (k) {
        k->gain = db;
    }
}

void mmi3g_amp_tone(MMI3GAmp *a, int bass, int treble)
{
    if (bass != INT_MIN) {
        a->bass = bass;
    }
    if (treble != INT_MIN) {
        a->treble = treble;
    }
    shelf(&a->eq[0], false, BASS_HZ, a->bass);
    shelf(&a->eq[1], true, TREBLE_HZ, a->treble);
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " amp bass %d treble %d\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), a->bass, a->treble);
}

void mmi3g_amp_pcm(MMI3GAmp *a, uint8_t nr, const int16_t *st,
                   unsigned frames)
{
    Sink *k = sink_get(a, nr);

    if (!k || !k->on) {
        return;
    }
    for (unsigned i = 0; i < frames; i++) {
        unsigned wr = (k->rd + k->n) % FIFO_FRAMES;

        if (k->n == FIFO_FRAMES) {
            k->rd = (k->rd + 1) % FIFO_FRAMES;
            k->n--;
        }
        k->fifo[2 * wr] = st[2 * i];
        k->fifo[2 * wr + 1] = st[2 * i + 1];
        k->n++;
    }
}

void mmi3g_amp_set_dir(MMI3GAmp *a, const char *dir)
{
    g_free(a->dir);
    a->dir = g_strdup(dir);
}

void mmi3g_amp_reset(MMI3GAmp *a)
{
    for (unsigned nr = 0; nr <= SINKS; nr++) {
        Sink *k = &a->sink[nr];

        wav_close(&k->wav);
        k->on = k->mute = k->started = false;
        k->rd = k->n = 0;
        k->vol = k->target = VOL_DEFAULT;
        k->step = 0;
        k->gain = k->level = k->balance = k->fader = 0;
    }
    wav_close(&a->out);
    timer_del(a->timer);
    a->bass = a->treble = 0;
    mmi3g_amp_tone(a, 0, 0);
}

MMI3GAmp *mmi3g_amp_new(void)
{
    MMI3GAmp *a = g_new0(MMI3GAmp, 1);

    for (unsigned nr = 0; nr <= SINKS; nr++) {
        a->sink[nr].fifo = g_new0(int16_t, FIFO_FRAMES * 2);
    }
    a->timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, amp_tick, a);
    mmi3g_amp_reset(a);
    return a;
}
