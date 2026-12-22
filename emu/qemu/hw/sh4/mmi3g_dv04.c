/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/cutils.h"
#include "qemu/memalign.h"
#include "qemu/timer.h"
#include "hw/ide/ide-dev.h"
#include "hw/ide/ide-internal.h"
#include "system/block-backend.h"
#include "block/block_int.h"
#include "block/accounting.h"
#include "hw/sh4/mmi3g.h"

#define DV04_TEMP_RAW 140
#define DV04_TEMP_NORMAL 1
#define CD_FRAME 2352
#define MAX_TRACKS 99
#define DV04_BUF_SIZE (256 * (CD_FRAME + 96))
#define DV04_RETRACT_NS (10 * NANOSECONDS_PER_SECOND)
#define DV04_EJECT_NS (2 * NANOSECONDS_PER_SECOND)
#define DV04_LOAD_NS (3 * NANOSECONDS_PER_SECOND)

#define CD_VENDOR "FJ-TEN"
#define CD_PRODUCT "DVD-ROM DV-04FT1"

#define NO_SENSE 0x00
#define NOT_READY 0x02
#define ILLEGAL_REQUEST 0x05
#define UNIT_ATTENTION 0x06
#define ASC_NOT_READY 0x04
#define ASCQ_EJECTING 0x01
#define ASCQ_LOADING 0x02
#define ASC_INV_FIELD 0x24
#define ASC_LBA_OOR 0x21
#define ASC_DISC_IN_SLOT 0x3e
#define ASC_ILLEGAL_MODE 0x64

typedef struct DV04Track {
    uint32_t start;
    bool data;
} DV04Track;

typedef struct DV04 {
    char image[PATH_MAX];
    bool audio;
    int ntracks;
    DV04Track track[MAX_TRACKS];
    uint32_t leadout;
    IDEState *ide;
    QEMUTimer *retract;
    int64_t busy_until;
    uint8_t busy;
    uint8_t ascq;
    bool packet;
} DV04;

static DV04 dv04;

static bool parse_cue(DV04 *d, const char *cue, int64_t size)
{
    g_autofree char *text = NULL;
    char **lines;
    int n = 0, i;
    bool data = false;

    if (!g_file_get_contents(cue, &text, NULL, NULL)) {
        return false;
    }
    lines = g_strsplit(text, "\n", -1);
    for (i = 0; lines[i]; i++) {
        char *l = g_strstrip(lines[i]);
        int t, m, s, f;
        char type[32];

        if (sscanf(l, "TRACK %d %31s", &t, type) == 2) {
            data = strcmp(type, "AUDIO") != 0;
        } else if (sscanf(l, "INDEX 01 %d:%d:%d", &m, &s, &f) == 3 &&
                   n < MAX_TRACKS) {
            d->track[n].start = (m * 60 + s) * 75 + f;
            d->track[n].data = data;
            n++;
        }
    }
    g_strfreev(lines);
    d->ntracks = n;
    d->leadout = size / CD_FRAME;
    return n > 0;
}

static void dv04_check_medium(IDEState *s)
{
    BlockDriverState *bs = blk_bs(s->blk);
    const char *name = bs && blk_is_inserted(s->blk) ? bs->filename : "";
    g_autofree char *cue = NULL;
    const char *dot;

    if (!strcmp(name, dv04.image)) {
        return;
    }
    pstrcpy(dv04.image, sizeof(dv04.image), name);
    dv04.audio = false;
    dv04.ntracks = 0;
    if (!name[0]) {
        return;
    }
    dot = strrchr(name, '.');
    cue = g_strdup_printf("%.*s.cue", dot ? (int)(dot - name) : (int)strlen(name),
                          name);
    if (g_file_test(cue, G_FILE_TEST_EXISTS)) {
        dv04.audio = parse_cue(&dv04, cue, blk_getlength(s->blk));
    }
    qemu_log_mask(LOG_UNIMP, "dv04: medium %s%s, %d tracks\n", name,
                  dv04.audio ? " (CD-DA)" : "", dv04.ntracks);
}

static void lba_to_msf(uint8_t *p, uint32_t lba)
{
    lba += 150;
    p[0] = 0;
    p[1] = lba / (60 * 75);
    p[2] = (lba / 75) % 60;
    p[3] = lba % 75;
}

static void put_addr(uint8_t *p, uint32_t lba, bool msf)
{
    if (msf) {
        lba_to_msf(p, lba);
    } else {
        stl_be_p(p, lba);
    }
}

static uint8_t track_ctrl(int i)
{
    return 0x10 | (dv04.track[i].data ? 0x04 : 0x00);
}

