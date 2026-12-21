/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "qemu/fifo8.h"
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
#define IER_RDI 0x01
#define IIR_NO_INT 0x01
#define IIR_RDI 0x04
#define FCR_FE 0x01
#define FCR_RFR 0x02
#define LSR_DR 0x01
#define LSR_TEMT 0x40
#define MCR_RTS 0x02

#define REG_MCR 0x10
#define REG_LSR 0x14
#define REG_MSR 0x18
#define REG_DATA32 0x40
#define REG_WORDS 0x60

#define CAP_FIFO_COUNTER 0xc000
#define CAP_32BIT 0x1000
#define COUNT_MASK 0x3ff

#define ST_RX 0x01
#define ST_TX 0x08
#define ST_RX_TIMEOUT 0x10
#define ST_TX_LOW 0x20

static const uint8_t uart_id[8] = { 0x0e, 2, 2, 1, 0x08, 0x51, 0x1a, 0 };

struct MMI3GFPGAUart {
    SerialMM *smm;
    MemoryRegion thr, ier, status, id;
    QEMUTimer *tx_timer;
    MemoryRegion ext, data32;
    Fifo8 rx;
    qemu_irq irq, tx_irq;
    bool serial_irq, tx_done;
    uint8_t idx;
    unsigned num;
    uint16_t caps, sizes, words;
    bool used_counter, used_32bit;
    bool rts_flow;
    CharFrontend fe;
};

static MemoryRegion *uart_regs(MMI3GFPGAUart *u)
{
    return sysbus_mmio_get_region(SYS_BUS_DEVICE(u->smm), 0);
}

static void uart_irq_update(MMI3GFPGAUart *u)
{
    bool rx = !fifo8_is_empty(&u->rx) && (u->smm->serial.ier & IER_RDI);

    qemu_set_irq(u->irq, u->serial_irq || rx);
}

static void uart_serial_irq(void *opaque, int n, int level)
{
    MMI3GFPGAUart *u = opaque;

    u->serial_irq = level;
    uart_irq_update(u);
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

static bool uart_dlab(MMI3GFPGAUart *u)
{
    return u->smm->serial.lcr & LCR_DLAB;
}

static unsigned uart_rx_count(MMI3GFPGAUart *u)
{
    return fifo8_num_used(&u->rx);
}

static uint8_t uart_rx_pop(MMI3GFPGAUart *u)
{
    bool was_full = fifo8_is_full(&u->rx);
    uint8_t v;

    if (fifo8_is_empty(&u->rx)) {
        return 0;
    }
    v = fifo8_pop(&u->rx);
    uart_irq_update(u);
    if (was_full) {
        qemu_chr_fe_accept_input(&u->smm->serial.chr);
    }
    return v;
}

static unsigned uart_tx_count(MMI3GFPGAUart *u)
{
    SerialState *s = &u->smm->serial;

    return s->fcr & FCR_FE ? fifo8_num_used(&s->xmit_fifo) : 0;
}

static uint64_t uart_thr_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    if (!uart_dlab(u)) {
        return uart_rx_pop(u);
    }
    return uart_fwd_read(u, addr, size);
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

static uint64_t uart_ier_read(void *opaque, hwaddr addr, unsigned size)
{
    return uart_fwd_read(opaque, 4 + addr, size);
}

static void uart_ier_write(void *opaque, hwaddr addr, uint64_t val,
                           unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    uart_fwd_write(u, 4 + addr, val, size);
    uart_irq_update(u);
}

static uint64_t uart_status_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;
    SerialState *s = &u->smm->serial;
    uint64_t v = 0;

    if (size == 1) {
        v = uart_fwd_read(u, 8 + addr, size);
        if (!uart_dlab(u) && (v & IIR_NO_INT) && !fifo8_is_empty(&u->rx) &&
            (s->ier & IER_RDI)) {
            v = (v & ~0x0f) | IIR_RDI;
        }
        return v;
    }
    if (!fifo8_is_empty(&u->rx)) {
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
        if (!uart_dlab(u) && (val & FCR_RFR)) {
            fifo8_reset(&u->rx);
            uart_irq_update(u);
        }
        return;
    }
    if (uart_dlab(u)) {
        return;
    }
    if (val & (ST_TX | ST_TX_LOW)) {
        u->tx_done = false;
        uart_tx_update(u);
    }
}

