/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "hw/sh4/mmi3g.h"
#include "hw/sh4/mmi3g_nv18.h"
#include "hw/sh4/mmi3g_h264.h"

#define PME_INTR 0x200100
#define PME_INTR_EN 0x200140
#define PME_CAPTURE 0x200400
#define PME_BUF_OFFSET(i) (0x200440 + 4 * (i))
#define PME_BUF_PITCH(i) (0x200448 + 4 * (i))
#define PME_BUF_SIZE(i) (0x200450 + 4 * (i))
#define PME_ME_STATE 0x200458
#define PME_SU_STATE 0x20045c
#define PME_RM_STATE 0x200460
#define PME_LINE_BYTES 0x2004f0
#define PCRTC_GPIO_EXT 0x60081c

#define GPIO_VCAP_DSP 0x10000
#define INTR_IMAGE 0x01
#define CAPTURE_ENABLE 0x01
#define ME_DONE(i) (1u << (4 * (i)))
#define ME_OWNER(i) (1u << (16 + 4 * (i)))
#define ME_STATUS(i) ((i) ? 0x1e007000u : 0x00000fe0u)

#define FIELD_NS_60 16683350
#define FIELD_NS_50 20000000
#define LINES_525 263
#define FRAME_W 720
#define LINE_MAX (800 * 2)
#define BAR_H 24
#define ID_BYTES 40

struct NV18Video {
    MMI3GNV18 *nv;
    DeviceState *decoder;
    QEMUTimer *timer;
    int64_t due;
    bool parked;
    uint32_t intr;
    unsigned field, count;
    char *loaded;
    uint8_t *image;
    unsigned img_w, img_h;
    int logged;
};

static uint32_t reg(NV18Video *v, hwaddr a)
{
    return nv18_reg(v->nv, a);
}

static void rgb_yuv(const uint8_t *rgb, uint8_t *y, uint8_t *cb, uint8_t *cr)
{
    int r = rgb[0], g = rgb[1], b = rgb[2];

    *y = 16 + (66 * r + 129 * g + 25 * b + 128) / 256;
    *cb = 128 + (-38 * r - 74 * g + 112 * b + 128) / 256;
    *cr = 128 + (112 * r - 94 * g - 18 * b + 128) / 256;
}

static void video_load(NV18Video *v, const char *path)
{
    g_autofree char *d = NULL;
    gsize n;
    unsigned w, h, max, off;

    if (v->loaded && !strcmp(v->loaded, path)) {
        return;
    }
    g_free(v->loaded);
    g_free(v->image);
    v->loaded = g_strdup(path);
    v->image = NULL;
    if (!g_file_get_contents(path, &d, &n, NULL) ||
        sscanf(d, "P6 %u %u %u%n", &w, &h, &max, &off) != 3 ||
        max != 255 || !w || !h || off + 1 + (gsize)w * h * 3 > n) {
        qemu_log_mask(LOG_UNIMP, "nv18: camera image %s is no binary PPM\n",
                      path);
        return;
    }
    v->image = g_memdup2(d + off + 1, (gsize)w * h * 3);
    v->img_w = w;
    v->img_h = h;
}

static void video_pixel(NV18Video *v, const char *cam, unsigned x,
                        unsigned y, unsigned h, uint8_t *rgb)
{
    static const uint8_t bars[8][3] = {
        { 191, 191, 191 }, { 191, 191, 0 }, { 0, 191, 191 }, { 0, 191, 0 },
        { 191, 0, 191 }, { 191, 0, 0 }, { 0, 0, 191 }, { 0, 0, 0 },
    };
    unsigned band = (v->count / 2 * 4) % h;

    if (v->image) {
        memcpy(rgb, v->image + 3 * ((uint64_t)y * v->img_h / h * v->img_w +
                                    x * v->img_w / FRAME_W), 3);
    } else {
        memcpy(rgb, bars[x * 8 / FRAME_W], 3);
    }
    if (!strcmp(cam, "bars") && y >= band && y < band + BAR_H) {
        memset(rgb, 235, 3);
    }
}

static void dsp_line(const MMI3GPicture *pic, uint8_t *p, unsigned px,
                     unsigned y, unsigned h)
{
    unsigned py = (uint64_t)y * pic->h / h;
    const uint8_t *ly = pic->y + py * pic->stride;
    const uint8_t *lcb = pic->cb + py / 2 * pic->cstride;
    const uint8_t *lcr = pic->cr + py / 2 * pic->cstride;

    for (unsigned x = 0; x + 1 < px; x += 2) {
        unsigned sx = (uint64_t)x * pic->w / px;
        unsigned sx1 = (uint64_t)(x + 1) * pic->w / px;

        p[2 * x] = lcb[sx / 2];
        p[2 * x + 1] = ly[sx];
        p[2 * x + 2] = lcr[sx / 2];
        p[2 * x + 3] = ly[sx1];
    }
}

static void dsp_stamp(uint8_t *p, uint32_t pts, uint32_t serial,
                      uint16_t tag)
{
    static const char hex[] = "0123456789ABCDEF";

    for (unsigned k = 0; k < 8; k++) {
        p[2 * k + 1] = hex[(pts >> (4 * k)) & 0xf];
        p[2 * k + 17] = hex[(serial >> (4 * k)) & 0xf];
    }
    for (unsigned k = 0; k < 4; k++) {
        p[2 * k + 33] = hex[(tag >> (12 - 4 * k)) & 0xf];
    }
}

