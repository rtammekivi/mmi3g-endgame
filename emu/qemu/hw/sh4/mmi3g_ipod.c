/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/bswap.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "chardev/char.h"
#include "chardev/char-fe.h"
#include "hw/sh4/mmi3g.h"

#define TYPE_CHARDEV_MMI3G_IPOD "chardev-mmi3g-ipod"
OBJECT_DECLARE_SIMPLE_TYPE(MMI3GIPod, CHARDEV_MMI3G_IPOD)

#define PUMP_MS 2
#define PUMP_BYTES 11
#define TICK_MS 500
#define RX_MAX 1100
#define RATE 44100

enum {
    CAT_PLAYLIST = 1,
    CAT_ARTIST,
    CAT_ALBUM,
    CAT_GENRE,
    CAT_TRACK,
    CAT_COMPOSER,
    CAT_AUDIOBOOK,
    CAT_PODCAST,
};

enum {
    ACK_OK = 0,
    ACK_FAILED = 2,
    ACK_BAD_PARAM = 4,
    ACK_UNKNOWN = 5,
};

enum {
    ST_STOPPED = 0,
    ST_PLAYING = 1,
    ST_PAUSED = 2,
};

typedef struct {
    const char *title, *artist, *album, *genre, *composer;
    uint32_t ms;
    uint16_t year;
} Track;

static const Track tracks[] = {
    { "Morning Drive", "The Autobahns", "Kilometers", "Electronic",
      "A. Bahn", 215000, 2008 },
    { "Night Lights", "The Autobahns", "Kilometers", "Electronic",
      "A. Bahn", 187000, 2008 },
    { "Kilometer 42", "The Autobahns", "Kilometers", "Electronic",
      "A. Bahn", 242000, 2008 },
    { "Coastline", "Sea Breeze", "Blue Hour", "Ambient",
      "M. Wave", 301000, 2007 },
    { "Harbour", "Sea Breeze", "Blue Hour", "Ambient",
      "M. Wave", 264000, 2007 },
    { "Open Road", "Quattro Trio", "Four Rings", "Jazz",
      "Q. Trio", 198000, 2009 },
};

#define NR_TRACKS ARRAY_SIZE(tracks)

static const struct {
    const char *name;
    int8_t tracks[NR_TRACKS + 1];
} playlists[] = {
    { "Emu iPod", { 0, 1, 2, 3, 4, 5, -1 } },
    { "Road Trip", { 0, 2, 5, -1 } },
    { "Chill", { 3, 4, 1, -1 } },
};

struct MMI3GIPod {
    Chardev parent;
    GByteArray *tx;
    QEMUTimer *pump, *tick;
    uint8_t rx[RX_MAX];
    unsigned rx_len;

    int playlist;
    const char *genre, *artist, *album, *composer;

    uint8_t playing[NR_TRACKS];
    unsigned nplaying, cur;
    uint8_t state, shuffle, repeat;
    uint32_t pos;
    int64_t last;
    bool notify;

    char *audio_dir;
    char *audio_in;
    uint8_t *src;
    size_t src_len, src_pos;
    FILE *wav;
    uint32_t wav_bytes;
    unsigned wav_seq;
    double phase;
};

static void ipod_pump(void *opaque)
{
    MMI3GIPod *s = opaque;
    Chardev *chr = CHARDEV(s);
    int n = MIN(s->tx->len, PUMP_BYTES);

    n = MIN(n, qemu_chr_be_can_write(chr));
    if (n > 0) {
        qemu_chr_be_write(chr, s->tx->data, n);
        g_byte_array_remove_range(s->tx, 0, n);
    }
    if (s->tx->len) {
        timer_mod(s->pump, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PUMP_MS);
    }
}