static int read_toc(uint8_t *buf, int *max)
{
    bool msf = buf[1] & 2;
    int format = buf[2] & 0xf;
    int start = buf[6];
    uint8_t *p = buf + 4;
    int i;

    *max = lduw_be_p(buf + 7);
    if (!format && (buf[9] >> 6)) {
        format = buf[9] >> 6;
    }
    switch (format) {
    case 0:
        if (start > dv04.ntracks && start != 0xaa) {
            return -1;
        }
        memset(buf, 0, 4 + 8 * (dv04.ntracks + 1));
        for (i = 0; i < dv04.ntracks; i++) {
            if (i + 1 < start) {
                continue;
            }
            p[1] = track_ctrl(i);
            p[2] = i + 1;
            put_addr(p + 4, dv04.track[i].start, msf);
            p += 8;
        }
        p[1] = 0x10;
        p[2] = 0xaa;
        put_addr(p + 4, dv04.leadout, msf);
        p += 8;
        break;
    case 1:
        memset(buf, 0, 12);
        p[1] = track_ctrl(0);
        p[2] = 1;
        put_addr(p + 4, dv04.track[0].start, msf);
        p += 8;
        break;
    case 2:
        memset(buf, 0, 4 + 11 * (dv04.ntracks + 3));
        for (i = 0; i < 3; i++) {
            p[0] = 1;
            p[1] = track_ctrl(i == 2 ? 0 : (i ? dv04.ntracks - 1 : 0));
            p[3] = 0xa0 + i;
            if (i == 0) {
                p[8] = 1;
            } else if (i == 1) {
                p[8] = dv04.ntracks;
            } else {
                lba_to_msf(p + 7, dv04.leadout);
            }
            p += 11;
        }
        for (i = 0; i < dv04.ntracks; i++) {
            p[0] = 1;
            p[1] = track_ctrl(i);
            p[3] = i + 1;
            lba_to_msf(p + 7, dv04.track[i].start);
            p += 11;
        }
        break;
    default:
        return -1;
    }
    stw_be_p(buf, p - buf - 2);
    buf[2] = 1;
    buf[3] = format == 0 ? dv04.ntracks : 1;
    return p - buf;
}

static int read_cd(IDEState *s, uint8_t *buf, int *max)
{
    uint32_t lba = ldl_be_p(buf + 2);
    uint32_t n = (buf[6] << 16) | (buf[7] << 8) | buf[8];
    int sub = (buf[10] & 7) == 1 ? 96 : (buf[10] & 7) == 2 ? 16 : 0;
    int user = (buf[9] & 0xf8) ? CD_FRAME : 0;
    int per = user + sub;
    uint32_t i;

    if (buf[0] == 0xb9) {
        uint32_t end = (buf[6] * 60 + buf[7]) * 75 + buf[8] - 150;

        lba = (buf[3] * 60 + buf[4]) * 75 + buf[5] - 150;
        n = end > lba ? end - lba : 0;
    }
    if (lba + n > dv04.leadout) {
        return -ASC_LBA_OOR;
    }
    if (!per || !n) {
        *max = 0;
        return 0;
    }
    if ((uint64_t)n * per > s->io_buffer_total_len - 4) {
        qemu_log_mask(LOG_UNIMP, "dv04: READ CD of %u sectors\n", n);
        return -ASC_INV_FIELD;
    }
    for (i = 0; i < n; i++) {
        uint8_t *p = buf + i * per;

        if (user && blk_pread(s->blk, (int64_t)(lba + i) * CD_FRAME, CD_FRAME,
                              p, 0) < 0) {
            memset(p, 0, CD_FRAME);
        }
        memset(p + user, 0, sub);
    }
    *max = n * per;
    return n * per;
}

static int read_subchannel(uint8_t *buf, int *max)
{
    int format = buf[3];
    bool msf = buf[1] & 2;

    *max = lduw_be_p(buf + 7);
    memset(buf, 0, 16);
    buf[1] = 0x15;
    if (!(buf[2] & 0x40) || format != 1) {
        return 4;
    }
    buf[3] = 12;
    buf[4] = 1;
    buf[5] = track_ctrl(0);
    buf[6] = 1;
    buf[7] = 1;
    put_addr(buf + 8, dv04.track[0].start, msf);
    put_addr(buf + 12, 0, msf);
    return 16;
}

static void dv04_set_busy(uint8_t ascq, int64_t ns)
{
    dv04.busy = ascq;
    dv04.busy_until = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + ns;
}

static uint8_t dv04_busy(void)
{
    if (dv04.busy &&
        qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) >= dv04.busy_until) {
        dv04.busy = 0;
    }
    return dv04.busy;
}

static bool dv04_busy_allowed(uint8_t cmd)
{
    switch (cmd) {
    case 0x03:
    case 0x12:
    case 0x1b:
    case 0x46:
    case 0x4a:
    case 0x5a:
    case 0xbd:
        return true;
    }
    return false;
}

