/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "hw/i2c/bitbang_i2c.h"
#include "hw/sh4/mmi3g.h"

#define DDC_SCL_OUT 0x20
#define DDC_SDA_OUT 0x10
#define DDC_SCL_IN 0x04
#define DDC_SDA_IN 0x08

static const uint8_t ddc_index[MMI3G_NV18_I2C_PORTS][2] = {
    { 0x36, 0x37 },
    { 0x3e, 0x3f },
    { 0x50, 0x51 },
};

typedef struct {
    I2CBus *bus;
    bitbang_i2c_interface bb;
    uint8_t drive;
    int sda;
} DDCPort;

struct MMI3GNV18I2C {
    DDCPort port[MMI3G_NV18_I2C_PORTS];
};

MMI3GNV18I2C *mmi3g_nv18_i2c_init(DeviceState *owner)
{
    MMI3GNV18I2C *s = g_new0(MMI3GNV18I2C, 1);

    for (int i = 0; i < MMI3G_NV18_I2C_PORTS; i++) {
        g_autofree char *name = g_strdup_printf("ddc%d", i);
        DDCPort *p = &s->port[i];

        p->bus = i2c_init_bus(owner, name);
        bitbang_i2c_init(&p->bb, p->bus);
        p->drive = DDC_SCL_OUT | DDC_SDA_OUT;
        p->sda = 1;
    }
    return s;
}

I2CBus *mmi3g_nv18_i2c_bus(MMI3GNV18I2C *s, int port)
{
    return s->port[port].bus;
}

static int ddc_lookup(uint8_t index, bool *drive)
{
    for (int i = 0; i < MMI3G_NV18_I2C_PORTS; i++) {
        if (index == ddc_index[i][0] || index == ddc_index[i][1]) {
            *drive = index == ddc_index[i][1];
            return i;
        }
    }
    return -1;
}

bool mmi3g_nv18_i2c_read(MMI3GNV18I2C *s, uint8_t index, uint8_t *v)
{
    bool drive;
    int i = ddc_lookup(index, &drive);
    DDCPort *p;

    if (i < 0) {
        return false;
    }
    p = &s->port[i];
    if (drive) {
        *v = p->drive;
    } else {
        *v = (p->drive & DDC_SCL_OUT ? DDC_SCL_IN : 0) |
             (p->sda ? DDC_SDA_IN : 0);
    }
    return true;
}

bool mmi3g_nv18_i2c_write(MMI3GNV18I2C *s, uint8_t index, uint8_t v)
{
    bool drive;
    int i = ddc_lookup(index, &drive);
    DDCPort *p;
    uint8_t old;

    if (i < 0) {
        return false;
    }
    if (!drive) {
        return true;
    }
    p = &s->port[i];
    old = p->drive;
    p->drive = v;
    if ((old ^ v) & DDC_SDA_OUT) {
        p->sda = bitbang_i2c_set(&p->bb, BITBANG_I2C_SDA, !!(v & DDC_SDA_OUT));
    }
    if ((old ^ v) & DDC_SCL_OUT) {
        p->sda = bitbang_i2c_set(&p->bb, BITBANG_I2C_SCL, !!(v & DDC_SCL_OUT));
    }
    return true;
}
