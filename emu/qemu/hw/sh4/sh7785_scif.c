/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qapi/error.h"
#include "hw/core/sysbus.h"
#include "hw/core/irq.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "chardev/char-fe.h"
#include "hw/sh4/sh7785.h"

#define FIFO_LEN 64

#define SCR_TIE  (1 << 7)
#define SCR_RIE  (1 << 6)
#define SCR_TE   (1 << 5)
#define SCR_RE   (1 << 4)
#define SCR_REIE (1 << 3)

#define FSR_ER   (1 << 7)
#define FSR_TEND (1 << 6)
#define FSR_TDFE (1 << 5)
#define FSR_BRK  (1 << 4)
#define FSR_FER  (1 << 3)
#define FSR_PER  (1 << 2)
#define FSR_RDF  (1 << 1)
#define FSR_DR   (1 << 0)

#define FCR_TFRST (1 << 2)
#define FCR_RFRST (1 << 1)

OBJECT_DECLARE_SIMPLE_TYPE(SH7785ScifState, SH7785_SCIF)

struct SH7785ScifState {
    SysBusDevice parent;
    MemoryRegion iomem;
    CharFrontend chr;
    qemu_irq eri, rxi, bri, txi;

    uint16_t smr, scr, fsr, fcr, sptr, lsr, rer;
    uint8_t brr;
    uint8_t rx[FIFO_LEN];
    int rx_head, rx_cnt;
    bool combined;
};

static int rx_trigger(SH7785ScifState *s)
{
    static const int trg[4] = { 1, 16, 32, 48 };

    return trg[(s->fcr >> 6) & 3];
}

static void scif_update(SH7785ScifState *s)
{
    s->fsr |= FSR_TEND | FSR_TDFE;
    if (s->rx_cnt >= rx_trigger(s)) {
        s->fsr |= FSR_RDF;
    } else if (s->rx_cnt > 0) {
        s->fsr |= FSR_DR;
    }
    bool txi = (s->scr & SCR_TIE) && (s->scr & SCR_TE) && (s->fsr & FSR_TDFE);
    bool rxi = (s->scr & SCR_RIE) && (s->fsr & (FSR_RDF | FSR_DR));
    bool eri = (s->scr & (SCR_RIE | SCR_REIE)) &&
               ((s->fsr & FSR_ER) || (s->lsr & 1));
    bool bri = (s->scr & (SCR_RIE | SCR_REIE)) && (s->fsr & FSR_BRK);

    if (s->combined) {
        qemu_set_irq(s->eri, txi || rxi || eri || bri);
        return;
    }
    qemu_set_irq(s->txi, txi);
    qemu_set_irq(s->rxi, rxi);
    qemu_set_irq(s->eri, eri);
    qemu_set_irq(s->bri, bri);
}

static uint64_t scif_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785ScifState *s = opaque;
    uint64_t v = 0;

    switch (addr) {
    case 0x00:
        v = s->smr;
        break;
    case 0x04:
        v = s->brr;
        break;
    case 0x08:
        v = s->scr;
        break;
    case 0x10:
        v = s->fsr;
        break;
    case 0x14:
        if (s->rx_cnt) {
            bool was_full = s->rx_cnt == FIFO_LEN;

            v = s->rx[s->rx_head];
            s->rx_head = (s->rx_head + 1) % FIFO_LEN;
            s->rx_cnt--;
            if (s->rx_cnt < rx_trigger(s)) {
                s->fsr &= ~FSR_RDF;
            }
            if (!s->rx_cnt) {
                s->fsr &= ~FSR_DR;
            }
            if (was_full) {
                qemu_chr_fe_accept_input(&s->chr);
            }
        }
        scif_update(s);
        break;
    case 0x18:
        v = s->fcr;
        break;
    case 0x1c:
        v = 0;
        break;
    case 0x20:
        v = s->rx_cnt;
        break;
    case 0x24:
        v = s->sptr;
        break;
    case 0x28:
        v = s->lsr;
        break;
    case 0x2c:
        v = s->rer;
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "sh7785-scif: read 0x%" HWADDR_PRIx "\n",
                      addr);
    }
    return v;
}