static void ipod_send(MMI3GIPod *s, uint8_t lingo, uint16_t cmd,
                      const void *data, unsigned n)
{
    uint8_t h[6], sum = 0;
    unsigned hl = 0, len = 1 + (lingo == 4 ? 2 : 1) + n;

    h[hl++] = 0x55;
    if (len > 0xfc) {
        h[hl++] = 0;
        h[hl++] = len >> 8;
        h[hl++] = len;
    } else {
        h[hl++] = len;
    }
    h[hl++] = lingo;
    if (lingo == 4) {
        h[hl++] = cmd >> 8;
    }
    h[hl++] = cmd;
    for (unsigned i = 1; i < hl; i++) {
        sum += h[i];
    }
    for (unsigned i = 0; i < n; i++) {
        sum += ((const uint8_t *)data)[i];
    }
    sum = -sum;
    g_byte_array_append(s->tx, h, hl);
    g_byte_array_append(s->tx, data, n);
    g_byte_array_append(s->tx, &sum, 1);
    qemu_log_mask(LOG_UNIMP, "ipod: -> %u/%02x len %u\n", lingo, cmd, n);
    if (!timer_pending(s->pump)) {
        timer_mod(s->pump, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PUMP_MS);
    }
}

static void ipod_ack(MMI3GIPod *s, uint8_t lingo, uint16_t cmd, uint8_t st)
{
    uint8_t d[3];

    d[0] = st;
    if (lingo == 4) {
        stw_be_p(d + 1, cmd);
        ipod_send(s, 4, 0x01, d, 3);
    } else if (lingo == 0) {
        d[1] = cmd;
        ipod_send(s, 0, 0x02, d, 2);
    } else {
        d[1] = cmd;
        ipod_send(s, lingo, lingo == 3 ? 0x00 : 0x01, d, 2);
    }
}

static void ipod_str(MMI3GIPod *s, uint8_t lingo, uint16_t cmd,
                     const char *str)
{
    ipod_send(s, lingo, cmd, str, strlen(str) + 1);
}

static void ipod_u32(MMI3GIPod *s, uint16_t cmd, uint32_t v)
{
    uint8_t d[4];

    stl_be_p(d, v);
    ipod_send(s, 4, cmd, d, 4);
}

static const char *track_field(const Track *t, int cat)
{
    switch (cat) {
    case CAT_ARTIST:
        return t->artist;
    case CAT_ALBUM:
        return t->album;
    case CAT_GENRE:
        return t->genre;
    case CAT_COMPOSER:
        return t->composer;
    }
    return t->title;
}

static unsigned filtered(MMI3GIPod *s, uint8_t *out)
{
    unsigned n = 0;

    for (unsigned i = 0; i < NR_TRACKS; i++) {
        int t = s->playlist >= 0 ? playlists[s->playlist].tracks[i] : (int)i;
        const Track *tr;

        if (t < 0) {
            break;
        }
        tr = &tracks[t];
        if ((s->genre && strcmp(s->genre, tr->genre)) ||
            (s->artist && strcmp(s->artist, tr->artist)) ||
            (s->album && strcmp(s->album, tr->album)) ||
            (s->composer && strcmp(s->composer, tr->composer))) {
            continue;
        }
        out[n++] = t;
    }
    return n;
}

static int cmp_str(gconstpointer a, gconstpointer b)
{
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

static unsigned records(MMI3GIPod *s, int cat, const char **out)
{
    uint8_t t[NR_TRACKS];
    unsigned n = 0, nt;

    switch (cat) {
    case CAT_PLAYLIST:
        for (unsigned i = 0; i < ARRAY_SIZE(playlists); i++) {
            out[n++] = playlists[i].name;
        }
        return n;
    case CAT_TRACK:
        nt = filtered(s, t);
        for (unsigned i = 0; i < nt; i++) {
            out[n++] = tracks[t[i]].title;
        }
        return n;
    case CAT_ARTIST:
    case CAT_ALBUM:
    case CAT_GENRE:
    case CAT_COMPOSER:
        nt = filtered(s, t);
        for (unsigned i = 0; i < nt; i++) {
            const char *v = track_field(&tracks[t[i]], cat);
            unsigned k;

            for (k = 0; k < n && strcmp(out[k], v); k++) {
            }
            if (k == n) {
                out[n++] = v;
            }
        }
        qsort(out, n, sizeof(*out), cmp_str);
        return n;
    }
    return 0;
}

static void wav_header(MMI3GIPod *s)
{
    uint8_t h[44];

    memcpy(h, "RIFF", 4);
    stl_le_p(h + 4, 36 + s->wav_bytes);
    memcpy(h + 8, "WAVEfmt ", 8);
    stl_le_p(h + 16, 16);
    stw_le_p(h + 20, 1);
    stw_le_p(h + 22, 2);
    stl_le_p(h + 24, RATE);
    stl_le_p(h + 28, RATE * 4);
    stw_le_p(h + 32, 4);
    stw_le_p(h + 34, 16);
    memcpy(h + 36, "data", 4);
    stl_le_p(h + 40, s->wav_bytes);
    fseek(s->wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), s->wav);
    fseek(s->wav, 0, SEEK_END);
}