static uint64_t uart_ext_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;
    hwaddr reg = REG_MCR + addr;
    uint64_t v;

    if (size == 1 || !u->caps || !uart_dlab(u)) {
        v = uart_fwd_read(u, reg, u->caps ? 1 : size);
        if (reg == REG_LSR && !uart_dlab(u)) {
            v = (v & ~LSR_DR) | (fifo8_is_empty(&u->rx) ? 0 : LSR_DR);
            if (size > 1) {
                v |= u->caps;
            }
        }
        return v;
    }
    switch (reg) {
    case REG_MCR:
        return MIN(uart_tx_count(u), COUNT_MASK);
    case REG_LSR:
        if (!u->used_counter) {
            u->used_counter = true;
            qemu_log_mask(LOG_UNIMP, "fpga-uart%u: FIFO counter in use\n",
                          u->num);
        }
        return MIN(uart_rx_count(u), COUNT_MASK);
    case REG_MSR:
        return u->sizes;
    }
    return 0;
}

static void uart_ext_write(void *opaque, hwaddr addr, uint64_t val,
                           unsigned size)
{
    MMI3GFPGAUart *u = opaque;
    SerialState *s = &u->smm->serial;
    uint8_t old_mcr = s->mcr;

    uart_fwd_write(u, REG_MCR + addr, val, MIN(size, 1));
    if (u->rts_flow && addr == 0 && (s->mcr & ~old_mcr & MCR_RTS)) {
        qemu_chr_fe_accept_input(&s->chr);
    }
}

static uint64_t uart_data32_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAUart *u = opaque;
    uint32_t v = 0;

    if (addr == 0) {
        if (!u->used_32bit) {
            u->used_32bit = true;
            qemu_log_mask(LOG_UNIMP, "fpga-uart%u: 32-bit access in use\n",
                          u->num);
        }
        for (unsigned i = 0; i < 4 && uart_rx_count(u); i++) {
            v |= uart_rx_pop(u) << (8 * i);
        }
        u->words = u->words ? u->words - 1 : 0;
        return v;
    }
    return addr == REG_WORDS - REG_DATA32 ? u->words : 0;
}

