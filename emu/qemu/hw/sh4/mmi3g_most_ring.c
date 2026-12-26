/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/timer.h"
#include "system/rtc.h"
#include "mmi3g_most.h"

#define OWN_NODE 0x0100
#define BROADCAST 0x03c8
#define POS_BASE 0x0400

#define FB_NETBLOCK 0x01
#define FB_AMP 0x22
#define FB_KOMBI 0xd9

#define FKT_FKTIDS 0x000
#define FKT_NOTIFICATION 0x001

#define OP_SET 0x0
#define OP_GET 0x1
#define OP_SETGET 0x2
#define OP_INC 0x3
#define OP_DEC 0x4
#define OP_STARTRESULTACK 0x6
#define OP_STATUS 0xc
#define OP_RESULTACK 0xd
#define OP_ERROR 0xf

#define NOTIFY_SETALL 0
#define NOTIFY_SETFKT 1
#define NOTIFY_CLEARALL 2
#define NOTIFY_CLEARFKT 3

#define ERR_FBLOCK 0x01
#define ERR_FKT 0x03
#define ERR_OP 0x04

#define VALUE_MAX MMI3G_MOST_VALUE_MAX
#define FKTS_MAX 64

#define KOMBI_DATUM 0x520
#define KOMBI_ZEIT 0x521

typedef MMI3GMostFkt RingFkt;

typedef struct {
    uint8_t fblock, inst;
    const RingFkt *fkts;
    unsigned n;
    uint16_t fkt[FKTS_MAX];
    uint8_t len[FKTS_MAX];
    uint8_t val[FKTS_MAX][VALUE_MAX];
    bool notify[FKTS_MAX];
    bool method[FKTS_MAX];
    const MMI3GMostHooks *hooks;
    void *opaque;
} RingFBlock;

typedef struct {
    const char *name;
    uint16_t addr;
    unsigned n;
    RingFBlock fb[4];
} RingNode;

struct MMI3GMostRing {
    MMI3GIOC *ioc;
    QEMUTimer *clock_timer;
    int minute;
    time_t clock_offset;
    unsigned nodes;
    RingNode node[6];
};

static const RingFkt amp_fkts[] = {
    { 0xcfd, 1, { 0x23 } },
    { 0xced, 1, { 0x07 } },
    { 0xd16, 1, { 0x00 } },
    { 0xd19, 32, { 0x00, 0x00,
                   0x00, 0x10, 0x00, 0x00, 0x00, 0x3f,
                   0x00, 0xf9, 0x07,
                   0x00, 0xf4, 0x0c,
                   0x00, 0xf4, 0x0c,
                   0x00, 0xf9, 0x07,
                   0x00, 0xf4, 0x0c,
                   0x00, 0xf4, 0x0c,
                   0x00, 0xfa, 0x06,
                   0x00, 0x00, 0x05 } },
    { 0xd1a, 6, { 0x00, 0x00, 0x01, 0x02, 0x00, 0x01 } },
    { 0 }
};

static void ring_log(const char *dir, const MMI3GMostTel *t)
{
    g_autoptr(GString) hex = g_string_new(NULL);

    for (unsigned i = 0; i < t->len; i++) {
        g_string_append_printf(hex, "%02x", t->data[i]);
    }
    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " %s %04x %02x.%02x %03x.%x [%u] %s\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), dir,
                  t->addr, t->fblock, t->inst, t->fkt, t->op, t->len,
                  hex->str);
}

static void ring_send(MMI3GMostRing *r, uint16_t src, uint8_t fblock,
                      uint8_t inst, uint16_t fkt, uint8_t op,
                      const uint8_t *data, unsigned len)
{
    MMI3GMostTel t = {
        .addr = src, .fblock = fblock, .inst = inst, .fkt = fkt, .op = op,
        .data = data, .len = len,
    };

    ring_log("rx", &t);
    mmi3g_ioc_most_send(r->ioc, &t);
}

static void ring_error(MMI3GMostRing *r, uint16_t src, const MMI3GMostTel *req,
                       uint8_t code)
{
    uint8_t e[1] = { code };

    ring_send(r, src, req->fblock, req->inst, req->fkt, OP_ERROR, e, sizeof(e));
}

static int fb_index(RingFBlock *fb, uint16_t fkt)
{
    for (unsigned i = 0; i < fb->n; i++) {
        if (fb->fkt[i] == fkt) {
            return i;
        }
    }
    return -1;
}

static int fb_add(RingFBlock *fb, uint16_t fkt)
{
    if (fb->n == FKTS_MAX) {
        return -1;
    }
    fb->fkt[fb->n] = fkt;
    fb->len[fb->n] = 0;
    fb->notify[fb->n] = false;
    fb->method[fb->n] = false;
    return fb->n++;
}

