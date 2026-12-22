/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/cutils.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "chardev/char.h"
#include "chardev/char-fe.h"
#include "hw/sh4/mmi3g.h"

#define TYPE_CHARDEV_MMI3G_GPS "chardev-mmi3g-gps"
OBJECT_DECLARE_SIMPLE_TYPE(MMI3GGPS, CHARDEV_MMI3G_GPS)

#define PUMP_MS 2
#define PUMP_BYTES 11
#define BOOT_MS 300
#define LEAP_S 18
#define GPS_EPOCH 315964800
#define NR_SV 8
#define CTL_MAX 128
#define UBX_MAX 1024
#define NR_RATES 64

struct MMI3GGPS {
    Chardev parent;
    GByteArray *tx;
    QEMUTimer *pump, *fix;
    bool reset, rom, running;
    double lat, lon, alt, speed, heading;
    unsigned rx_state, rx_len, rx_pos;
    uint8_t rx[UBX_MAX + 8];
    struct {
        uint8_t cls, id, rate;
    } rates[NR_RATES];
    unsigned nrates;
    bool nmea_off;
    uint32_t fixes;
    CharFrontend ctl;
    char line[CTL_MAX], nmea_in[CTL_MAX];
    unsigned line_len, nmea_len;
};

static MMI3GGPS *gps;

static const struct {
    uint8_t prn;
    int8_t elev;
    int16_t azim;
    uint8_t cno;
} svs[NR_SV] = {
    { 2, 62, 45, 46 }, { 5, 35, 110, 43 }, { 9, 18, 300, 38 },
    { 12, 74, 200, 48 }, { 15, 41, 255, 44 }, { 21, 22, 160, 40 },
    { 25, 54, 330, 45 }, { 29, 12, 20, 36 },
};

static void gps_put(MMI3GGPS *s, const void *p, unsigned n)
{
    if (s->running) {
        g_byte_array_append(s->tx, p, n);
        if (!timer_pending(s->pump)) {
            timer_mod(s->pump, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) +
                      PUMP_MS);
        }
    }
}

static void G_GNUC_PRINTF(2, 3) nmea(MMI3GGPS *s, const char *fmt, ...)
{
    va_list ap;
    g_autofree char *body = NULL;
    g_autofree char *line = NULL;
    uint8_t ck = 0;

    va_start(ap, fmt);
    body = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    for (const char *c = body; *c; c++) {
        ck ^= *c;
    }
    line = g_strdup_printf("$%s*%02X\r\n", body, ck);
    gps_put(s, line, strlen(line));
}

static void ubx(MMI3GGPS *s, uint8_t cls, uint8_t id, const uint8_t *p,
                unsigned n)
{
    uint8_t hdr[6] = { 0xb5, 0x62, cls, id, n & 0xff, n >> 8 };
    uint8_t a = 0, b = 0;

    for (int i = 2; i < 6; i++) {
        a += hdr[i];
        b += a;
    }
    for (unsigned i = 0; i < n; i++) {
        a += p[i];
        b += a;
    }
    gps_put(s, hdr, 6);
    gps_put(s, p, n);
    gps_put(s, (uint8_t[]){ a, b }, 2);
}

static void ack(MMI3GGPS *s, bool ok, uint8_t cls, uint8_t id)
{
    ubx(s, 0x05, ok, (uint8_t[]){ cls, id }, 2);
}

static void gps_boot(MMI3GGPS *s)
{
    s->nrates = 0;
    s->nmea_off = false;
    s->fixes = 0;
    nmea(s, "GPTXT,01,01,02,u-blox ag - www.u-blox.com");
    nmea(s, "GPTXT,01,01,02,HW  ANTARIS ATR062x HW 00040001");
    nmea(s, "GPTXT,01,01,02,%s CORE 5.00    Jan 09 2006 11:00:00",
         s->rom ? "ROM" : "EXT");
    if (!s->rom) {
        nmea(s, "GPTXT,01,01,02,ROM BASE 5.00    Jan 09 2006 11:00:00");
    }
    nmea(s, "GPTXT,01,01,02,ANTSTATUS=INIT");
    nmea(s, "GPTXT,01,01,02,ANTSTATUS=OK");
}

static void gps_start(void *opaque)
{
    MMI3GGPS *s = opaque;

    s->running = true;
    gps_boot(s);
    timer_mod(s->fix, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + 1000);
}

