/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "mmi3g_most.h"

#define FB_DATADISPLAY 0xdd

#define OP_SET 0x0
#define OP_GET 0x1
#define OP_SETGET 0x2
#define OP_STARTRESULTACK 0x6
#define OP_STATUS 0xc

#define DD_POWER 0x300
#define DD_VERSION 0x302
#define DD_FRAME_REQUEST 0x330
#define DD_FRAME_STATUS 0x332
#define DD_ACTIVE_FRAME 0x336
#define DD_MANEUVER 0x3dc
#define DD_DISTANCE_BAR 0x3de
#define DD_TEXT 0x3e0
#define DD_STYLE 0x3e2
#define DD_CURSOR 0x3e4
#define DD_FREE_ELEMENTS 0x405

#define FREE_ELEMENTS 16
#define SHOW 0
#define HIDE 1

static const uint8_t version[] = {
    0x43, 0x08, 0x16, 0x01, 0x42, 0x38, 0x48, 0x00, 0x00, 0x01, 0x02, 0x00,
    0x00, 0x00, 0x10,
};

static const uint8_t version_unknown[] = {
    0xff, 0x08, 0x16, 0x01, 0x42, 0x38, 0x48, 0x00, 0x00, 0x01, 0x02, 0x00,
    0x00, 0x00, 0x10,
};

static const char *const cells[] = {
    [1] = "status line", [3] = "status centre", [4] = "phone bars",
    [5] = "title", [6] = "list 1", [7] = "list 2", [8] = "list 3",
    [9] = "list 4", [10] = "street", [11] = "distance to maneuver",
    [12] = "distance to destination", [13] = "ETA", [14] = "title (small)",
};

static const char *const frames[] = {
    [1] = "status line", [2] = "list", [3] = "route guidance",
};

typedef struct {
    MMI3GMostRing *ring;
} Cluster;

static const char *name(const char *const *t, unsigned n, unsigned i)
{
    return i < n && t[i] ? t[i] : "?";
}

static void cluster_log(const char *fmt, ...) G_GNUC_PRINTF(1, 2);