static void uart_data32_write(void *opaque, hwaddr addr, uint64_t val,
                              unsigned size)
{
    MMI3GFPGAUart *u = opaque;

    if (addr == REG_WORDS - REG_DATA32) {
        u->words = val;
        return;
    }
    if (addr == 0) {
        for (unsigned i = 0; i < size; i++) {
            uart_thr_write(u, 0, (val >> (8 * i)) & 0xff, 1);
        }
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

static const MemoryRegionOps uart_ier_ops = {
    .read = uart_ier_read,
    .write = uart_ier_write,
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

static const MemoryRegionOps uart_ext_ops = {
    .read = uart_ext_read,
    .write = uart_ext_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const MemoryRegionOps uart_data32_ops = {
    .read = uart_data32_read,
    .write = uart_data32_write,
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

static void uart_attach(MMI3GFPGAUart *u);

MMI3GFPGAUart *mmi3g_fpga_uart_init(Object *owner, MemoryRegion *bar,
                                    hwaddr base, qemu_irq irq,
                                    qemu_irq tx_irq, Chardev *chr,
                                    unsigned index, bool wide,
                                    unsigned fifo_log2)
{
    MMI3GFPGAUart *u = g_new0(MMI3GFPGAUart, 1);
    DeviceState *dev = qdev_new(TYPE_SERIAL_MM);

    qdev_prop_set_uint8(dev, "regshift", 2);
    qdev_prop_set_uint32(dev, "baudbase", UART_CLOCK / 16);
    qdev_prop_set_chr(dev, "chardev", chr);
    qdev_prop_set_uint8(dev, "endianness", DEVICE_LITTLE_ENDIAN);
    sysbus_realize_and_unref(SYS_BUS_DEVICE(dev), &error_fatal);
    sysbus_connect_irq(SYS_BUS_DEVICE(dev), 0,
                       qemu_allocate_irq(uart_serial_irq, u, 0));
    u->smm = SERIAL_MM(dev);
    u->irq = irq;
    u->tx_irq = tx_irq;
    fifo8_create(&u->rx, fifo_log2 ? 1u << fifo_log2 : 16);
    u->num = index;
    if (fifo_log2) {
        u->caps = CAP_FIFO_COUNTER | (wide ? CAP_32BIT : 0);
        u->sizes = fifo_log2 << 12 | fifo_log2 << 8;
    }
    u->tx_timer = timer_new_ns(QEMU_CLOCK_VIRTUAL, uart_tx_timer, u);
    memory_region_add_subregion(bar, base, uart_regs(u));
    memory_region_init_io(&u->thr, owner, &uart_thr_ops, u, "fpga-uart-thr",
                          4);
    memory_region_add_subregion_overlap(bar, base, &u->thr, 1);
    memory_region_init_io(&u->ier, owner, &uart_ier_ops, u, "fpga-uart-ier",
                          4);
    memory_region_add_subregion_overlap(bar, base + 4, &u->ier, 1);
    memory_region_init_io(&u->status, owner, &uart_status_ops, u,
                          "fpga-uart-status", 4);
    memory_region_add_subregion_overlap(bar, base + 8, &u->status, 1);
    memory_region_init_io(&u->id, owner, &uart_id_ops, u, "fpga-uart-id", 4);
    memory_region_add_subregion_overlap(bar, base + 0x1c, &u->id, 1);
    memory_region_init_io(&u->ext, owner, &uart_ext_ops, u, "fpga-uart-ext",
                          0xc);
    memory_region_add_subregion_overlap(bar, base + REG_MCR, &u->ext, 1);
    if (wide) {
        memory_region_init_io(&u->data32, owner, &uart_data32_ops, u,
                              "fpga-uart-data32", 0x24);
        memory_region_add_subregion_overlap(bar, base + REG_DATA32,
                                            &u->data32, 1);
    }
    uart_attach(u);
    return u;
}

static int uart_can_receive(void *opaque)
{
    MMI3GFPGAUart *u = opaque;
    SerialState *s = &u->smm->serial;

    if (u->rts_flow && !(s->mcr & MCR_RTS)) {
        return 0;
    }
    return fifo8_num_free(&u->rx);
}

static void uart_receive(void *opaque, const uint8_t *buf, int size)
{
    MMI3GFPGAUart *u = opaque;

    fifo8_push_all(&u->rx, buf, MIN(size, fifo8_num_free(&u->rx)));
    uart_irq_update(u);
}

static void uart_event(void *opaque, QEMUChrEvent event)
{
    MMI3GFPGAUart *u = opaque;

    u->fe.chr_event(u->fe.opaque, event);
}

static int uart_be_change(void *opaque)
{
    MMI3GFPGAUart *u = opaque;
    int ret = u->fe.chr_be_change(u->fe.opaque);

    uart_attach(u);
    return ret;
}

static void uart_attach(MMI3GFPGAUart *u)
{
    CharFrontend *chr = &u->smm->serial.chr;

    if (!qemu_chr_fe_backend_connected(chr)) {
        return;
    }
    u->fe = *chr;
    qemu_chr_fe_set_handlers(chr, uart_can_receive, uart_receive, uart_event,
                             uart_be_change, u, NULL, true);
}

void mmi3g_fpga_uart_rts_flow(MMI3GFPGAUart *u)
{
    u->rts_flow = true;
}

void mmi3g_fpga_uart_reset(MMI3GFPGAUart *u)
{
    timer_del(u->tx_timer);
    u->tx_done = false;
    u->words = 0;
    fifo8_reset(&u->rx);
    uart_tx_update(u);
    uart_irq_update(u);
}