static void fb_status(MMI3GMostRing *r, RingNode *n, RingFBlock *fb, int i)
{
    ring_send(r, n->addr, fb->fblock, fb->inst, fb->fkt[i], OP_STATUS,
              fb->val[i], fb->len[i]);
}

static void fb_store(RingFBlock *fb, int i, const uint8_t *p, unsigned n)
{
    fb->len[i] = MIN(n, VALUE_MAX);
    memcpy(fb->val[i], p, fb->len[i]);
}

static void fb_update(MMI3GMostRing *r, RingNode *n, RingFBlock *fb,
                      uint16_t fkt, const uint8_t *p, unsigned len)
{
    int i = fb_index(fb, fkt);

    if (i < 0) {
        return;
    }
    if (fb->len[i] == len && !memcmp(fb->val[i], p, len)) {
        return;
    }
    fb_store(fb, i, p, len);
    if (fb->notify[i]) {
        fb_status(r, n, fb, i);
    }
}

static void fb_fktids(MMI3GMostRing *r, RingNode *n, RingFBlock *fb)
{
    uint16_t ids[FKTS_MAX + 2] = { FKT_FKTIDS, FKT_NOTIFICATION };
    uint8_t d[(FKTS_MAX + 2) * 3 / 2 + 2] = { 0 };
    unsigned cnt = 2, len;

    for (unsigned i = 0; i < fb->n; i++) {
        ids[cnt++] = fb->fkt[i];
    }
    for (unsigned i = 0; i < cnt; i++) {
        unsigned nib = 3 * i;

        for (int k = 0; k < 3; k++, nib++) {
            uint8_t v = (ids[i] >> (8 - 4 * k)) & 0xf;

            d[nib / 2] |= nib & 1 ? v : v << 4;
        }
    }
    len = (3 * cnt + 1) / 2;
    ring_send(r, n->addr, fb->fblock, fb->inst, FKT_FKTIDS, OP_STATUS, d, len);
}

static void fb_notification(MMI3GMostRing *r, RingNode *n, RingFBlock *fb,
                            const MMI3GMostTel *t)
{
    uint8_t ctrl;

    if (t->op != OP_SET || t->len < 3) {
        ring_error(r, n->addr, t, ERR_OP);
        return;
    }
    ctrl = t->data[0];
    if (ctrl == NOTIFY_SETALL || ctrl == NOTIFY_CLEARALL) {
        for (unsigned i = 0; i < fb->n; i++) {
            fb->notify[i] = ctrl == NOTIFY_SETALL;
            if (fb->notify[i]) {
                fb_status(r, n, fb, i);
            }
        }
        return;
    }
    for (unsigned k = 3; k + 1 < t->len; k += 2) {
        int i = fb_index(fb, lduw_be_p(t->data + k));

        if (i < 0) {
            continue;
        }
        fb->notify[i] = ctrl == NOTIFY_SETFKT;
        if (fb->notify[i]) {
            fb_status(r, n, fb, i);
        }
    }
}

static void ring_clock_set(MMI3GMostRing *r, const MMI3GMostTel *t)
{
    struct tm tm;

    if (t->len < 3) {
        return;
    }
    qemu_get_timedate(&tm, r->clock_offset);
    if (t->fkt == KOMBI_DATUM) {
        tm.tm_year = 100 + t->data[0];
        tm.tm_mon = t->data[1] - 1;
        tm.tm_mday = t->data[2];
    } else {
        tm.tm_hour = t->data[0];
        tm.tm_min = t->data[1];
        tm.tm_sec = t->data[2];
    }
    r->clock_offset = qemu_timedate_diff(&tm);
}

static void fb_telegram(MMI3GMostRing *r, RingNode *n, RingFBlock *fb,
                        const MMI3GMostTel *t)
{
    int i;

    if (t->fkt == FKT_FKTIDS) {
        fb_fktids(r, n, fb);
        return;
    }
    if (t->fkt == FKT_NOTIFICATION) {
        fb_notification(r, n, fb, t);
        return;
    }
    i = fb_index(fb, t->fkt);
    if (i < 0 && (t->op == OP_SET || t->op == OP_SETGET ||
                  t->op == OP_STARTRESULTACK)) {
        i = fb_add(fb, t->fkt);
    }
    if (i < 0) {
        ring_error(r, n->addr, t, ERR_FKT);
        return;
    }
    switch (t->op) {
    case OP_GET:
        fb_status(r, n, fb, i);
        return;
    case OP_SET:
    case OP_SETGET:
        if (fb->fblock == FB_KOMBI &&
            (t->fkt == KOMBI_DATUM || t->fkt == KOMBI_ZEIT)) {
            ring_clock_set(r, t);
        }
        if (!fb->method[i] && t->len < fb->len[i]) {
            memcpy(fb->val[i], t->data, t->len);
            fb_status(r, n, fb, i);
        } else if (!fb->method[i]) {
            fb_store(fb, i, t->data, t->len);
            fb_status(r, n, fb, i);
        } else if (t->op == OP_SETGET) {
            ring_send(r, n->addr, fb->fblock, fb->inst, t->fkt, OP_STATUS,
                      NULL, 0);
        }
        return;
    case OP_INC:
    case OP_DEC:
        fb_status(r, n, fb, i);
        return;
    case OP_STARTRESULTACK:
        fb->method[i] = true;
        ring_send(r, n->addr, fb->fblock, fb->inst, t->fkt, OP_RESULTACK,
                  t->data, MIN(t->len, 2));
        return;
    }
    ring_error(r, n->addr, t, ERR_OP);
}