static void cluster_log(const char *fmt, ...)
{
    g_autofree char *s = NULL;
    va_list ap;

    va_start(ap, fmt);
    s = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    qemu_log_mask(LOG_UNIMP, "cluster: %" PRId64 " %s\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), s);
}

static char *hex(const uint8_t *p, unsigned n)
{
    GString *s = g_string_new(NULL);

    for (unsigned i = 0; i < n; i++) {
        g_string_append_printf(s, "%s%02x", i ? " " : "", p[i]);
    }
    return g_string_free(s, false);
}

static char *text(const uint8_t *p, unsigned n)
{
    GString *s = g_string_new(NULL);

    for (unsigned i = 0; i < n && p[i]; i++) {
        if (p[i] >= 0x20 && p[i] < 0x7f) {
            g_string_append_c(s, p[i]);
        } else {
            g_string_append_printf(s, "\\x%02x", p[i]);
        }
    }
    return g_string_free(s, false);
}

static void cluster_status(Cluster *c, const MMI3GMostTel *m, uint16_t fkt,
                           const uint8_t *p, unsigned n)
{
    mmi3g_most_ring_status(c->ring, m, fkt, p, n);
}

static void decode_maneuver(const uint8_t *p, unsigned n)
{
    g_autofree char *h = hex(p, n);
    g_autoptr(GString) arms = g_string_new(NULL);
    const uint8_t *e = memchr(p, 0xdc, MIN(n, 2));
    unsigned off = e ? e - p + 2 : 0;

    if (n < off + 2) {
        cluster_log("maneuver [%s]", h);
        return;
    }
    for (unsigned i = off + 2; i < n; i++) {
        g_string_append_printf(arms, " %u", p[i] * 360 / 256);
    }
    cluster_log("maneuver symbol %u direction %u deg ccw arms%s [%s]",
                p[off], p[off + 1] * 360 / 256,
                arms->len ? arms->str : " none", h);
}

static void decode(const MMI3GMostTel *m, const uint8_t *p, unsigned n)
{
    g_autofree char *h = hex(p, n);

    switch (m->fkt) {
    case DD_TEXT:
        if (n >= 3) {
            unsigned cs = n > 3 && (p[3] == 1 || p[3] == 2);
            g_autofree char *t = text(p + 3 + cs, n - 3 - cs);

            cluster_log("text cell %u (%s)%s \"%s\"", p[1],
                        name(cells, ARRAY_SIZE(cells), p[1]),
                        p[2] ? " highlighted" : "", t);
            return;
        }
        break;
    case DD_MANEUVER:
        decode_maneuver(p, n);
        return;
    case DD_DISTANCE_BAR:
        if (n >= 1) {
            cluster_log("distance bar %u%%", p[n - 1] * 100 / 255);
            return;
        }
        break;
    case DD_ACTIVE_FRAME:
        if (n >= 1) {
            cluster_log("active frame %u (%s) [%s]", p[0],
                        name(frames, ARRAY_SIZE(frames), p[0]), h);
            return;
        }
        break;
    case DD_STYLE:
        cluster_log("style [%s]", h);
        return;
    case DD_CURSOR:
        cluster_log("cursor [%s]", h);
        return;
    }
    cluster_log("%03x.%x [%s]", m->fkt, m->op, h);
}

static bool cluster_telegram(void *opaque, const MMI3GMostTel *m)
{
    Cluster *c = opaque;
    const uint8_t *p = m->data;
    unsigned n = m->len;
    uint8_t d[3] = { 0 };

    if (m->fkt < DD_POWER) {
        return false;
    }
    if (m->fkt == DD_VERSION) {
        cluster_log("version request (op %x)", m->op);
        mmi3g_most_ring_reply(c->ring, m, OP_STATUS, version, sizeof(version));
        return true;
    }
    if (m->fkt == DD_FREE_ELEMENTS) {
        d[0] = FREE_ELEMENTS;
        cluster_status(c, m, DD_FREE_ELEMENTS, d, 1);
        return true;
    }
    if (m->fkt == DD_FRAME_REQUEST && m->op == OP_GET) {
        d[0] = n ? p[0] : 0;
        cluster_log("frame request %u (%s)", d[0],
                    name(frames, ARRAY_SIZE(frames), d[0]));
        cluster_status(c, m, DD_FRAME_REQUEST, d, 3);
        return true;
    }
    if (m->op == OP_STARTRESULTACK && n >= 2) {
        p += 2;
        n -= 2;
    } else if (m->op != OP_SET && m->op != OP_SETGET) {
        return false;
    }
    switch (m->fkt) {
    case DD_POWER:
        d[0] = d[1] = n ? p[n - 1] : 0;
        cluster_log("power %u", d[0]);
        cluster_status(c, m, DD_POWER, d, 2);
        return true;
    case DD_FRAME_REQUEST:
        d[0] = n ? p[0] : 0;
        cluster_log("frame request %u (%s)", d[0],
                    name(frames, ARRAY_SIZE(frames), d[0]));
        cluster_status(c, m, DD_FRAME_REQUEST, d, 3);
        return true;
    case DD_FRAME_STATUS:
        d[0] = n ? p[0] : 0;
        d[1] = n > 1 ? p[1] : 0;
        d[2] = d[1] == SHOW;
        cluster_log("%s frame %u (%s)", d[1] == SHOW ? "show" : "hide", d[0],
                    name(frames, ARRAY_SIZE(frames), d[0]));
        cluster_status(c, m, DD_FRAME_STATUS, d, 3);
        return true;
    }
    decode(m, p, n);
    return true;
}

static void cluster_reset(void *opaque)
{
    Cluster *c = opaque;
    static const uint8_t zero[3];
    uint8_t free_elements = FREE_ELEMENTS;

    mmi3g_most_ring_update(c->ring, FB_DATADISPLAY, DD_POWER, zero, 2);
    mmi3g_most_ring_update(c->ring, FB_DATADISPLAY, DD_VERSION,
                           version_unknown, sizeof(version_unknown));
    mmi3g_most_ring_update(c->ring, FB_DATADISPLAY, DD_FRAME_REQUEST, zero, 3);
    mmi3g_most_ring_update(c->ring, FB_DATADISPLAY, DD_FRAME_STATUS, zero, 3);
    mmi3g_most_ring_update(c->ring, FB_DATADISPLAY, DD_FREE_ELEMENTS,
                           &free_elements, 1);
}

static const MMI3GMostHooks cluster_hooks = {
    .telegram = cluster_telegram,
    .reset = cluster_reset,
};

void mmi3g_cluster_new(MMI3GMostRing *r)
{
    Cluster *c = g_new0(Cluster, 1);

    c->ring = r;
    mmi3g_most_ring_attach(r, "gateway", FB_DATADISPLAY, &cluster_hooks, c);
}
