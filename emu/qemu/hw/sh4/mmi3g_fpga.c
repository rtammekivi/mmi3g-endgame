/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "hw/core/irq.h"
#include "hw/core/sysbus.h"
#include "qapi/error.h"
#include "system/memory.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "chardev/char-fe.h"
#include "chardev/char.h"
#include "net/net.h"
#include "system/blockdev.h"
#include "hw/pci/pci_device.h"
#include "hw/sh4/mmi3g.h"
#include "hw/sh4/mmi3g_dm642.h"
#include "qemu/module.h"
#include "qom/object.h"

OBJECT_DECLARE_SIMPLE_TYPE(MMI3GFPGAState, MMI3G_FPGA)

#define BAR_SIZE 0x08000000
#define BAR_SIZE_BASIC 0x10000000
#define NR_LINES 15

static const uint32_t cd_modules[] = { 0x08004000, 0x10008000, 0xffffffff };
static const uint32_t hdd_modules[] = { 0xffffffff };

static const struct {
    hwaddr base;
    const char *chardev;
    bool wide;
    unsigned fifo_log2;
} uarts[] = {
    { 0x010000, "serfpga1", true, 9 },
    { 0x500000, "serfpga2", false, 5 },
    { 0x520000, "serfpga3", false, 5 },
};

struct MMI3GFPGAState {
    PCIDevice parent_obj;

    MemoryRegion bar, top, rest;
    qemu_irq irl;
    uint32_t pending, mask;
    uint32_t sources[NR_LINES], nsources[NR_LINES];
    MMI3GFPGAUart *uart[ARRAY_SIZE(uarts)];
    uint32_t top_regs[0x400];
    uint8_t *store;
    CharFrontend ioc_chr, mlb_chr;
    MMI3GIOC *ioc;
    MMI3GMLB *mlb;
    MMI3GInic *inic;
    NICConf most_net;
    MMI3GPciDma *dma;
    MMI3GAudio *audio;
    MMI3GAux *aux;
    MMI3GFpgaGfx *gfx;
    MMI3GFpgaI2C *i2c[2];
    char *audio_dir, *audio_in, *ami, *ipod_audio, *aux_in, *car;
    uint16_t devid;
};

static void fpga_update(MMI3GFPGAState *s)
{
    uint32_t act = s->pending & ~s->mask & 0x7fff;

    qemu_set_irq(s->irl, act ? ctz32(act) : 15);
}

static void fpga_set_irq(void *opaque, int n, int level)
{
    MMI3GFPGAState *s = opaque;

    if (level) {
        s->pending |= 1u << n;
    } else {
        s->pending &= ~(1u << n);
    }
    fpga_update(s);
}

static void fpga_source_irq(void *opaque, int n, int level)
{
    MMI3GFPGAState *s = opaque;
    int line = n & 0xff;
    uint32_t bit = 1u << (n >> 8);

    if (level) {
        s->sources[line] |= bit;
    } else {
        s->sources[line] &= ~bit;
    }
    fpga_set_irq(s, line, s->sources[line] != 0);
}

static qemu_irq fpga_irq_source(MMI3GFPGAState *s, int line)
{
    return qemu_allocate_irq(fpga_source_irq, s,
                             line | (s->nsources[line]++ << 8));
}

static const struct {
    const char *name;
    uint8_t code;
} ami_cables[] = {
    { "none", 0 }, { "ipod-usb", 1 }, { "aux", 2 }, { "usb", 4 },
    { "av", 10 }, { "ipod", 12 },
};

static bool fpga_ami_init(MMI3GFPGAState *s, Error **errp)
{
    const char *ami = s->ami ? s->ami : "ipod";

    for (int i = 0; i < ARRAY_SIZE(ami_cables); i++) {
        if (!strcmp(ami, ami_cables[i].name)) {
            mmi3g_ioc_set_ami(s->ioc, ami_cables[i].code);
            return true;
        }
    }
    error_setg(errp, "mmi3g-fpga: ami=%s, want none, ipod, ipod-usb, aux, "
               "usb or av", ami);
    return false;
}

static void fpga_uarts_init(MMI3GFPGAState *s)
{
    for (int i = 0; i < ARRAY_SIZE(uarts); i++) {
        Chardev *chr = qemu_chr_find(uarts[i].chardev);

        if (!chr && i == 2 && (!s->ami || !strcmp(s->ami, "ipod"))) {
            chr = mmi3g_ipod_init(s->audio_dir, s->ipod_audio);
        }
        s->uart[i] = mmi3g_fpga_uart_init(OBJECT(s), &s->bar, uarts[i].base,
                                          fpga_irq_source(s, 11),
                                          fpga_irq_source(s, 11), chr,
                                          i + 1, uarts[i].wide,
                                          uarts[i].fifo_log2);
        if (i == 0) {
            mmi3g_fpga_uart_rts_flow(s->uart[i]);
        }
    }
}

static bool top_known(hwaddr addr)
{
    return addr == 0x00 || addr == 0x04 || addr == 0x08 || addr == 0x40 ||
           (addr >= 0x800 && addr <= 0x80c);
}