static void gps_restart(MMI3GGPS *s)
{
    s->running = false;
    g_byte_array_set_size(s->tx, 0);
    timer_del(s->pump);
    timer_mod(s->fix, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + BOOT_MS);
}

void mmi3g_gps_pins(bool reset, bool rom)
{
    MMI3GGPS *s = gps;

    if (!s) {
        return;
    }
    s->rom = rom;
    if (reset && !s->reset) {
        s->running = false;
        g_byte_array_set_size(s->tx, 0);
        timer_del(s->pump);
        timer_del(s->fix);
    } else if (!reset && s->reset) {
        gps_restart(s);
    }
    s->reset = reset;
}

static int rate_of(MMI3GGPS *s, uint8_t cls, uint8_t id, int def)
{
    for (unsigned i = 0; i < s->nrates; i++) {
        if (s->rates[i].cls == cls && s->rates[i].id == id) {
            return s->rates[i].rate;
        }
    }
    return def;
}

static void set_rate(MMI3GGPS *s, uint8_t cls, uint8_t id, uint8_t rate)
{
    for (unsigned i = 0; i < s->nrates; i++) {
        if (s->rates[i].cls == cls && s->rates[i].id == id) {
            s->rates[i].rate = rate;
            return;
        }
    }
    if (s->nrates < NR_RATES) {
        s->rates[s->nrates].cls = cls;
        s->rates[s->nrates].id = id;
        s->rates[s->nrates++].rate = rate;
    }
}

typedef struct {
    struct tm tm;
    uint32_t itow;
    uint16_t week;
    uint32_t ms;
} GPSTime;

static void gps_time(GPSTime *t)
{
    int64_t us = g_get_real_time();
    time_t sec = us / 1000000;
    uint64_t gps_s = sec - GPS_EPOCH + LEAP_S;

    t->ms = 0;
    gmtime_r(&sec, &t->tm);
    t->week = gps_s / (7 * 86400);
    t->itow = (gps_s % (7 * 86400)) * 1000;
}

static void put32(uint8_t *p, uint32_t v)
{
    stl_le_p(p, v);
}

static void ecef(MMI3GGPS *s, double *x, double *y, double *z)
{
    const double a = 6378137.0, e2 = 6.69437999014e-3;
    double la = s->lat * M_PI / 180, lo = s->lon * M_PI / 180;
    double n = a / sqrt(1 - e2 * sin(la) * sin(la));

    *x = (n + s->alt) * cos(la) * cos(lo);
    *y = (n + s->alt) * cos(la) * sin(lo);
    *z = (n * (1 - e2) + s->alt) * sin(la);
}

static void nav_msg(MMI3GGPS *s, uint8_t id, const GPSTime *t)
{
    uint8_t p[8 + 12 * NR_SV] = { 0 };
    double vn = s->speed * cos(s->heading * M_PI / 180);
    double ve = s->speed * sin(s->heading * M_PI / 180);
    double x, y, z;
    unsigned n = 0;

    put32(p, t->itow);
    switch (id) {
    case 0x02:
        put32(p + 4, lrint(s->lon * 1e7));
        put32(p + 8, lrint(s->lat * 1e7));
        put32(p + 12, lrint((s->alt + 47) * 1000));
        put32(p + 16, lrint(s->alt * 1000));
        put32(p + 20, 3000);
        put32(p + 24, 5000);
        n = 28;
        break;
    case 0x03:
        p[4] = 3;
        p[5] = 0x0d;
        put32(p + 8, 25000);
        put32(p + 12, s->fixes * 1000 + 30000);
        n = 16;
        break;
    case 0x04:
        for (int i = 0; i < 7; i++) {
            stw_le_p(p + 4 + i * 2, (uint16_t[]){ 180, 160, 90, 130, 100,
                                                  70, 70 }[i]);
        }
        n = 18;
        break;
    case 0x06:
        ecef(s, &x, &y, &z);
        stw_le_p(p + 8, t->week);
        p[10] = 3;
        p[11] = 0x0d;
        put32(p + 12, lrint(x * 100));
        put32(p + 16, lrint(y * 100));
        put32(p + 20, lrint(z * 100));
        put32(p + 24, 400);
        put32(p + 40, 50);
        stw_le_p(p + 44, 160);
        p[47] = NR_SV;
        n = 52;
        break;
    case 0x12:
        put32(p + 4, lrint(vn * 100));
        put32(p + 8, lrint(ve * 100));
        put32(p + 16, lrint(s->speed * 100));
        put32(p + 20, lrint(s->speed * 100));
        put32(p + 24, lrint(s->heading * 1e5));
        put32(p + 28, 50);
        put32(p + 32, 500000);
        n = 36;
        break;
    case 0x20:
        stw_le_p(p + 8, t->week);
        p[10] = LEAP_S;
        p[11] = 7;
        put32(p + 12, 50);
        n = 16;
        break;
    case 0x21:
        put32(p + 4, 50);
        stw_le_p(p + 12, t->tm.tm_year + 1900);
        p[14] = t->tm.tm_mon + 1;
        p[15] = t->tm.tm_mday;
        p[16] = t->tm.tm_hour;
        p[17] = t->tm.tm_min;
        p[18] = t->tm.tm_sec;
        p[19] = 7;
        n = 20;
        break;
    case 0x22:
        put32(p + 12, 50);
        put32(p + 16, 500);
        n = 20;
        break;
    case 0x30:
        p[4] = NR_SV;
        for (int i = 0; i < NR_SV; i++) {
            uint8_t *c = p + 8 + 12 * i;

            c[0] = i;
            c[1] = svs[i].prn;
            c[2] = 0x0d;
            c[3] = 7;
            c[4] = svs[i].cno;
            c[5] = svs[i].elev;
            stw_le_p(c + 6, svs[i].azim);
        }
        n = 8 + 12 * NR_SV;
        break;
    default:
        return;
    }
    ubx(s, 0x01, id, p, n);
}

