/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "hw/i2c/i2c.h"
#include "hw/core/qdev-properties.h"
#include "hw/sh4/mmi3g.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(ADV7180State, ADV7180)

#define REG_CTRL 0x0e
#define REG_PWR_MAN 0x0f
#define REG_STATUS1 0x10
#define REG_IDENT 0x11
#define REG_STATUS2 0x12
#define REG_STATUS3 0x13
#define CTRL_SUB_IRQ 0x20
#define PWR_MAN_RES 0x80
#define IDENT_7180 0x1b
#define STATUS1_LOCKED 0x05
#define STATUS3_NTSC 0x41

struct ADV7180State {
    I2CSlave parent_obj;

    uint8_t main[256], sub[256];
    uint8_t ptr;
    bool have_ptr;
    char *camera;
};

static const struct {
    uint8_t reg, val;
} main_defaults[] = {
    { 0x01, 0xc8 }, { 0x03, 0x0c }, { 0x04, 0x45 }, { 0x07, 0x7f },
    { 0x08, 0x80 }, { 0x0c, 0x36 }, { 0x0d, 0x7c }, { 0x14, 0x12 },
    { 0x17, 0x01 }, { 0x18, 0x93 }, { 0x19, 0xf1 }, { 0x1d, 0x40 },
    { 0x27, 0x58 }, { 0x2b, 0xe1 }, { 0x2c, 0xae }, { 0x2d, 0xf4 },
    { 0x2f, 0xf0 }, { 0x31, 0x12 }, { 0x32, 0x41 }, { 0x33, 0x84 },
    { 0x35, 0x02 }, { 0x37, 0x01 }, { 0x38, 0x80 }, { 0x39, 0xc0 },
    { 0x3a, 0x10 }, { 0x3d, 0xb2 }, { 0x41, 0x01 }, { 0x4d, 0xef },
    { 0x4e, 0x08 }, { 0x50, 0x08 }, { 0x51, 0x24 }, { 0xb2, 0x1c },
    { 0xdc, 0xac }, { 0xdd, 0x4c }, { 0xe1, 0x80 }, { 0xe2, 0x80 },
    { 0xe3, 0x80 }, { 0xe4, 0x80 }, { 0xe5, 0x25 }, { 0xe6, 0x04 },
    { 0xe7, 0x63 }, { 0xe8, 0x65 }, { 0xe9, 0x14 }, { 0xea, 0x63 },
    { 0xeb, 0x55 }, { 0xec, 0x55 }, { 0xf4, 0x15 }, { 0xf9, 0x03 },
    { 0xfb, 0x40 }, { 0xfc, 0x04 },
}, sub_defaults[] = {
    { 0x40, 0x10 }, { 0x60, 0x88 }, { 0x61, 0x10 }, { 0x62, 0x15 },
    { 0x63, 0x2a },
};

static void adv7180_reset_regs(ADV7180State *s)
{
    memset(s->main, 0, sizeof(s->main));
    memset(s->sub, 0, sizeof(s->sub));
    for (unsigned i = 0; i < ARRAY_SIZE(main_defaults); i++) {
        s->main[main_defaults[i].reg] = main_defaults[i].val;
    }
    for (unsigned i = 0; i < ARRAY_SIZE(sub_defaults); i++) {
        s->sub[sub_defaults[i].reg] = sub_defaults[i].val;
    }
    s->main[REG_IDENT] = IDENT_7180;
    if (s->camera) {
        s->main[REG_STATUS1] = STATUS1_LOCKED;
        s->main[REG_STATUS3] = STATUS3_NTSC;
    }
    s->ptr = 0;
}

static uint8_t *adv7180_reg(ADV7180State *s, uint8_t reg)
{
    bool sub = (s->main[REG_CTRL] & CTRL_SUB_IRQ) && reg >= 0x40;

    return sub ? &s->sub[reg] : &s->main[reg];
}

static int adv7180_event(I2CSlave *i2c, enum i2c_event event)
{
    ADV7180State *s = ADV7180(i2c);

    if (event == I2C_START_SEND) {
        s->have_ptr = false;
    }
    return 0;
}

static int adv7180_send(I2CSlave *i2c, uint8_t data)
{
    ADV7180State *s = ADV7180(i2c);

    if (!s->have_ptr) {
        s->ptr = data;
        s->have_ptr = true;
        return 0;
    }
    qemu_log_mask(LOG_UNIMP, "adv7180: [0x%02x] = 0x%02x\n", s->ptr, data);
    switch (s->ptr) {
    case REG_STATUS1:
    case REG_IDENT:
    case REG_STATUS2:
    case REG_STATUS3:
        break;
    case REG_PWR_MAN:
        if (data & PWR_MAN_RES) {
            adv7180_reset_regs(s);
            return 0;
        }
        /* fallthrough */
    default:
        *adv7180_reg(s, s->ptr) = data;
    }
    s->ptr++;
    return 0;
}

static uint8_t adv7180_recv(I2CSlave *i2c)
{
    ADV7180State *s = ADV7180(i2c);
    uint8_t v = *adv7180_reg(s, s->ptr);

    qemu_log_mask(LOG_UNIMP, "adv7180: [0x%02x] -> 0x%02x\n", s->ptr, v);
    s->ptr++;
    return v;
}

static void adv7180_reset(DeviceState *dev)
{
    adv7180_reset_regs(ADV7180(dev));
}

const char *adv7180_camera(DeviceState *dev)
{
    return ADV7180(dev)->camera;
}

static const Property adv7180_props[] = {
    DEFINE_PROP_STRING("camera", ADV7180State, camera),
};

static void adv7180_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);
    I2CSlaveClass *k = I2C_SLAVE_CLASS(klass);

    device_class_set_legacy_reset(dc, adv7180_reset);
    device_class_set_props(dc, adv7180_props);
    k->event = adv7180_event;
    k->send = adv7180_send;
    k->recv = adv7180_recv;
}

static const TypeInfo adv7180_types[] = {
    {
        .name          = TYPE_ADV7180,
        .parent        = TYPE_I2C_SLAVE,
        .instance_size = sizeof(ADV7180State),
        .class_init    = adv7180_class_init,
    },
};

DEFINE_TYPES(adv7180_types)