static void ring_netblock(MMI3GMostRing *r, RingNode *n, const MMI3GMostTel *t)
{
    uint8_t d[2 * 8];
    unsigned len = 0;

    if (t->fkt == FKT_FKTIDS && t->op == OP_GET) {
        for (unsigned i = 0; i < n->n; i++) {
            d[len++] = n->fb[i].fblock;
            d[len++] = n->fb[i].inst;
        }
        ring_send(r, n->addr, FB_NETBLOCK, t->inst, FKT_FKTIDS, OP_STATUS, d,
                  len);
        return;
    }
    ring_error(r, n->addr, t, ERR_FKT);
}

static RingNode *ring_node(MMI3GMostRing *r, uint16_t addr)
{
    for (unsigned i = 0; i < r->nodes; i++) {
        if (r->node[i].addr == addr || POS_BASE + 1 + i == addr) {
            return &r->node[i];
        }
    }
    return NULL;
}

static RingFBlock *node_fblock(RingNode *n, uint8_t fblock, uint8_t inst)
{
    for (unsigned j = 0; j < n->n; j++) {
        if (n->fb[j].fblock == fblock && n->fb[j].inst == inst) {
            return &n->fb[j];
        }
    }
    return NULL;
}

static RingFBlock *ring_fblock(MMI3GMostRing *r, uint8_t fblock, RingNode **n)
{
    for (unsigned i = 0; i < r->nodes; i++) {
        RingFBlock *fb = node_fblock(&r->node[i], fblock, 1);

        if (fb) {
            *n = &r->node[i];
            return fb;
        }
    }
    return NULL;
}

void mmi3g_most_ring_telegram(MMI3GMostRing *r, const MMI3GMostTel *t)
{
    RingFBlock *fb;
    RingNode *n;

    if (t->addr == 0 || t->addr == OWN_NODE) {
        return;
    }
    ring_log("tx", t);
    if (t->addr == BROADCAST) {
        return;
    }
    n = ring_node(r, t->addr);
    if (!n) {
        return;
    }
    if (t->fblock == FB_NETBLOCK) {
        ring_netblock(r, n, t);
        return;
    }
    fb = node_fblock(n, t->fblock, t->inst);
    if (!fb) {
        ring_error(r, n->addr, t, ERR_FBLOCK);
        return;
    }
    if (fb->hooks && fb->hooks->telegram(fb->opaque, t)) {
        return;
    }
    fb_telegram(r, n, fb, t);
}

static void ring_clock(void *opaque)
{
    MMI3GMostRing *r = opaque;
    RingFBlock *fb;
    RingNode *n;
    struct tm tm;

    timer_mod(r->clock_timer,
              qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + 1000);
    qemu_get_timedate(&tm, r->clock_offset);
    if (tm.tm_min == r->minute) {
        return;
    }
    r->minute = tm.tm_min;
    fb = ring_fblock(r, FB_KOMBI, &n);
    if (fb) {
        uint8_t date[3] = { tm.tm_year % 100, tm.tm_mon + 1, tm.tm_mday };
        uint8_t time[5] = { tm.tm_hour, tm.tm_min, tm.tm_sec, 0, 0 };

        fb_update(r, n, fb, KOMBI_DATUM, date, sizeof(date));
        fb_update(r, n, fb, KOMBI_ZEIT, time, sizeof(time));
    }
}

void mmi3g_most_ring_net_on(MMI3GMostRing *r)
{
    uint8_t mpr = r->nodes + 1;
    uint8_t net_on[] = { 0x01, 0x00, 0x02, 0x00, mpr, 0x00, 0x0f };
    uint8_t node_addr[] = { 0x01, 0x00, 0x08, OWN_NODE >> 8, OWN_NODE & 0xff,
                            0x00 };
    uint8_t mpr_ev[] = { 0x01, 0x00, 0x20, mpr, 0x00 };

    qemu_log_mask(LOG_UNIMP, "most: %" PRId64 " NetOn MPR %u\n",
                  qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL), mpr);
    mmi3g_ioc_most_event(r->ioc, net_on, sizeof(net_on));
    mmi3g_ioc_most_event(r->ioc, node_addr, sizeof(node_addr));
    mmi3g_ioc_most_event(r->ioc, mpr_ev, sizeof(mpr_ev));
    r->minute = -1;
    ring_clock(r);
}