static void wav_close(MMI3GIPod *s)
{
    if (s->wav) {
        fclose(s->wav);
        s->wav = NULL;
    }
}

static void line_out(MMI3GIPod *s, uint32_t ms)
{
    unsigned frames = (uint64_t)ms * RATE / 1000;
    g_autofree int16_t *buf = NULL;
    double f = 220.0 * pow(2.0, s->playing[s->cur] / 12.0);

    if (!s->audio_dir) {
        return;
    }
    if (!s->wav) {
        g_autofree char *path = g_strdup_printf("%s/ipod-%03u.wav",
                                                s->audio_dir, s->wav_seq++);

        s->wav = fopen(path, "wb");
        if (!s->wav) {
            error_report("mmi3g-ipod: %s: %s", path, strerror(errno));
            g_free(s->audio_dir);
            s->audio_dir = NULL;
            return;
        }
        s->wav_bytes = 0;
        wav_header(s);
    }
    buf = g_new(int16_t, frames * 2);
    for (unsigned i = 0; i < frames; i++) {
        if (s->src_len >= 4) {
            buf[2 * i] = lduw_le_p(s->src + s->src_pos);
            buf[2 * i + 1] = lduw_le_p(s->src + s->src_pos + 2);
            s->src_pos = (s->src_pos + 4) % (s->src_len & ~3);
        } else {
            int16_t v = 8000 * sin(s->phase);

            buf[2 * i] = buf[2 * i + 1] = v;
            s->phase = fmod(s->phase + 2 * M_PI * f / RATE, 2 * M_PI);
        }
        stw_le_p(&buf[2 * i], buf[2 * i]);
        stw_le_p(&buf[2 * i + 1], buf[2 * i + 1]);
    }
    fwrite(buf, 4, frames, s->wav);
    s->wav_bytes += frames * 4;
    wav_header(s);
    fflush(s->wav);
}

static void notify_track(MMI3GIPod *s)
{
    uint8_t d[5];

    if (s->notify) {
        d[0] = 1;
        stl_be_p(d + 1, s->cur);
        ipod_send(s, 4, 0x27, d, 5);
    }
}

static void notify_pos(MMI3GIPod *s)
{
    uint8_t d[5];

    if (s->notify) {
        d[0] = 4;
        stl_be_p(d + 1, s->pos);
        ipod_send(s, 4, 0x27, d, 5);
    }
}

static void notify_stop(MMI3GIPod *s)
{
    uint8_t d = 0;

    if (s->notify) {
        ipod_send(s, 4, 0x27, &d, 1);
    }
}

static void set_state(MMI3GIPod *s, uint8_t st)
{
    int64_t now = qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL);

    if (st == ST_PLAYING && s->state != ST_PLAYING) {
        s->last = now;
        timer_mod(s->tick, now + TICK_MS);
    }
    if (st != ST_PLAYING) {
        timer_del(s->tick);
        wav_close(s);
    }
    if (st == ST_STOPPED) {
        s->pos = 0;
        notify_stop(s);
    }
    s->state = st;
    qemu_log_mask(LOG_UNIMP, "ipod: state %u track %u/%u pos %u\n", st,
                  s->cur, s->nplaying, s->pos);
}

