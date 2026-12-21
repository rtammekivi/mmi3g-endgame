/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/timer.h"
#include "qemu/cutils.h"
#include <zlib.h>
#include "system/runstate.h"
#include "hw/sh4/mmi3g.h"

#define CH_SWDL_IOC 7
#define ONOFF_KEY 1
#define KEY_SWDL 8
#define ONOFF_RESET 3
#define RESET_REQ 3
#define RESET_BOLO 4
#define RESET_PLAIN 0x11
#define ONOFF_SWDL 7
#define SWDL_ON 7
#define SWDL_OFF 8
#define ONOFF_SPECIAL 0x0c
#define SPECIAL_BOLO 6
#define PRES_DOMAIN_SWDL 3
#define ID_APP_VERSION 0x10
#define ID_BOLO_VERSION 0x11
#define ID_HW_INDEX 0x12
#define ROUTINE_CRC 0xe1
#define FKT_SW_APPL 0xd02
#define FKT_BOOTLOADER 0xd03
#define OP_GET 1
#define HW_INDEX 41
#define MU_VARIANT 9307
#define REBOOT_MS 600
#define MU_RESET_MS 500
#define ERASE_MS_PER_4K 20
#define PROGRAM_MS 4
#define AREA_MAX (4 * 1024 * 1024)

enum {
    KWP_SESSION = 0x10,
    KWP_RESET = 0x11,
    KWP_READ_ID = 0x1a,
    KWP_READ_LOCAL = 0x21,
    KWP_ROUTINE = 0x31,
    KWP_DOWNLOAD = 0x34,
    KWP_TRANSFER = 0x36,
    KWP_EXIT = 0x37,
    KWP_WRITE_LOCAL = 0x3b,
    KWP_READY = 0x41,
    KWP_NEGATIVE = 0x7f,
};

static const struct {
    uint32_t crc;
    uint16_t version;
} known_images[] = {
    { 0x3bfd964e, 1546 },
    { 0xab697ba6, 789 },
};

struct MMI3GIOCSwdl {
    MMI3GIOC *ioc;
    QEMUTimer *mode_timer, *reply_timer, *mu_reset_timer;
    bool bolo, want_bolo, ch_open, ready_sent, swdl_req, swdl_boot;
    uint8_t sh4_swdl, sh4_reset;
    uint16_t app_version, bolo_version;
    uint8_t type;
    uint32_t addr, size, written;
    uint8_t *area;
    uint8_t reply[16];
    unsigned reply_len;
};

static void swdl_send(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n)
{
    uint8_t f[64];

    f[0] = n;
    memcpy(f + 1, p, n);
    mmi3g_ioc_send(s->ioc, CH_SWDL_IOC, f, n + 1);
}

static void swdl_reply_later(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n,
                             int64_t ms)
{
    memcpy(s->reply, p, n);
    s->reply_len = n;
    timer_mod(s->reply_timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + ms);
}

static void swdl_reply(void *opaque)
{
    MMI3GIOCSwdl *s = opaque;

    swdl_send(s, s->reply, s->reply_len);
}

static void swdl_ready(MMI3GIOCSwdl *s)
{
    static const uint8_t ready[] = { KWP_READY };

    if (s->bolo && s->ch_open && !s->ready_sent) {
        s->ready_sent = true;
        swdl_send(s, ready, sizeof(ready));
    }
}

static void swdl_mode(void *opaque)
{
    MMI3GIOCSwdl *s = opaque;

    if (s->bolo != s->want_bolo) {
        s->bolo = s->want_bolo;
        s->ready_sent = false;
        qemu_log_mask(LOG_UNIMP, "ioc-swdl: %s\n",
                      s->bolo ? "bootloader running" : "application running");
    }
    swdl_ready(s);
}

static void swdl_reboot(MMI3GIOCSwdl *s, bool bolo)
{
    s->want_bolo = bolo;
    timer_mod(s->mode_timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) +
              REBOOT_MS);
}