static uint64_t top_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    switch (addr) {
    case 0x18:
        return s->mask;
    case 0x24:
        return s->devid == 0x9304 ? 0x00030001 : 0x00040001;
    }
    if (!top_known(addr)) {
        qemu_log_mask(LOG_UNIMP, "fpga: read 0x%06" HWADDR_PRIx "/%u\n",
                      addr, size);
    }
    return s->top_regs[addr / 4];
}

static void top_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    switch (addr) {
    case 0x18:
        s->mask = val;
        fpga_update(s);
        return;
    }
    if (!top_known(addr)) {
        qemu_log_mask(LOG_UNIMP, "fpga: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                      PRIx64 "\n", addr, size, val);
    }
    s->top_regs[addr / 4] = val;
    if (addr == 0x0 || addr == 0x8) {
        mmi3g_gps_pins(s->top_regs[0] & 8, s->top_regs[2] & 8);
    }
}

static const MemoryRegionOps top_ops = {
    .read = top_read,
    .write = top_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static uint64_t rest_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GFPGAState *s = opaque;
    uint64_t v = ldn_le_p(s->store + addr, size);

    qemu_log_mask(LOG_UNIMP, "fpga: read 0x%06" HWADDR_PRIx "/%u -> 0x%"
                  PRIx64 "\n", addr, size, v);
    return v;
}

static void rest_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GFPGAState *s = opaque;

    qemu_log_mask(LOG_UNIMP, "fpga: write 0x%06" HWADDR_PRIx "/%u = 0x%"
                  PRIx64 "\n", addr, size, val);
    stn_le_p(s->store + addr, size, val);
}