static void mon_ver(MMI3GGPS *s)
{
    uint8_t p[40] = { 0 };

    pstrcpy((char *)p, 30, "5.00    Jan 09 2006 11:00:00");
    pstrcpy((char *)p + 30, 10, "00040001");
    ubx(s, 0x0a, 0x04, p, sizeof(p));
}

static void mon_hw(MMI3GGPS *s)
{
    uint8_t p[0x48] = { 0 };

    stw_le_p(p + 16, 80);
    stw_le_p(p + 18, 2000);
    p[20] = 2;
    p[21] = 1;
    ubx(s, 0x0a, 0x09, p, sizeof(p));
}

static void other_msg(MMI3GGPS *s, uint8_t cls, uint8_t id, const GPSTime *t)
{
    uint8_t p[24] = { 0 };

    switch (cls << 8 | id) {
    case 0x0a09:
        mon_hw(s);
        return;
    case 0x0a01:
        put32(p, s->fixes * 10);
        put32(p + 4, s->fixes * 10);
        put32(p + 12, 0xffff);
        stw_le_p(p + 16, 1200);
        stw_le_p(p + 18, 8192);
        stw_le_p(p + 20, 7000);
        ubx(s, cls, id, p, 24);
        return;
    default:
        put32(p, t->itow);
        ubx(s, cls, id, p, 8);
    }
}

static void nmea_msgs(MMI3GGPS *s, const GPSTime *t)
{
    char tm[32], dt[32], la[32], lo[32];
    double alat = fabs(s->lat), alon = fabs(s->lon);
    double kn = s->speed * 3600 / 1852;

    snprintf(tm, sizeof(tm), "%02d%02d%02d.00", t->tm.tm_hour, t->tm.tm_min,
             t->tm.tm_sec);
    snprintf(dt, sizeof(dt), "%02d%02d%02d", t->tm.tm_mday, t->tm.tm_mon + 1,
             t->tm.tm_year % 100);
    snprintf(la, sizeof(la), "%02d%08.5f,%c", (int)alat,
             (alat - (int)alat) * 60, s->lat < 0 ? 'S' : 'N');
    snprintf(lo, sizeof(lo), "%03d%08.5f,%c", (int)alon,
             (alon - (int)alon) * 60, s->lon < 0 ? 'W' : 'E');
    if (rate_of(s, 0xf0, 0x04, 1)) {
        nmea(s, "GPRMC,%s,A,%s,%s,%.3f,%.2f,%s,,,A", tm, la, lo, kn,
             s->heading, dt);
    }
    if (rate_of(s, 0xf0, 0x05, 1)) {
        nmea(s, "GPVTG,%.2f,T,,M,%.3f,N,%.3f,K,A", s->heading, kn,
             s->speed * 3.6);
    }
    if (rate_of(s, 0xf0, 0x00, 1)) {
        nmea(s, "GPGGA,%s,%s,%s,1,%02d,1.00,%.1f,M,47.0,M,,", tm, la, lo,
             NR_SV, s->alt);
    }
    if (rate_of(s, 0xf0, 0x02, 1)) {
        g_autoptr(GString) g = g_string_new("GPGSA,A,3");

        for (int i = 0; i < 12; i++) {
            if (i < NR_SV) {
                g_string_append_printf(g, ",%02d", svs[i].prn);
            } else {
                g_string_append_c(g, ',');
            }
        }
        g_string_append(g, ",1.60,1.00,1.30");
        nmea(s, "%s", g->str);
    }
    if (rate_of(s, 0xf0, 0x03, 1)) {
        for (int m = 0; m < (NR_SV + 3) / 4; m++) {
            g_autoptr(GString) g = g_string_new(NULL);

            g_string_printf(g, "GPGSV,%d,%d,%02d", (NR_SV + 3) / 4, m + 1,
                            NR_SV);
            for (int i = m * 4; i < m * 4 + 4 && i < NR_SV; i++) {
                g_string_append_printf(g, ",%02d,%02d,%03d,%02d", svs[i].prn,
                                       svs[i].elev, svs[i].azim, svs[i].cno);
            }
            nmea(s, "%s", g->str);
        }
    }
    if (rate_of(s, 0xf0, 0x01, 1)) {
        nmea(s, "GPGLL,%s,%s,%s,A,A", la, lo, tm);
    }
}

