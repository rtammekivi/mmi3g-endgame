/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/timer.h"
#include "hw/core/irq.h"
#include "hw/core/sysbus.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "hw/char/serial-mm.h"
#include "hw/char/serial.h"
#include "qapi/error.h"
#include "system/memory.h"
#include "hw/sh4/mmi3g.h"

#define UART_CLOCK 66000000
#define TX_DONE_NS 200000

#define LCR_DLAB 0x80
#define LSR_DR 0x01
#define LSR_TEMT 0x40

#define ST_RX 0x01
#define ST_TX 0x08
#define ST_RX_TIMEOUT 0x10
#define ST_TX_LOW 0x20

static const uint8_t uart_id[8] = { 0x0e, 2, 2, 1, 0x08, 0x51, 0x1a, 0 };

struct MMI3GFPGAUart {
    SerialMM *smm;
    MemoryRegion thr, status, id;
    QEMUTimer *tx_timer;
    qemu_irq tx_irq;
    bool tx_done;
    uint8_t idx;
};

static MemoryRegion *uart_regs(MMI3GFPGAUart *u)
{
    return sysbus_mmio_get_region(SYS_BUS_DEVICE(u->smm), 0);
}

static uint64_t uart_fwd_read(MMI3GFPGAUart *u, hwaddr reg, unsigned size)
{
    uint64_t v = 0;

    memory_region_dispatch_read(uart_regs(u), reg, &v, size_memop(size),
                                MEMTXATTRS_UNSPECIFIED);
    return v;
}

static void uart_fwd_write(MMI3GFPGAUart *u, hwaddr reg, uint64_t val,
                           unsigned size)
{
    memory_region_dispatch_write(uart_regs(u), reg, val, size_memop(size),
                                 MEMTXATTRS_UNSPECIFIED);
}

static void uart_tx_update(MMI3GFPGAUart *u)
{
    qemu_set_irq(u->tx_irq, u->tx_done && (u->smm->serial.ier & ST_TX));
}

static void uart_tx_timer(void *opaque)
{
    MMI3GFPGAUart *u = opaque;

    if (!(u->smm->serial.lsr & LSR_TEMT)) {
        timer_mod(u->tx_timer,
                  qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + TX_DONE_NS);
        return;
    }
    u->tx_done = true;
    uart_tx_update(u);
}

static uint64_t uart_thr_read(void *opaque, hwaddr addr, unsigned size)
{
    return uart_fwd_read(opaque, addr, size);
}

static void uart_thr_write(void *opaque, hwaddr addr, uint64_t val,
                           unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    uart_fwd_write(u, addr, val, size);
    if (!(u->smm->serial.lcr & LCR_DLAB)) {
        u->tx_done = false;
        uart_tx_update(u);
        timer_mod(u->tx_timer,
                  qemu_clock_get_ns(QEMU_CLOCK_VIRTUAL) + TX_DONE_NS);
    }
}

static uint64_t uart_status_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;
    SerialState *s = &u->smm->serial;
    uint64_t v = 0;

    if (size == 1) {
        return uart_fwd_read(u, 8 + addr, size);
    }
    if (s->lsr & LSR_DR) {
        v |= ST_RX;
    }
    if (u->tx_done) {
        v |= ST_TX;
    }
    return v & s->ier;
}

static void uart_status_write(void *opaque, hwaddr addr, uint64_t val,
                              unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    if (size == 1) {
        uart_fwd_write(u, 8 + addr, val, size);
        return;
    }
    if (val & (ST_TX | ST_TX_LOW)) {
        u->tx_done = false;
        uart_tx_update(u);
    }
}

static uint64_t uart_id_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    if (u->smm->serial.lcr & LCR_DLAB) {
        return u->idx < sizeof(uart_id) ? uart_id[u->idx] : 0;
    }
    return uart_fwd_read(u, 0x1c, size);
}

static void uart_id_write(void *opaque, hwaddr addr, uint64_t val,
                          unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    if (u->smm->serial.lcr & LCR_DLAB) {
        u->idx = val;
        return;
    }
    uart_fwd_write(u, 0x1c, val, size);
}

static const MemoryRegionOps uart_thr_ops = {
    .read = uart_thr_read,
    .write = uart_thr_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const MemoryRegionOps uart_status_ops = {
    .read = uart_status_read,
    .write = uart_status_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const MemoryRegionOps uart_id_ops = {
    .read = uart_id_read,
    .write = uart_id_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

MMI3GFPGAUart *mmi3g_fpga_uart_init(Object *owner, MemoryRegion *bar,
                                    hwaddr base, qemu_irq irq,
                                    qemu_irq tx_irq, Chardev *chr)
{
    MMI3GFPGAUart *u = g_new0(MMI3GFPGAUart, 1);
    DeviceState *dev = qdev_new(TYPE_SERIAL_MM);

    qdev_prop_set_uint8(dev, "regshift", 2);
    qdev_prop_set_uint32(dev, "baudbase", UART_CLOCK / 16);
    qdev_prop_set_chr(dev, "chardev", chr);
    qdev_prop_set_uint8(dev, "endianness", DEVICE_LITTLE_ENDIAN);
    sysbus_realize_and_unref(SYS_BUS_DEVICE(dev), &error_fatal);
    sysbus_connect_irq(SYS_BUS_DEVICE(dev), 0, irq);
    u->smm = SERIAL_MM(dev);
    u->tx_irq = tx_irq;
    u->tx_timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, uart_tx_timer, u);
    memory_region_add_subregion(bar, base, uart_regs(u));
    memory_region_init_io(&u->thr, owner, &uart_thr_ops, u, "fpga-uart-thr",
                          4);
    memory_region_add_subregion_overlap(bar, base, &u->thr, 1);
    memory_region_init_io(&u->status, owner, &uart_status_ops, u,
                          "fpga-uart-status", 4);
    memory_region_add_subregion_overlap(bar, base + 8, &u->status, 1);
    memory_region_init_io(&u->id, owner, &uart_id_ops, u, "fpga-uart-id", 4);
    memory_region_add_subregion_overlap(bar, base + 0x1c, &u->id, 1);
    return u;
}

void mmi3g_fpga_uart_rts_flow(MMI3GFPGAUart *u)
{
    u->smm->serial.rts_flow = true;
}

void mmi3g_fpga_uart_reset(MMI3GFPGAUart *u)
{
    timer_del(u->tx_timer);
    u->tx_done = false;
    uart_tx_update(u);
}