static void change_track(MMI3GIPod *s, int dir)
{
    int c = (int)s->cur + dir;

    if (!s->nplaying) {
        return;
    }
    if (c < 0) {
        c = s->repeat ? s->nplaying - 1 : 0;
    } else if (c >= (int)s->nplaying) {
        if (!s->repeat) {
            s->cur = 0;
            notify_track(s);
            set_state(s, ST_STOPPED);
            return;
        }
        c = 0;
    }
    s->cur = c;
    s->pos = 0;
    wav_close(s);
    notify_track(s);
}

static void ipod_tick(void *opaque)
{
    MMI3GIPod *s = opaque;
    int64_t now = qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL);
    uint32_t d = now - s->last;

    s->last = now;
    if (s->state != ST_PLAYING) {
        return;
    }
    line_out(s, d);
    s->pos += d;
    if (s->pos >= tracks[s->playing[s->cur]].ms) {
        change_track(s, 1);
    }
    if (s->state == ST_PLAYING) {
        notify_pos(s);
        timer_mod(s->tick, now + TICK_MS);
    }
}

static void play_list(MMI3GIPod *s, uint32_t idx)
{
    s->nplaying = filtered(s, s->playing);
    s->cur = idx < s->nplaying ? idx : 0;
    s->pos = 0;
    wav_close(s);
    notify_track(s);
    if (s->nplaying) {
        set_state(s, ST_PLAYING);
    }
}

static void select_record(MMI3GIPod *s, uint8_t cat, int32_t idx)
{
    const char *r[NR_TRACKS + ARRAY_SIZE(playlists)];
    unsigned n = records(s, cat, r);
    const char *v = idx >= 0 && idx < (int)n ? r[idx] : NULL;

    switch (cat) {
    case CAT_PLAYLIST:
        s->playlist = v ? idx : -1;
        s->genre = s->artist = s->album = s->composer = NULL;
        break;
    case CAT_GENRE:
        s->genre = v;
        s->artist = s->album = s->composer = NULL;
        break;
    case CAT_ARTIST:
        s->artist = v;
        s->album = NULL;
        break;
    case CAT_COMPOSER:
        s->composer = v;
        s->album = NULL;
        break;
    case CAT_ALBUM:
        s->album = v;
        break;
    case CAT_TRACK:
        if (v) {
            play_list(s, idx);
        }
        break;
    }
}

static void reset_db(MMI3GIPod *s)
{
    s->playlist = -1;
    s->genre = s->artist = s->album = s->composer = NULL;
}

static const Track *track_at(MMI3GIPod *s, uint32_t idx)
{
    return idx < s->nplaying ? &tracks[s->playing[idx]] : NULL;
}

static void general_lingo(MMI3GIPod *s, uint8_t cmd, const uint8_t *p,
                          unsigned n)
{
    uint8_t d[16];

    switch (cmd) {
    case 0x03:
        d[0] = 1;
        ipod_send(s, 0, 0x04, d, 1);
        break;
    case 0x05:
    case 0x06:
        ipod_ack(s, 0, cmd, ACK_OK);
        break;
    case 0x07:
        ipod_str(s, 0, 0x08, "Emu iPod");
        break;
    case 0x09:
        d[0] = 1;
        d[1] = 1;
        d[2] = 2;
        ipod_send(s, 0, 0x0a, d, 3);
        break;
    case 0x0b:
        ipod_str(s, 0, 0x0c, "8K8040EMU3G");
        break;
    case 0x0d:
        stl_be_p(d, 0x00130100);
        memcpy(d + 4, "MB029", 6);
        ipod_send(s, 0, 0x0e, d, 10);
        break;
    case 0x0f:
        if (n < 1) {
            ipod_ack(s, 0, cmd, ACK_BAD_PARAM);
            break;
        }
        d[0] = p[0];
        switch (p[0]) {
        case 0:
            d[1] = 1;
            d[2] = 9;
            break;
        case 3:
            d[1] = 1;
            d[2] = 2;
            break;
        case 4:
            d[1] = 1;
            d[2] = 12;
            break;
        case 10:
            d[1] = 1;
            d[2] = 0;
            break;
        default:
            ipod_ack(s, 0, cmd, ACK_BAD_PARAM);
            return;
        }
        ipod_send(s, 0, 0x10, d, 3);
        break;
    case 0x13:
        ipod_ack(s, 0, cmd, ACK_OK);
        break;
    case 0x24:
        memset(d, 0, 8);
        ipod_send(s, 0, 0x25, d, 8);
        break;
    case 0x28:
    case 0x2b:
        ipod_ack(s, 0, cmd, ACK_OK);
        break;
    default:
        ipod_ack(s, 0, cmd, ACK_UNKNOWN);
        break;
    }
}