static void gps_fix(void *opaque)
{
    MMI3GGPS *s = opaque;
    GPSTime t;

    if (!s->running) {
        gps_start(s);
        return;
    }
    gps_time(&t);
    s->fixes++;
    for (unsigned i = 0; i < s->nrates; i++) {
        if (s->rates[i].cls == 0x01 && s->rates[i].rate &&
            s->fixes % s->rates[i].rate == 0) {
            nav_msg(s, s->rates[i].id, &t);
        }
    }
    for (unsigned i = 0; i < s->nrates; i++) {
        if (s->rates[i].cls != 0x01 && s->rates[i].cls != 0xf0 &&
            s->rates[i].rate && s->fixes % s->rates[i].rate == 0) {
            other_msg(s, s->rates[i].cls, s->rates[i].id, &t);
        }
    }
    nmea_msgs(s, &t);
    timer_mod(s->fix, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + 1000);
}

static void gps_ubx_in(MMI3GGPS *s, uint8_t cls, uint8_t id,
                       const uint8_t *p, unsigned n)
{
    GPSTime t;

    qemu_log_mask(LOG_UNIMP, "gps: ubx %02x %02x len %u:", cls, id, n);
    for (unsigned i = 0; i < n && i < 32; i++) {
        qemu_log_mask(LOG_UNIMP, " %02x", p[i]);
    }
    qemu_log_mask(LOG_UNIMP, "\n");
    if (cls == 0x06) {
        if (id == 0x01 && n >= 4) {
            set_rate(s, p[0], p[1], n == 3 ? p[2] : p[3]);
        } else if (id == 0x04 && n >= 4) {
            if (p[2] < 2) {
                gps_restart(s);
            } else {
                s->fixes = 0;
            }
            return;
        }
        ack(s, true, cls, id);
        return;
    }
    if (n) {
        return;
    }
    gps_time(&t);
    if (cls == 0x0a && id == 0x04) {
        mon_ver(s);
    } else if (cls == 0x0a && id == 0x09) {
        mon_hw(s);
    } else if (cls == 0x01) {
        nav_msg(s, id, &t);
    }
}