static void scif_write(void *opaque, hwaddr addr, uint64_t val,
                       unsigned size)
{
    SH7785ScifState *s = opaque;
    uint8_t ch;

    switch (addr) {
    case 0x00:
        s->smr = val;
        break;
    case 0x04:
        s->brr = val;
        break;
    case 0x08:
        if (val & ~s->scr & SCR_RE) {
            s->scr = val;
            qemu_chr_fe_accept_input(&s->chr);
        }
        s->scr = val;
        break;
    case 0x0c:
        ch = val;
        qemu_chr_fe_write_all(&s->chr, &ch, 1);
        break;
    case 0x10:
        s->fsr &= val | ~(FSR_ER | FSR_BRK | FSR_FER | FSR_PER |
                          FSR_RDF | FSR_DR | FSR_TEND | FSR_TDFE);
        break;
    case 0x18:
        s->fcr = val;
        if (val & FCR_RFRST) {
            s->rx_cnt = 0;
            s->rx_head = 0;
            s->fsr &= ~(FSR_RDF | FSR_DR);
            qemu_chr_fe_accept_input(&s->chr);
        }
        break;
    case 0x24:
        s->sptr = val;
        break;
    case 0x28:
        s->lsr &= val;
        break;
    case 0x2c:
        s->rer = val;
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "sh7785-scif: write 0x%" HWADDR_PRIx
                      " = 0x%" PRIx64 "\n", addr, val);
    }
    scif_update(s);
}

static const MemoryRegionOps scif_ops = {
    .read = scif_read,
    .write = scif_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static int scif_can_receive(void *opaque)
{
    SH7785ScifState *s = opaque;

    return (s->scr & SCR_RE) ? FIFO_LEN - s->rx_cnt : 0;
}

static void scif_receive(void *opaque, const uint8_t *buf, int size)
{
    SH7785ScifState *s = opaque;

    for (int i = 0; i < size && s->rx_cnt < FIFO_LEN; i++) {
        s->rx[(s->rx_head + s->rx_cnt) % FIFO_LEN] = buf[i];
        s->rx_cnt++;
    }
    scif_update(s);
}

static void scif_event(void *opaque, QEMUChrEvent event)
{
    SH7785ScifState *s = opaque;

    if (event == CHR_EVENT_BREAK) {
        s->fsr |= FSR_BRK;
        scif_update(s);
    }
}

static void scif_realize(DeviceState *d, Error **errp)
{
    SH7785ScifState *s = SH7785_SCIF(d);

    memory_region_init_io(&s->iomem, OBJECT(s), &scif_ops, s, "scif", 0x100);
    sysbus_init_mmio(SYS_BUS_DEVICE(d), &s->iomem);
    qdev_init_gpio_out_named(d, &s->eri, "eri", 1);
    qdev_init_gpio_out_named(d, &s->rxi, "rxi", 1);
    qdev_init_gpio_out_named(d, &s->bri, "bri", 1);
    qdev_init_gpio_out_named(d, &s->txi, "txi", 1);
    if (qemu_chr_fe_backend_connected(&s->chr)) {
        qemu_chr_fe_set_handlers(&s->chr, scif_can_receive, scif_receive,
                                 scif_event, NULL, s, NULL, true);
    }
}

static void scif_reset(DeviceState *d)
{
    SH7785ScifState *s = SH7785_SCIF(d);

    s->smr = 0;
    s->brr = 0xff;
    s->scr = 0;
    s->fsr = FSR_TEND | FSR_TDFE;
    s->fcr = 0;
    s->sptr = 0;
    s->lsr = 0;
    s->rer = 0;
    s->rx_cnt = 0;
    s->rx_head = 0;
}

static const Property scif_props[] = {
    DEFINE_PROP_CHR("chardev", SH7785ScifState, chr),
    DEFINE_PROP_BOOL("combined", SH7785ScifState, combined, false),
};

static void scif_class_init(ObjectClass *oc, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(oc);

    dc->realize = scif_realize;
    device_class_set_legacy_reset(dc, scif_reset);
    device_class_set_props(dc, scif_props);
}

static const TypeInfo scif_info = {
    .name = TYPE_SH7785_SCIF,
    .parent = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(SH7785ScifState),
    .class_init = scif_class_init,
};

static void scif_register_types(void)
{
    type_register_static(&scif_info);
}

type_init(scif_register_types)