static void video_fill(NV18Video *v, unsigned i)
{
    bool dsp = reg(v, PCRTC_GPIO_EXT) & GPIO_VCAP_DSP;
    const char *cam = dsp ? NULL : adv7180_camera(v->decoder);
    const MMI3GPicture *pic = dsp ? mmi3g_dm642_picture() : NULL;
    uint32_t line = MIN(reg(v, PME_LINE_BYTES), LINE_MAX);
    uint32_t pitch = reg(v, PME_BUF_PITCH(i));
    uint32_t off = reg(v, PME_BUF_OFFSET(i));
    unsigned lines = line ? reg(v, PME_BUF_SIZE(i)) / line / 2 : 0;
    MemoryRegion *vram = nv18_vram(v->nv);
    uint8_t *base = memory_region_get_ram_ptr(vram);
    uint64_t size = memory_region_size(vram);

    if (cam && strcmp(cam, "bars")) {
        video_load(v, cam);
    }
    for (unsigned y = 0; y < lines; y++) {
        uint64_t o = off + (uint64_t)y * pitch;
        uint8_t *p = base + o;

        if (o + line > size) {
            break;
        }
        if (pic) {
            dsp_line(pic, p, line / 2, 2 * y + i, 2 * lines);
            if (!y && !i && line >= ID_BYTES) {
                dsp_stamp(p, 0, pic->serial, 0);
            }
            memory_region_set_dirty(vram, o, line);
            continue;
        }
        for (unsigned x = 0; x + 1 < line / 2; x += 2) {
            uint8_t y0 = 16, y1 = 16, cb = 128, cr = 128, u, w, rgb[3];

            if (cam) {
                video_pixel(v, cam, x, 2 * y + i, 2 * lines, rgb);
                rgb_yuv(rgb, &y0, &cb, &cr);
                video_pixel(v, cam, x + 1, 2 * y + i, 2 * lines, rgb);
                rgb_yuv(rgb, &y1, &u, &w);
            }
            p[2 * x] = cb;
            p[2 * x + 1] = y0;
            p[2 * x + 2] = cr;
            p[2 * x + 3] = y1;
        }
        memory_region_set_dirty(vram, o, line);
    }
    if (v->logged != 1 + dsp) {
        v->logged = 1 + dsp;
        qemu_log_mask(LOG_UNIMP, "nv18: capture field %u at 0x%x, %u lines "
                      "of %u bytes, pitch %u, %s\n", i, off, lines, line,
                      pitch, dsp ? "dm642" : cam ? cam : "free-run black");
    }
}

static int64_t field_ns(NV18Video *v)
{
    uint32_t size = reg(v, PME_BUF_SIZE(0)), line = reg(v, PME_LINE_BYTES);
    bool pal = line && size / line / 2 > LINES_525;

    return pal ? FIELD_NS_50 : FIELD_NS_60;
}

static void video_catch_up(NV18Video *v)
{
    int64_t now = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL);

    while (v->parked && v->due <= now) {
        v->due += field_ns(v);
        v->field ^= 1;
        v->count++;
    }
}

static void video_field(void *opaque)
{
    NV18Video *v = opaque;
    unsigned i = v->field;
    uint32_t me = reg(v, PME_ME_STATE), su = reg(v, PME_SU_STATE);

    v->due = qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + field_ns(v);
    v->field ^= 1;
    v->count++;
    if (!(reg(v, PME_CAPTURE) & CAPTURE_ENABLE)) {
        v->parked = true;
        return;
    }
    timer_mod(v->timer, v->due);
    if (!((me ^ su) & ME_OWNER(i))) {
        return;
    }
    video_fill(v, i);
    me = (me & ~(ME_OWNER(i) | ME_STATUS(i))) | (su & ME_OWNER(i));
    me ^= ME_DONE(i);
    nv18_set_reg(v->nv, PME_ME_STATE, me);
    v->intr |= INTR_IMAGE;
    nv18_irq_update(v->nv);
}

bool nv18_video_read(NV18Video *v, hwaddr addr, uint32_t *val)
{
    if (addr == PME_INTR) {
        *val = v->intr;
        return true;
    }
    return false;
}

bool nv18_video_write(NV18Video *v, hwaddr addr, uint32_t val)
{
    if (addr == PME_INTR) {
        v->intr &= ~val;
        nv18_irq_update(v->nv);
        return true;
    }
    if (addr == PME_CAPTURE || addr == PME_BUF_SIZE(0) ||
        addr == PME_LINE_BYTES) {
        video_catch_up(v);
    }
    if (addr == PME_CAPTURE && (val & CAPTURE_ENABLE) && v->parked) {
        v->parked = false;
        timer_mod(v->timer, v->due);
    } else if (addr == PME_CAPTURE && (val & CAPTURE_ENABLE) &&
               !timer_pending(v->timer)) {
        v->field = 0;
        timer_mod(v->timer, qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) +
                  FIELD_NS_60);
    }
    return false;
}

bool nv18_video_pending(NV18Video *v)
{
    return v->intr & reg(v, PME_INTR_EN);
}

NV18Video *nv18_video_new(MMI3GNV18 *s, DeviceState *decoder)
{
    NV18Video *v = g_new0(NV18Video, 1);

    v->nv = s;
    v->decoder = decoder;
    v->timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, video_field, v);
    return v;
}