static void dv04_load(IDEState *s)
{
    timer_del(dv04.retract);
    blk_eject(s->blk, false);
    s->tray_open = false;
    s->cdrom_changed = 2;
    s->events.new_media = true;
    s->events.eject_request = false;
    dv04_set_busy(ASCQ_LOADING, DV04_LOAD_NS);
}

static void dv04_retract(void *opaque)
{
    IDEState *s = dv04.ide;

    if (!s->tray_open || !blk_is_inserted(s->blk)) {
        return;
    }
    dv04_load(s);
    qemu_log_mask(LOG_UNIMP, "dv04: disc pulled back from the slot\n");
}

static int dv04_hook(IDEState *s, uint8_t *buf, int *max)
{
    bool in_slot = s->tray_open && blk_is_inserted(s->blk);
    uint8_t busy = dv04_busy();
    int r;

    dv04_check_medium(s);
    if (busy && !dv04_busy_allowed(buf[0])) {
        ide_atapi_cmd_error(s, NOT_READY, ASC_NOT_READY);
        dv04.ascq = busy;
        return -2;
    }
    switch (buf[0]) {
    case 0x03:
        *max = buf[4];
        memset(buf, 0, 20);
        buf[0] = 0xf0;
        buf[2] = s->sense_key;
        buf[7] = 12;
        buf[12] = s->asc;
        if (s->sense_key == NOT_READY && s->asc == ASC_NOT_READY) {
            buf[13] = dv04.ascq;
        } else if (busy && !s->sense_key) {
            buf[2] = NOT_READY;
            buf[12] = ASC_NOT_READY;
            buf[13] = busy;
        } else if (in_slot && !s->sense_key) {
            buf[2] = NOT_READY;
            buf[12] = ASC_DISC_IN_SLOT;
        }
        buf[18] = DV04_TEMP_RAW;
        buf[19] = DV04_TEMP_NORMAL;
        if (s->sense_key == 0x06) {
            s->sense_key = 0;
        }
        return 20;
    case 0x1b:
        if ((buf[4] & 0xf3) == 0x02) {
            timer_mod(dv04.retract, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                      DV04_RETRACT_NS);
            dv04_set_busy(ASCQ_EJECTING, DV04_EJECT_NS);
        } else if ((buf[4] & 0xf3) == 0x03 && in_slot) {
            dv04_load(s);
            ide_atapi_cmd_ok(s);
            return -2;
        }
        return -1;
    case 0x00:
        if (in_slot) {
            ide_atapi_cmd_error(s, NOT_READY, ASC_DISC_IN_SLOT);
            return -2;
        }
        return -1;
    }
    if (!dv04.audio || s->tray_open || (s->sense_key == 0x06) ||
        s->cdrom_changed) {
        return -1;
    }
    switch (buf[0]) {
    case 0x43:
        r = read_toc(buf, max);
        break;
    case 0xbe:
    case 0xb9:
        r = read_cd(s, buf, max);
        break;
    case 0x42:
        r = read_subchannel(buf, max);
        break;
    case 0x25:
        stl_be_p(buf, dv04.leadout - 1);
        stl_be_p(buf + 4, 2048);
        *max = 8;
        return 8;
    case 0x28:
    case 0xa8:
        ide_atapi_cmd_error(s, ILLEGAL_REQUEST, ASC_ILLEGAL_MODE);
        return -2;
    default:
        return -1;
    }
    if (r < -2) {
        ide_atapi_cmd_error(s, ILLEGAL_REQUEST, -r);
        return -2;
    }
    if (r == -1) {
        ide_atapi_cmd_error(s, ILLEGAL_REQUEST, ASC_INV_FIELD);
        return -2;
    }
    if (r == 0 && *max == 0) {
        ide_atapi_cmd_ok(s);
        return -2;
    }
    return r;
}

static void dv04_dma_cb(void *opaque, int ret)
{
    IDEState *s = opaque;

    if (s->io_buffer_size > 0) {
        s->packet_transfer_size -= s->io_buffer_size;
        if (s->bus->dma->ops->rw_buf(s->bus->dma, 1) == 0) {
            goto eot;
        }
    }
    if (s->packet_transfer_size <= 0) {
        s->status = READY_STAT | SEEK_STAT;
        s->nsector = (s->nsector & ~7) | ATAPI_INT_REASON_IO |
                     ATAPI_INT_REASON_CD;
        ide_bus_set_irq(s->bus);
    }
eot:
    if (ret < 0) {
        block_acct_failed(blk_get_stats(s->blk), &s->acct);
    } else {
        block_acct_done(blk_get_stats(s->blk), &s->acct);
    }
    ide_set_inactive(s, false);
}