static void extended_lingo(MMI3GIPod *s, uint16_t cmd, const uint8_t *p,
                           unsigned n)
{
    const char *r[NR_TRACKS + ARRAY_SIZE(playlists)];
    const Track *t;
    uint8_t d[600];
    uint32_t idx, cnt;
    unsigned nr;

    switch (cmd) {
    case 0x02:
        stl_be_p(d, 0xffffffff);
        stw_be_p(d + 4, 0);
        ipod_send(s, 4, 0x03, d, 6);
        break;
    case 0x0c:
        if (n < 7 || !(t = track_at(s, ldl_be_p(p + 1)))) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        d[0] = p[0];
        switch (p[0]) {
        case 0:
            stl_be_p(d + 1, 0);
            stl_be_p(d + 5, t->ms);
            stw_be_p(d + 9, 0);
            ipod_send(s, 4, 0x0d, d, 11);
            break;
        case 2:
            d[1] = 0;
            d[2] = 0;
            d[3] = 12;
            d[4] = 1;
            d[5] = 6;
            stw_be_p(d + 6, t->year);
            d[8] = 0;
            ipod_send(s, 4, 0x0d, d, 9);
            break;
        case 5:
        case 6:
            nr = strlen(p[0] == 5 ? t->genre : t->composer) + 1;
            memcpy(d + 1, p[0] == 5 ? t->genre : t->composer, nr);
            ipod_send(s, 4, 0x0d, d, 1 + nr);
            break;
        case 7:
            stw_be_p(d + 1, 0);
            ipod_send(s, 4, 0x0d, d, 3);
            break;
        default:
            d[1] = 0;
            ipod_send(s, 4, 0x0d, d, 2);
            break;
        }
        break;
    case 0x0e:
        ipod_send(s, 4, 0x0f, "", 0);
        break;
    case 0x12:
        d[0] = 1;
        d[1] = 12;
        ipod_send(s, 4, 0x13, d, 2);
        break;
    case 0x14:
        ipod_str(s, 4, 0x15, "Emu iPod");
        break;
    case 0x16:
        reset_db(s);
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x17:
    case 0x38:
        if (n < 5) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        select_record(s, p[0], ldl_be_p(p + 1));
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x18:
        if (n < 1) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        ipod_u32(s, 0x19, records(s, p[0], r));
        break;
    case 0x1a:
        if (n < 9) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        nr = records(s, p[0], r);
        idx = ldl_be_p(p + 1);
        cnt = ldl_be_p(p + 5);
        if (idx >= nr) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        for (uint32_t i = idx; i < nr && i - idx < cnt; i++) {
            unsigned l = strlen(r[i]) + 1;

            stl_be_p(d, i);
            memcpy(d + 4, r[i], l);
            ipod_send(s, 4, 0x1b, d, 4 + l);
        }
        break;
    case 0x1c:
        t = track_at(s, s->cur);
        stl_be_p(d, s->state != ST_STOPPED && t ? t->ms : 0);
        stl_be_p(d + 4, s->state != ST_STOPPED ? s->pos : 0);
        d[8] = s->state;
        ipod_send(s, 4, 0x1d, d, 9);
        break;
    case 0x1e:
        ipod_u32(s, 0x1f, s->state != ST_STOPPED && s->nplaying ?
                 s->cur : 0xffffffff);
        break;
    case 0x20:
    case 0x22:
    case 0x24:
        if (n < 4 || !(t = track_at(s, ldl_be_p(p)))) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        ipod_str(s, 4, cmd + 1, cmd == 0x20 ? t->title :
                 cmd == 0x22 ? t->artist : t->album);
        break;
    case 0x26:
        s->notify = n >= 1 && (p[0] || (n >= 4 && ldl_be_p(p)));
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x28:
        ipod_ack(s, 4, cmd, ACK_OK);
        play_list(s, n >= 4 ? ldl_be_p(p) : 0);
        break;
    case 0x29:
        if (n < 1) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        ipod_ack(s, 4, cmd, ACK_OK);
        switch (p[0]) {
        case 0x01:
            if (s->state == ST_PLAYING) {
                set_state(s, ST_PAUSED);
            } else if (s->nplaying) {
                set_state(s, ST_PLAYING);
            }
            break;
        case 0x02:
            set_state(s, ST_STOPPED);
            break;
        case 0x03:
        case 0x08:
            change_track(s, 1);
            break;
        case 0x04:
        case 0x09:
            if (s->pos > 3000) {
                s->pos = 0;
                notify_pos(s);
            } else {
                change_track(s, -1);
            }
            break;
        case 0x0a:
            if (s->nplaying) {
                set_state(s, ST_PLAYING);
            }
            break;
        case 0x0b:
            if (s->state == ST_PLAYING) {
                set_state(s, ST_PAUSED);
            }
            break;
        }
        break;
    case 0x2c:
        ipod_send(s, 4, 0x2d, &s->shuffle, 1);
        break;
    case 0x2e:
        s->shuffle = n ? p[0] : 0;
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x2f:
        ipod_send(s, 4, 0x30, &s->repeat, 1);
        break;
    case 0x31:
        s->repeat = n ? p[0] : 0;
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x32:
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    case 0x33:
        stw_be_p(d, 128);
        stw_be_p(d + 2, 64);
        d[4] = 1;
        ipod_send(s, 4, 0x34, d, 5);
        break;
    case 0x35:
        ipod_u32(s, 0x36, s->state != ST_STOPPED ? s->nplaying : 0);
        break;
    case 0x37:
        if (n < 4 || ldl_be_p(p) >= s->nplaying) {
            ipod_ack(s, 4, cmd, ACK_BAD_PARAM);
            break;
        }
        ipod_ack(s, 4, cmd, ACK_OK);
        s->cur = ldl_be_p(p);
        s->pos = 0;
        wav_close(s);
        notify_track(s);
        break;
    case 0x39:
        stw_be_p(d, 320);
        stw_be_p(d + 2, 240);
        d[4] = 2;
        ipod_send(s, 4, 0x3a, d, 5);
        break;
    case 0x3b:
        reset_db(s);
        ipod_ack(s, 4, cmd, ACK_OK);
        break;
    default:
        ipod_ack(s, 4, cmd, ACK_UNKNOWN);
        break;
    }
}