static const MemoryRegionOps rest_ops = {
    .read = rest_read,
    .write = rest_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static void fpga_inic_tdm(void *opaque, const char *port, const uint8_t *pcm,
                          unsigned bytes, unsigned voices, unsigned rate)
{
    MMI3GFPGAState *s = opaque;

    uint32_t en = s->top_regs[0x08 / 4];
    bool dsp = !strcmp(port, "ent3") && s->devid != 0x9304;

    if ((en & (1 << 8)) &&
        (!dsp || ((en & (1 << 9)) && mmi3g_dm642_routed(DSP_IN_ENT3)))) {
        mmi3g_most_sync_tdm(mmi3g_ioc_most_sync(s->ioc), port, pcm, bytes,
                            voices, rate);
    }
}

static void fpga_realize(PCIDevice *d, Error **errp)
{
    MMI3GFPGAState *s = MMI3G_FPGA(d);

    pci_set_word(d->config + PCI_DEVICE_ID, s->devid);
    s->store = g_malloc0(BAR_SIZE);
    qdev_init_gpio_in(DEVICE(d), fpga_set_irq, NR_LINES);
    qdev_init_gpio_out_named(DEVICE(d), &s->irl, "irl", 1);
    memory_region_init(&s->bar, OBJECT(s), "fpga",
                       s->devid == 0x9304 ? BAR_SIZE_BASIC : BAR_SIZE);
    memory_region_init_io(&s->rest, OBJECT(s), &rest_ops, s, "fpga-unimp",
                          BAR_SIZE);
    memory_region_add_subregion_overlap(&s->bar, 0, &s->rest, -1);
    memory_region_init_io(&s->top, OBJECT(s), &top_ops, s, "fpga-top",
                          0x1000);
    memory_region_add_subregion(&s->bar, 0, &s->top);
    pci_register_bar(d, 0, PCI_BASE_ADDRESS_SPACE_MEMORY, &s->bar);
    s->ioc = mmi3g_ioc_init(OBJECT(s), &s->bar, 0xb0000,
                            fpga_irq_source(s, 10), &s->ioc_chr,
                            s->devid == 0x9304 ? 9304 : 9307);
    s->mlb = mmi3g_mlb_init(OBJECT(s), &s->bar, 0x80000,
                            fpga_irq_source(s, 8), &s->mlb_chr);
    s->inic = mmi3g_inic_new(OBJECT(s), s->mlb, &s->most_net);
    mmi3g_mlb_set_inic(s->mlb, s->inic);
    if (!fpga_ami_init(s, errp)) {
        return;
    }
    if (s->car && !mmi3g_car_set_model(s->car)) {
        error_setg(errp, "mmi3g-fpga: car=%s, want b8, q5, d3, d4, c6, c7, "
                   "q7, ab2, au250 or tt", s->car);
        return;
    }
    fpga_uarts_init(s);
    s->dma = mmi3g_pcidma_init(OBJECT(s), &s->bar, 0x1800, d,
                               fpga_irq_source(s, 3));
    s->audio = mmi3g_audio_init(OBJECT(s), &s->bar, fpga_irq_source(s, 7),
                                fpga_irq_source(s, 6), s->audio_dir,
                                s->audio_in);
    mmi3g_audio_set_tdm(s->audio, fpga_inic_tdm, s);
    mmi3g_most_sync_set_dir(mmi3g_ioc_most_sync(s->ioc), s->audio_dir);
    s->aux = mmi3g_aux_new(s->ioc, s->top_regs, s->aux_in);
    mmi3g_sdc_init(OBJECT(s), &s->bar, 0x440000, fpga_irq_source(s, 13), 0);
    mmi3g_sdc_init(OBJECT(s), &s->bar, 0x420000, fpga_irq_source(s, 13), 1);
    mmi3g_eide_init(OBJECT(s), &s->bar, 0x060000, fpga_irq_source(s, 12),
                    cd_modules, drive_get(IF_IDE, 0, 0), NULL);
    mmi3g_eide_init(OBJECT(s), &s->bar, 0x800000, fpga_irq_source(s, 12),
                    hdd_modules, NULL, drive_get(IF_IDE, 1, 1));
    if (s->devid == 0x9304) {
        s->gfx = mmi3g_fpga_gfx_init(OBJECT(s), &s->bar, fpga_irq_source(s, 9));
        s->i2c[0] = mmi3g_fpga_i2c_init(OBJECT(s), &s->bar, 0x400000,
                                        fpga_irq_source(s, 5), "fpga-i2c0");
        s->i2c[1] = mmi3g_fpga_i2c_init(OBJECT(s), &s->bar, 0x490000,
                                        fpga_irq_source(s, 5), "fpga-i2c2");
        i2c_slave_create_simple(mmi3g_fpga_i2c_bus(s->i2c[0]), TYPE_ADV7180,
                                0x20);
    }
}

static void fpga_reset_hold(Object *obj, ResetType type)
{
    MMI3GFPGAState *s = MMI3G_FPGA(obj);

    s->mask = 0xffffffff;
    s->pending = 0;
    memset(s->top_regs, 0, sizeof(s->top_regs));
    mmi3g_ioc_reset(s->ioc);
    mmi3g_mlb_reset(s->mlb);
    mmi3g_inic_reset(s->inic);
    mmi3g_pcidma_reset(s->dma);
    mmi3g_audio_reset(s->audio);
    mmi3g_aux_reset(s->aux);
    if (s->gfx) {
        mmi3g_fpga_gfx_reset(s->gfx);
        mmi3g_fpga_i2c_reset(s->i2c[0]);
        mmi3g_fpga_i2c_reset(s->i2c[1]);
    }
    for (int i = 0; i < ARRAY_SIZE(uarts); i++) {
        mmi3g_fpga_uart_reset(s->uart[i]);
    }
}

static void fpga_reset_exit(Object *obj, ResetType type)
{
    PCIDevice *d = PCI_DEVICE(obj);

    pci_default_write_config(d, PCI_BASE_ADDRESS_0, 0xc0000000, 4);
    pci_default_write_config(d, PCI_COMMAND,
                             PCI_COMMAND_MEMORY | PCI_COMMAND_MASTER, 2);
    fpga_update(MMI3G_FPGA(obj));
}

MemoryRegion *mmi3g_fpga_bar(PCIDevice *d)
{
    return &MMI3G_FPGA(d)->bar;
}

static const Property fpga_properties[] = {
    DEFINE_PROP_CHR("ioc", MMI3GFPGAState, ioc_chr),
    DEFINE_PROP_CHR("mlb", MMI3GFPGAState, mlb_chr),
    DEFINE_PROP_NETDEV("most-netdev", MMI3GFPGAState, most_net.peers),
    DEFINE_PROP_STRING("audio-dir", MMI3GFPGAState, audio_dir),
    DEFINE_PROP_STRING("audio-in", MMI3GFPGAState, audio_in),
    DEFINE_PROP_STRING("ami", MMI3GFPGAState, ami),
    DEFINE_PROP_STRING("ipod-audio", MMI3GFPGAState, ipod_audio),
    DEFINE_PROP_STRING("aux-in", MMI3GFPGAState, aux_in),
    DEFINE_PROP_STRING("car", MMI3GFPGAState, car),
    DEFINE_PROP_UINT16("devid", MMI3GFPGAState, devid, 0x9308),
};

static void fpga_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    PCIDeviceClass *k = PCI_DEVICE_CLASS(klass);
    ResettableClass *rc = RESETTABLE_CLASS(klass);

    k->realize = fpga_realize;
    k->vendor_id = 0x10ee;
    k->device_id = 0x9308;
    k->class_id = 0x0780;
    k->revision = 1;
    rc->phases.hold = fpga_reset_hold;
    rc->phases.exit = fpga_reset_exit;
    device_class_set_props(dc, fpga_properties);
}

static const TypeInfo fpga_types[] = {
    {
        .name           = TYPE_MMI3G_FPGA,
        .parent         = TYPE_PCI_DEVICE,
        .instance_size  = sizeof(MMI3GFPGAState),
        .class_init     = fpga_class_init,
        .interfaces = (const InterfaceInfo[]) {
            { INTERFACE_CONVENTIONAL_PCI_DEVICE },
            { },
        },
    },
};

DEFINE_TYPES(fpga_types)