static void swdl_verified(MMI3GIOCSwdl *s)
{
    uint32_t crc = crc32(0, s->area, s->size);

    for (unsigned i = 0; i < ARRAY_SIZE(known_images); i++) {
        if (known_images[i].crc == crc) {
            if (s->type == 1) {
                s->bolo_version = known_images[i].version;
            } else {
                s->app_version = known_images[i].version;
            }
        }
    }
    qemu_log_mask(LOG_UNIMP, "ioc-swdl: image %#x+%#x type %u crc %08x\n",
                  s->addr, s->size, s->type, crc);
}

static void swdl_kwp(MMI3GIOCSwdl *s, const uint8_t *m, unsigned n)
{
    uint8_t r[8] = { m[0] + 0x40 };
    bool ok;

    switch (m[0]) {
    case KWP_SESSION:
        r[1] = n > 1 ? m[1] : 0;
        swdl_send(s, r, 2);
        break;
    case KWP_DOWNLOAD:
        if (n < 10) {
            break;
        }
        s->addr = ldl_be_p(m) & 0xffffff;
        s->type = m[4];
        s->size = ldl_be_p(m + 5) & 0xffffff;
        s->written = 0;
        r[3] = s->size && s->size <= AREA_MAX;
        if (r[3]) {
            g_free(s->area);
            s->area = g_malloc(s->size);
            memset(s->area, 0xff, s->size);
        }
        swdl_reply_later(s, r, 4, 1 + ERASE_MS_PER_4K *
                         DIV_ROUND_UP(s->size, 4096));
        break;
    case KWP_TRANSFER:
        r[3] = s->area && s->written + n - 1 <= s->size;
        if (r[3]) {
            memcpy(s->area + s->written, m + 1, n - 1);
            s->written += n - 1;
        }
        swdl_reply_later(s, r, 4, PROGRAM_MS);
        break;
    case KWP_EXIT:
        swdl_send(s, r, 1);
        break;
    case KWP_ROUTINE:
        r[1] = n > 1 ? m[1] : 0;
        ok = s->area && s->written == s->size;
        if (ok) {
            swdl_verified(s);
        }
        r[2] = r[1] == ROUTINE_CRC ? !ok : ok;
        swdl_send(s, r, 3);
        break;
    case KWP_READ_ID:
    case KWP_WRITE_LOCAL:
        r[1] = n > 1 ? m[1] : 0;
        swdl_send(s, r, 2);
        break;
    case KWP_RESET:
        swdl_send(s, r, 1);
        swdl_reboot(s, false);
        break;
    case KWP_READ_LOCAL:
        r[1] = n > 1 ? m[1] : 0;
        memcpy(r + 2, "V850", 4);
        swdl_send(s, r, 6);
        break;
    default:
        r[0] = KWP_NEGATIVE;
        r[1] = m[0];
        r[2] = 0x11;
        swdl_send(s, r, 3);
        break;
    }
}

void mmi3g_ioc_swdl_rx(MMI3GIOCSwdl *s, uint8_t ch, const uint8_t *p,
                       unsigned n)
{
    if (ch != CH_SWDL_IOC || !s->bolo || n < 2 || p[0] < 2) {
        return;
    }
    swdl_kwp(s, p + 1, MIN(n, p[0]) - 1);
}

void mmi3g_ioc_swdl_open(MMI3GIOCSwdl *s, uint8_t ch, uint8_t clients)
{
    if (ch != CH_SWDL_IOC) {
        return;
    }
    s->ch_open = clients != 0;
    if (!s->ch_open) {
        s->ready_sent = false;
    }
    swdl_ready(s);
}

static void swdl_mu_reset(void *opaque)
{
    MMI3GIOCSwdl *s = opaque;

    s->swdl_boot = s->swdl_req;
    qemu_log_mask(LOG_UNIMP, "ioc-swdl: resetting the MU\n");
    qemu_system_reset_request(SHUTDOWN_CAUSE_GUEST_RESET);
}