static RingFBlock *ring_add(MMI3GMostRing *r, const char *name,
                            uint8_t fblock, const RingFkt *fkts)
{
    RingNode *n = NULL;
    RingFBlock *fb;

    for (unsigned i = 0; i < r->nodes; i++) {
        if (!strcmp(r->node[i].name, name)) {
            n = &r->node[i];
        }
    }
    if (!n) {
        n = &r->node[r->nodes++];
        n->name = name;
        n->addr = OWN_NODE + r->nodes;
    }
    fb = &n->fb[n->n++];
    fb->fblock = fblock;
    fb->inst = 1;
    fb->fkts = fkts;
    return fb;
}

void mmi3g_most_ring_add(MMI3GMostRing *r, const char *node, uint8_t fblock,
                         const MMI3GMostFkt *fkts)
{
    ring_add(r, node, fblock, fkts);
}

void mmi3g_most_ring_attach(MMI3GMostRing *r, const char *node,
                            uint8_t fblock, const MMI3GMostHooks *hooks,
                            void *opaque)
{
    RingFBlock *fb = NULL;

    for (unsigned i = 0; i < r->nodes && !fb; i++) {
        for (unsigned j = 0; j < r->node[i].n; j++) {
            if (!strcmp(r->node[i].name, node) &&
                r->node[i].fb[j].fblock == fblock) {
                fb = &r->node[i].fb[j];
            }
        }
    }
    if (!fb) {
        fb = ring_add(r, node, fblock, NULL);
    }
    fb->hooks = hooks;
    fb->opaque = opaque;
}

void mmi3g_most_ring_update(MMI3GMostRing *r, uint8_t fblock, uint16_t fkt,
                            const uint8_t *p, unsigned len)
{
    RingNode *n;
    RingFBlock *fb = ring_fblock(r, fblock, &n);
    int i;

    if (!fb) {
        return;
    }
    i = fb_index(fb, fkt);
    if (i < 0) {
        i = fb_add(fb, fkt);
        if (i < 0) {
            return;
        }
        fb->len[i] = len + 1;
    }
    fb_update(r, n, fb, fkt, p, len);
}

void mmi3g_most_ring_reply(MMI3GMostRing *r, const MMI3GMostTel *req,
                           uint8_t op, const uint8_t *p, unsigned len)
{
    RingNode *n;

    if (ring_fblock(r, req->fblock, &n)) {
        ring_send(r, n->addr, req->fblock, req->inst, req->fkt, op, p, len);
    }
}

void mmi3g_most_ring_status(MMI3GMostRing *r, const MMI3GMostTel *req,
                            uint16_t fkt, const uint8_t *p, unsigned len)
{
    RingNode *n;
    RingFBlock *fb = ring_fblock(r, req->fblock, &n);
    int i = fb ? fb_index(fb, fkt) : -1;

    if (i < 0) {
        return;
    }
    fb_store(fb, i, p, len);
    ring_send(r, n->addr, fb->fblock, fb->inst, fkt, OP_STATUS, p, len);
}

void mmi3g_most_ring_reset(MMI3GMostRing *r)
{
    timer_del(r->clock_timer);
    for (unsigned i = 0; i < r->nodes; i++) {
        for (unsigned j = 0; j < r->node[i].n; j++) {
            RingFBlock *fb = &r->node[i].fb[j];

            fb->n = 0;
            if (fb->hooks) {
                fb->hooks->reset(fb->opaque);
            }
            if (!fb->fkts) {
                continue;
            }
            for (int k = 0; fb->fkts[k].fkt; k++) {
                fb_add(fb, fb->fkts[k].fkt);
                fb_store(fb, k, fb->fkts[k].def, fb->fkts[k].len);
                fb->method[k] = !fb->fkts[k].len;
            }
        }
    }
}

MMI3GMostRing *mmi3g_most_ring_new(MMI3GIOC *ioc)
{
    MMI3GMostRing *r = g_new0(MMI3GMostRing, 1);

    r->ioc = ioc;
    r->clock_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, ring_clock, r);
    ring_add(r, "amplifier", FB_AMP, amp_fkts);
    mmi3g_car_new(r);
    mmi3g_cluster_new(r);
    mmi3g_tuner_new(r, ioc);
    mmi3g_most_ring_reset(r);
    return r;
}