static void ipod_packet(MMI3GIPod *s, const uint8_t *p, unsigned n)
{
    uint8_t lingo = p[0];
    uint16_t cmd;

    if (lingo == 4) {
        if (n < 3) {
            return;
        }
        cmd = lduw_be_p(p + 1);
        p += 3;
        n -= 3;
    } else {
        if (n < 2) {
            return;
        }
        cmd = p[1];
        p += 2;
        n -= 2;
    }
    qemu_log_mask(LOG_UNIMP, "ipod: <- %u/%02x len %u:", lingo, cmd, n);
    for (unsigned i = 0; i < n && i < 16; i++) {
        qemu_log_mask(LOG_UNIMP, " %02x", p[i]);
    }
    qemu_log_mask(LOG_UNIMP, "\n");
    switch (lingo) {
    case 0:
        general_lingo(s, cmd, p, n);
        break;
    case 3:
        ipod_ack(s, 3, cmd, ACK_OK);
        break;
    case 4:
        extended_lingo(s, cmd, p, n);
        break;
    default:
        ipod_ack(s, lingo, cmd, ACK_UNKNOWN);
        break;
    }
}

static void ipod_parse(MMI3GIPod *s)
{
    for (;;) {
        unsigned skip = 0, hl, len;
        uint8_t sum = 0;

        while (skip < s->rx_len && s->rx[skip] != 0x55) {
            skip++;
        }
        memmove(s->rx, s->rx + skip, s->rx_len - skip);
        s->rx_len -= skip;
        if (s->rx_len < 3) {
            return;
        }
        if (s->rx[1]) {
            hl = 2;
            len = s->rx[1];
        } else {
            if (s->rx_len < 5) {
                return;
            }
            hl = 4;
            len = lduw_be_p(s->rx + 2);
        }
        if (len < 2 || hl + len + 1 > RX_MAX) {
            s->rx[0] = 0;
            continue;
        }
        if (s->rx_len < hl + len + 1) {
            return;
        }
        for (unsigned i = 1; i < hl + len + 1; i++) {
            sum += s->rx[i];
        }
        if (sum) {
            qemu_log_mask(LOG_GUEST_ERROR, "ipod: bad checksum\n");
            s->rx[0] = 0;
            continue;
        }
        ipod_packet(s, s->rx + hl, len);
        s->rx_len -= hl + len + 1;
        memmove(s->rx, s->rx + hl + len + 1, s->rx_len);
    }
}