void mmi3g_ioc_swdl_onoff(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n,
                          uint8_t *st)
{
    if (n > ONOFF_RESET && p[ONOFF_RESET] != s->sh4_reset) {
        s->sh4_reset = p[ONOFF_RESET];
        if (s->sh4_reset == RESET_BOLO && !s->want_bolo) {
            swdl_reboot(s, true);
        }
        if (s->sh4_reset == RESET_PLAIN && s->swdl_req) {
            s->swdl_req = s->swdl_boot = false;
            qemu_log_mask(LOG_UNIMP, "ioc-swdl: SWDL mode ended\n");
        }
        if (s->sh4_reset == RESET_REQ || s->sh4_reset == RESET_BOLO ||
            s->sh4_reset == RESET_PLAIN) {
            timer_mod(s->mu_reset_timer,
                      qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + MU_RESET_MS);
        }
    }
    if (n > ONOFF_SWDL && p[ONOFF_SWDL] != s->sh4_swdl) {
        s->sh4_swdl = p[ONOFF_SWDL];
        if (s->sh4_swdl == SWDL_ON && !s->swdl_req) {
            s->swdl_req = true;
            qemu_log_mask(LOG_UNIMP, "ioc-swdl: SWDL mode requested\n");
        } else if (s->sh4_swdl == SWDL_OFF && s->swdl_req) {
            s->swdl_req = s->swdl_boot = false;
            qemu_log_mask(LOG_UNIMP, "ioc-swdl: SWDL mode ended\n");
        }
    }
    if (s->swdl_boot) {
        st[ONOFF_KEY] = KEY_SWDL;
    }
    if (s->bolo) {
        st[ONOFF_SPECIAL] = SPECIAL_BOLO;
        stw_be_p(st + 8, s->bolo_version);
    }
}

bool mmi3g_ioc_swdl_presctrl(MMI3GIOCSwdl *s, const uint8_t *p, uint8_t *r)
{
    if (p[0] != PRES_DOMAIN_SWDL) {
        return false;
    }
    switch (p[3]) {
    case ID_APP_VERSION:
        stw_be_p(r + 4, s->app_version);
        return true;
    case ID_BOLO_VERSION:
        stw_be_p(r + 4, s->bolo_version);
        return true;
    case ID_HW_INDEX:
        r[4] = (HW_INDEX + 90) / 10 << 4 | (HW_INDEX + 90) % 10;
        stw_be_p(r + 5, MU_VARIANT);
        return true;
    }
    return false;
}

bool mmi3g_ioc_swdl_fblock(MMI3GIOCSwdl *s, uint16_t fkt, uint8_t op,
                           uint8_t *r, unsigned *n)
{
    static const uint8_t app_date[] = { 12, 3, 10 };

    if (op != OP_GET) {
        return false;
    }
    switch (fkt) {
    case FKT_SW_APPL:
        stw_be_p(r, s->app_version);
        memcpy(r + 2, app_date, sizeof(app_date));
        *n = 2 + sizeof(app_date);
        return true;
    case FKT_BOOTLOADER:
        r[0] = s->bolo_version >> 8;
        stw_be_p(r + 1, s->bolo_version & 0xff);
        *n = 3;
        return true;
    }
    return false;
}

void mmi3g_ioc_swdl_control(MMI3GIOCSwdl *s, const uint8_t *p, unsigned n)
{
    g_autofree char *cmd = g_strndup((const char *)p, n);
    g_auto(GStrv) args = g_strsplit_set(cmd, " \n", -1);

    for (char **a = args; *a; a++) {
        unsigned long v;

        if (g_str_has_prefix(*a, "app=") && !qemu_strtoul(*a + 4, NULL, 0, &v)) {
            s->app_version = v;
        } else if (!strcmp(*a, "swdl")) {
            s->swdl_req = s->swdl_boot = true;
        } else if (g_str_has_prefix(*a, "bolo=") &&
                   !qemu_strtoul(*a + 5, NULL, 0, &v)) {
            s->bolo_version = v;
        }
    }
}

void mmi3g_ioc_swdl_reset(MMI3GIOCSwdl *s)
{
    timer_del(s->reply_timer);
    timer_del(s->mu_reset_timer);
    s->ch_open = false;
    s->ready_sent = false;
    s->sh4_swdl = 0;
    s->sh4_reset = 0;
}

MMI3GIOCSwdl *mmi3g_ioc_swdl_new(MMI3GIOC *ioc)
{
    MMI3GIOCSwdl *s = g_new0(MMI3GIOCSwdl, 1);

    s->ioc = ioc;
    s->app_version = 1590;
    s->bolo_version = 789;
    s->mode_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, swdl_mode, s);
    s->reply_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, swdl_reply, s);
    s->mu_reset_timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, swdl_mu_reset, s);
    return s;
}