static void dv04_reply(IDEState *s, int size, int max_size)
{
    if (size > max_size) {
        size = max_size;
    }
    s->lba = -1;
    s->packet_transfer_size = size;
    s->io_buffer_size = size;
    s->elementary_transfer_size = 0;

    if (s->atapi_dma) {
        block_acct_start(blk_get_stats(s->blk), &s->acct, size,
                         BLOCK_ACCT_READ);
        s->status = READY_STAT | SEEK_STAT | DRQ_STAT;
        ide_start_dma(s, dv04_dma_cb);
    } else {
        s->status = READY_STAT | SEEK_STAT;
        s->io_buffer_index = 0;
        ide_atapi_cmd_reply_end(s);
    }
}

static void padstr8(uint8_t *buf, int size, const char *src)
{
    for (int i = 0; i < size; i++) {
        buf[i] = *src ? *src++ : ' ';
    }
}

static void dv04_inquiry(IDEState *s, uint8_t *buf)
{
    int max = buf[4];

    if (!s->atapi_dma && !(s->lcyl | (s->hcyl << 8))) {
        ide_abort_command(s);
        return;
    }
    buf[0] = 0x05;
    buf[1] = 0x80;
    buf[2] = 0x00;
    buf[3] = 0x21;
    buf[4] = 31;
    buf[5] = 0;
    buf[6] = 0;
    buf[7] = 0;
    padstr8(buf + 8, 8, CD_VENDOR);
    padstr8(buf + 16, 16, CD_PRODUCT);
    padstr8(buf + 32, 4, s->version);
    dv04_reply(s, 36, max);
}

static void dv04_cmd(IDEState *s)
{
    uint8_t *buf = s->io_buffer;
    int max = 0;
    int len = dv04_hook(s, buf, &max);

    if (len >= 0) {
        dv04_reply(s, len, max);
    }
    if (len != -1) {
        return;
    }
    if (buf[0] == 0x12 && !(buf[1] & 1)) {
        dv04_inquiry(s, buf);
        return;
    }
    ide_atapi_cmd(s);
}

bool mmi3g_dv04_data_write(IDEState *s, uint32_t val)
{
    uint8_t *p = s->data_ptr;

    if (s != dv04.ide || !(s->status & DRQ_STAT) || s->io8 ||
        s->end_transfer_func != ide_atapi_cmd || p + 2 != s->data_end) {
        return false;
    }
    *(uint16_t *)p = le16_to_cpu(val);
    s->data_ptr = p + 2;
    s->status &= ~DRQ_STAT;
    dv04_cmd(s);
    return true;
}

void mmi3g_dv04_command(IDEState *s, uint8_t cmd)
{
    if (s != dv04.ide) {
        return;
    }
    if (dv04.packet && s->status == (READY_STAT | SEEK_STAT) && !s->error &&
        (s->nsector & 7) == (ATAPI_INT_REASON_IO | ATAPI_INT_REASON_CD) &&
        s->end_transfer_func == ide_transfer_stop &&
        s->sense_key != UNIT_ATTENTION) {
        s->sense_key = NO_SENSE;
        s->asc = 0;
    }
    dv04.packet = cmd == WIN_PACKETCMD;
}

static void dv04_change_cb(void *opaque, bool load, Error **errp)
{
    IDEState *s = opaque;
    uint64_t nb_sectors;

    s->tray_open = !load;
    blk_get_geometry(s->blk, &nb_sectors);
    s->nb_sectors = nb_sectors;
    s->cdrom_changed = 1;
    s->events.new_media = true;
    s->events.eject_request = false;
}

static void dv04_eject_request_cb(void *opaque, bool force)
{
    IDEState *s = opaque;

    s->events.eject_request = true;
    if (force) {
        s->tray_locked = false;
    }
    ide_bus_set_irq(s->bus);
}

static bool dv04_is_tray_open(void *opaque)
{
    return ((IDEState *)opaque)->tray_open;
}

static bool dv04_is_medium_locked(void *opaque)
{
    return ((IDEState *)opaque)->tray_locked;
}

static const BlockDevOps dv04_block_ops = {
    .change_media_cb = dv04_change_cb,
    .eject_request_cb = dv04_eject_request_cb,
    .is_tray_open = dv04_is_tray_open,
    .is_medium_locked = dv04_is_medium_locked,
};

void mmi3g_dv04_attach(IDEState *s)
{
    blk_set_dev_ops(s->blk, &dv04_block_ops, s);
    dv04.ide = s;
    qemu_vfree(s->io_buffer);
    s->io_buffer_total_len = DV04_BUF_SIZE + 4;
    s->io_buffer = qemu_memalign(2048, s->io_buffer_total_len);
    memset(s->io_buffer, 0, s->io_buffer_total_len);
    if (!dv04.retract) {
        dv04.retract = timer_new_ns(QEMU_CLOCK_VIRTUAL, dv04_retract, NULL);
    }
}
