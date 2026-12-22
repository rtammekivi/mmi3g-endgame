/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/fifo8.h"
#include "hw/core/irq.h"
#include "hw/i2c/i2c.h"
#include "system/memory.h"
#include "hw/sh4/mmi3g.h"

#define REG_INT_ENABLE 0x00
#define REG_INT_STATUS 0x04
#define REG_CMD0 0x08
#define REG_CMD1 0x0c
#define REG_TX_LEN 0x10
#define REG_RX_LEN 0x14
#define REG_TX_BUF 0x18
#define REG_RX_BUF 0x1c
#define REG_TX_FIFO 0x2c
#define REG_RX_FIFO 0x30
#define REG_VERSION 0x34

#define CMD0_RX_READY 0x04
#define CMD0_TX_READY 0x10
#define CMD0_START 0x20
#define CMD0_NACK 0x40

#define FIFO_SIZE 256
#define FIFO_REPORTED 64

struct MMI3GFpgaI2C {
    MemoryRegion mmio;
    I2CBus *bus;
    qemu_irq irq;
    uint32_t int_enable, int_status, cmd0, cmd1, tx_len, rx_len;
    Fifo8 tx, rx;
};

static void i2c_update(MMI3GFpgaI2C *s)
{
    qemu_set_irq(s->irq, s->int_status != 0);
}

static void i2c_transfer(MMI3GFpgaI2C *s)
{
    uint8_t addr;
    bool nack = false;

    fifo8_reset(&s->rx);
    if (fifo8_is_empty(&s->tx)) {
        return;
    }
    addr = fifo8_pop(&s->tx);
    if (addr & 1) {
        nack = i2c_start_recv(s->bus, addr >> 1);
        for (unsigned i = 0; !nack && i < s->rx_len && !fifo8_is_full(&s->rx);
             i++) {
            fifo8_push(&s->rx, i2c_recv(s->bus));
        }
    } else {
        nack = i2c_start_send(s->bus, addr >> 1);
        while (!nack && !fifo8_is_empty(&s->tx)) {
            nack = i2c_send(s->bus, fifo8_pop(&s->tx)) != 0;
        }
    }
    i2c_end_transfer(s->bus);
    fifo8_reset(&s->tx);
    s->cmd0 = (s->cmd0 & ~CMD0_NACK) | (nack ? CMD0_NACK : 0);
}

static uint64_t i2c_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFpgaI2C *s = opaque;

    switch (addr) {
    case REG_INT_ENABLE:
        return s->int_enable;
    case REG_INT_STATUS:
        return s->int_status;
    case REG_CMD0:
        return s->cmd0 | CMD0_RX_READY | CMD0_TX_READY;
    case REG_CMD1:
        return s->cmd1;
    case REG_TX_LEN:
        return s->tx_len;
    case REG_RX_LEN:
        return s->rx_len;
    case REG_RX_BUF:
        return fifo8_is_empty(&s->rx) ? 0 : fifo8_pop(&s->rx);
    case REG_TX_FIFO:
    case REG_RX_FIFO:
        return FIFO_REPORTED;
    case REG_VERSION:
        return 0;
    }
    qemu_log_mask(LOG_UNIMP, "fpga-i2c: read 0x%02" HWADDR_PRIx "\n", addr);
    return 0;
}

static void i2c_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFpgaI2C *s = opaque;

    switch (addr) {
    case REG_INT_ENABLE:
        s->int_enable = val;
        return;
    case REG_INT_STATUS:
        s->int_status = val;
        i2c_update(s);
        return;
    case REG_CMD0:
        s->cmd0 = val & ~CMD0_START;
        if (val & CMD0_START) {
            i2c_transfer(s);
            s->int_status = 1;
            i2c_update(s);
        }
        return;
    case REG_CMD1:
        s->cmd1 = val;
        return;
    case REG_TX_LEN:
        s->tx_len = val;
        return;
    case REG_RX_LEN:
        s->rx_len = val;
        return;
    case REG_TX_BUF:
        if (!fifo8_is_full(&s->tx)) {
            fifo8_push(&s->tx, val);
        }
        return;
    case REG_VERSION:
        return;
    }
    qemu_log_mask(LOG_UNIMP, "fpga-i2c: write 0x%02" HWADDR_PRIx " = 0x%"
                  PRIx64 "\n", addr, val);
}

static const MemoryRegionOps i2c_ops = {
    .read = i2c_read,
    .write = i2c_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

MMI3GFpgaI2C *mmi3g_fpga_i2c_init(Object *owner, MemoryRegion *bar,
                                  hwaddr base, qemu_irq irq, const char *name)
{
    MMI3GFpgaI2C *s = g_new0(MMI3GFpgaI2C, 1);

    s->irq = irq;
    s->bus = i2c_init_bus(DEVICE(owner), name);
    fifo8_create(&s->tx, FIFO_SIZE);
    fifo8_create(&s->rx, FIFO_SIZE);
    memory_region_init_io(&s->mmio, owner, &i2c_ops, s, name, 0x100);
    memory_region_add_subregion(bar, base, &s->mmio);
    return s;
}

I2CBus *mmi3g_fpga_i2c_bus(MMI3GFpgaI2C *s)
{
    return s->bus;
}

void mmi3g_fpga_i2c_reset(MMI3GFpgaI2C *s)
{
    s->int_enable = s->int_status = s->cmd0 = s->cmd1 = 0;
    s->tx_len = s->rx_len = 0;
    fifo8_reset(&s->tx);
    fifo8_reset(&s->rx);
    i2c_update(s);
}