static int ipod_chr_write(Chardev *chr, const uint8_t *buf, int len)
{
    MMI3GIPod *s = CHARDEV_MMI3G_IPOD(chr);

    for (int i = 0; i < len; i++) {
        if (s->rx_len == RX_MAX) {
            s->rx_len = 0;
        }
        s->rx[s->rx_len++] = buf[i];
    }
    ipod_parse(s);
    return len;
}

static void load_source(MMI3GIPod *s)
{
    g_autofree gchar *data = NULL;
    gsize len;
    GError *err = NULL;

    if (!s->audio_in) {
        return;
    }
    if (!g_file_get_contents(s->audio_in, &data, &len, &err)) {
        error_report("mmi3g-ipod: %s", err->message);
        g_error_free(err);
        return;
    }
    s->src_len = len;
    s->src = (uint8_t *)g_steal_pointer(&data);
    if (len > 44 && !memcmp(s->src, "RIFF", 4)) {
        for (size_t o = 12; o + 8 <= len;) {
            uint32_t cl = ldl_le_p(s->src + o + 4);

            if (!memcmp(s->src + o, "data", 4)) {
                memmove(s->src, s->src + o + 8, MIN(cl, len - o - 8));
                s->src_len = MIN(cl, len - o - 8);
                break;
            }
            o += 8 + cl + (cl & 1);
        }
    }
}

Chardev *mmi3g_ipod_init(const char *audio_dir, const char *audio_in)
{
    MMI3GIPod *s;

    s = CHARDEV_MMI3G_IPOD(qemu_chardev_new("mmi3g-ipod",
                                            TYPE_CHARDEV_MMI3G_IPOD, NULL,
                                            NULL, &error_fatal));
    s->tx = g_byte_array_new();
    s->pump = timer_new_ms(QEMU_CLOCK_VIRTUAL, ipod_pump, s);
    s->tick = timer_new_ms(QEMU_CLOCK_VIRTUAL, ipod_tick, s);
    s->audio_dir = g_strdup(audio_dir);
    s->audio_in = g_strdup(audio_in);
    load_source(s);
    reset_db(s);
    s->nplaying = filtered(s, s->playing);
    s->state = ST_PAUSED;
    return CHARDEV(s);
}

static void ipod_class_init(ObjectClass *oc, const void *data)
{
    ChardevClass *cc = CHARDEV_CLASS(oc);

    cc->chr_write = ipod_chr_write;
}

static const TypeInfo ipod_type = {
    .name = TYPE_CHARDEV_MMI3G_IPOD,
    .parent = TYPE_CHARDEV,
    .instance_size = sizeof(MMI3GIPod),
    .class_init = ipod_class_init,
};

static void ipod_register_types(void)
{
    type_register_static(&ipod_type);
}

type_init(ipod_register_types)