static int gps_chr_write(Chardev *chr, const uint8_t *buf, int len)
{
    MMI3GGPS *s = CHARDEV_MMI3G_GPS(chr);

    for (int i = 0; i < len; i++) {
        uint8_t c = buf[i];

        switch (s->rx_state) {
        case 0:
            s->rx_state = c == 0xb5;
            if (c == '\n' || c == '\r') {
                s->nmea_in[s->nmea_len] = 0;
                if (s->nmea_len) {
                    qemu_log_mask(LOG_UNIMP, "gps: nmea in %s\n", s->nmea_in);
                }
                s->nmea_len = 0;
            } else if (c >= ' ' && s->nmea_len < CTL_MAX - 1) {
                s->nmea_in[s->nmea_len++] = c;
            }
            break;
        case 1:
            s->rx_state = c == 0x62 ? 2 : 0;
            s->rx_pos = 0;
            break;
        case 2:
            s->rx[s->rx_pos++] = c;
            if (s->rx_pos == 4) {
                s->rx_len = lduw_le_p(s->rx + 2);
                s->rx_state = s->rx_len > UBX_MAX ? 0 : 3;
            }
            break;
        case 3:
            s->rx[s->rx_pos++] = c;
            if (s->rx_pos == s->rx_len + 6) {
                uint8_t a = 0, b = 0;

                for (unsigned k = 0; k < s->rx_len + 4; k++) {
                    a += s->rx[k];
                    b += a;
                }
                if (a == s->rx[s->rx_len + 4] && b == s->rx[s->rx_len + 5]) {
                    gps_ubx_in(s, s->rx[0], s->rx[1], s->rx + 4, s->rx_len);
                } else {
                    qemu_log_mask(LOG_GUEST_ERROR, "gps: ubx checksum\n");
                }
                s->rx_state = 0;
            }
            break;
        }
    }
    return len;
}

static void gps_pump(void *opaque)
{
    MMI3GGPS *s = opaque;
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

static bool gps_parse(MMI3GGPS *s, const char *str)
{
    double v[5] = { s->lat, s->lon, s->alt, s->speed * 3.6, s->heading };
    g_auto(GStrv) f = g_strsplit_set(str, " ,\t", -1);
    int k = 0;

    for (int i = 0; f[i] && k < 5; i++) {
        if (!*f[i]) {
            continue;
        }
        if (qemu_strtod(f[i], NULL, &v[k++])) {
            return false;
        }
    }
    if (k < 2) {
        return false;
    }
    s->lat = v[0];
    s->lon = v[1];
    s->alt = v[2];
    s->speed = v[3] / 3.6;
    s->heading = v[4];
    return true;
}

static int gps_ctl_can_receive(void *opaque)
{
    return CTL_MAX;
}

static void gps_ctl_receive(void *opaque, const uint8_t *buf, int size)
{
    MMI3GGPS *s = opaque;

    for (int i = 0; i < size; i++) {
        if (buf[i] == '\n' || buf[i] == '\r') {
            s->line[s->line_len] = 0;
            if (s->line_len && !gps_parse(s, s->line)) {
                error_report("mmi3g-gps: want 'lat lon [alt_m [km/h "
                             "[heading]]]', got '%s'", s->line);
            }
            s->line_len = 0;
        } else if (s->line_len < CTL_MAX - 1) {
            s->line[s->line_len++] = buf[i];
        }
    }
}

Chardev *mmi3g_gps_init(const char *pos)
{
    MMI3GGPS *s;
    Chardev *ctl;

    s = CHARDEV_MMI3G_GPS(qemu_chardev_new("mmi3g-gps",
                                           TYPE_CHARDEV_MMI3G_GPS, NULL,
                                           NULL, &error_fatal));
    s->tx = g_byte_array_new();
    s->pump = timer_new_ms(QEMU_CLOCK_VIRTUAL, gps_pump, s);
    s->fix = timer_new_ms(QEMU_CLOCK_VIRTUAL, gps_fix, s);
    s->lat = 48.7787;
    s->lon = 11.4245;
    s->alt = 374;
    if (pos && !gps_parse(s, pos)) {
        error_report("mmi3g: gps=\"lat lon [alt_m [km/h [heading]]]\"");
        exit(1);
    }
    ctl = qemu_chr_find("gps");
    if (ctl) {
        qemu_chr_fe_init(&s->ctl, ctl, &error_fatal);
        qemu_chr_fe_set_handlers(&s->ctl, gps_ctl_can_receive,
                                 gps_ctl_receive, NULL, NULL, s, NULL, true);
    }
    gps = s;
    gps_restart(s);
    return CHARDEV(s);
}

static void gps_class_init(ObjectClass *oc, const void *data)
{
    ChardevClass *cc = CHARDEV_CLASS(oc);

    cc->chr_write = gps_chr_write;
}

static const TypeInfo gps_type = {
    .name = TYPE_CHARDEV_MMI3G_GPS,
    .parent = TYPE_CHARDEV,
    .instance_size = sizeof(MMI3GGPS),
    .class_init = gps_class_init,
};

static void gps_register_types(void)
{
    type_register_static(&gps_type);
}

type_init(gps_register_types)
