/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/units.h"
#include "qemu/cutils.h"
#include "qemu/error-report.h"
#include "qapi/error.h"
#include "hw/core/boards.h"
#include "hw/core/loader.h"
#include "hw/misc/unimp.h"
#include "hw/sh4/sh.h"
#include "hw/sh4/mmi3g.h"
#include "system/blockdev.h"
#include "hw/sh4/sh7785.h"
#include "hw/pci/pci.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "chardev/char.h"
#include "exec/icount.h"
#include "ui/input.h"
#include "system/address-spaces.h"
#include "system/reset.h"
#include "system/block-backend.h"
#include "target/sh4/cpu.h"

#define FLASH_SIZE (128 * MiB)
#define DDR_BASE 0x40000000
#define DDR_SIZE (512 * MiB)
#define LOW_BASE 0x08000000
#define LOW_SIZE (128 * MiB)
#define LOW_DDR 0x48000000
#define IFS_SIGNATURE 0x00ff7eeb
#define STARTUP_INFO_MEM 0x8004
#define STARTUP_INFO_ENV 0x8001
#define STARTUP_INFO_CLOCK 0x8002
#define DBG_IF "DBG_IF=scif.0xffeb0000.115200.1843200.16"
#define FLASH_IFS_EMG 0x001c0000

static char *gps_pos;
static bool fast = true;

typedef struct {
    uint16_t devid;
    uint32_t ifs_root;
    bool high;
} MMI3GVariant;

static const MMI3GVariant variant_high = { 0x9308, 0x00780000, true };
static const MMI3GVariant variant_basic = { 0x9304, 0x00580000, false };

typedef struct {
    SuperHCPU *cpu;
    uint32_t entry;
    uint32_t ifs_root;
    BlockBackend *flash;
} MMI3GBoot;

static uint32_t prepare_ifs(uint8_t *img, gsize len, uint32_t *paddr_out,
                            uint32_t *stored_out)
{
    uint32_t paddr, entry, startup_size, stored;

    entry = ldl_le_p(img + 0x0c);
    paddr = ldl_le_p(img + 0x14);

    startup_size = ldl_le_p(img + 0x20);
    stored = QEMU_ALIGN_DOWN(LOW_BASE + LOW_SIZE - len, MiB);
    stl_le_p(img + 0x28, stored + startup_size);

    stw_le_p(img + 0x40, STARTUP_INFO_MEM);
    stw_le_p(img + 0x42, 4 + 3 * 8);
    stl_le_p(img + 0x44, LOW_BASE);
    stl_le_p(img + 0x48, LOW_SIZE);
    stl_le_p(img + 0x4c, DDR_BASE);
    stl_le_p(img + 0x50, 128 * MiB);
    stl_le_p(img + 0x54, DDR_BASE + 256 * MiB);
    stl_le_p(img + 0x58, 256 * MiB);
    stw_le_p(img + 0x5c, STARTUP_INFO_ENV);
    stw_le_p(img + 0x5e, 8);
    stl_le_p(img + 0x60, 0x80000000 | (paddr + 0x80));
    stw_le_p(img + 0x64, STARTUP_INFO_CLOCK);
    stw_le_p(img + 0x66, 12);
    stl_le_p(img + 0x68, SH7785_PCK_HZ);
    stl_le_p(img + 0x6c, SH7785_ICK_HZ);
    stl_le_p(img + 0x70, 0);
    memset(img + 0x80, 0, 0x80);
    pstrcpy((char *)img + 0x80, 0x7e, DBG_IF);
    *paddr_out = paddr;
    *stored_out = stored;
    return entry;
}

static uint32_t load_ifs(const char *file)
{
    g_autofree uint8_t *img = NULL;
    gsize len;
    uint32_t entry, paddr, stored;

    if (!g_file_get_contents(file, (gchar **)&img, &len, NULL) || len < 0x100
        || ldl_le_p(img) != IFS_SIGNATURE) {
        error_report("mmi3g: '%s' is not an IFS image", file);
        exit(1);
    }
    entry = prepare_ifs(img, len, &paddr, &stored);
    rom_add_blob_fixed("ifs", img, len, paddr);
    rom_add_blob_fixed("ifs-stored", img, len, stored);
    return entry;
}

static uint8_t *flash_ifs(BlockBackend *blk, uint32_t off, gsize *len)
{
    uint8_t hdr[0x100];
    uint32_t size;
    uint8_t *img;

    if (blk_pread(blk, off, sizeof(hdr), hdr, 0) < 0 ||
        ldl_le_p(hdr) != IFS_SIGNATURE) {
        return NULL;
    }
    size = ldl_le_p(hdr + 0x24);
    if (size < sizeof(hdr) || off + size > FLASH_SIZE) {
        return NULL;
    }
    img = g_malloc(size);
    if (blk_pread(blk, off, size, img, 0) < 0) {
        g_free(img);
        return NULL;
    }
    *len = size;
    return img;
}

static void mmi3g_reset(void *opaque)
{
    MMI3GBoot *b = opaque;

    cpu_reset(CPU(b->cpu));
    if (b->flash) {
        g_autofree uint8_t *img = NULL;
        uint32_t paddr, stored;
        gsize len;

        img = flash_ifs(b->flash, b->ifs_root, &len);
        if (!img) {
            img = flash_ifs(b->flash, FLASH_IFS_EMG, &len);
        }
        if (!img) {
            error_report("mmi3g: no bootable IFS in flash");
            exit(1);
        }
        b->entry = prepare_ifs(img, len, &paddr, &stored);
        address_space_write(&address_space_memory, paddr,
                            MEMTXATTRS_UNSPECIFIED, img, len);
        address_space_write(&address_space_memory, stored,
                            MEMTXATTRS_UNSPECIFIED, img, len);
    }
    b->cpu->env.pc = b->entry;
}

static void mmi3g_pci_devices(PCIBus *bus, const MMI3GVariant *v)
{
    if (v->high) {
        PCIDevice *gpu = pci_new(PCI_DEVFN(1, 0), TYPE_MMI3G_NV18);

        if (!fast) {
            qdev_prop_set_bit(DEVICE(gpu), "async", false);
        }
        pci_realize_and_unref(gpu, bus, &error_fatal);
    }
    mmi3g_usb_init(bus, 2);

    if (v->high) {
        pci_create_simple(bus, PCI_DEVFN(4, 0), TYPE_MMI3G_DM642);
    }
}

/* The display windows grab the mouse unless a device takes absolute positions */
static void no_pointer_event(DeviceState *dev, QemuConsole *src,
                             QemuInputEvent *evt)
{
}

static const QemuInputHandler no_pointer = {
    .name = "mmi3g-no-pointer",
    .mask = INPUT_EVENT_MASK_BTN | INPUT_EVENT_MASK_ABS,
    .event = no_pointer_event,
};

static void mmi3g_init_variant(MachineState *machine, const MMI3GVariant *v)
{
    MemoryRegion *sysmem = get_system_memory();
    MMI3GBoot *boot = g_new0(MMI3GBoot, 1);
    static const int slot_irq[] = { 4, 9, 4, 2, 2 };
    SH7785State *soc;
    DeviceState *pcic;
    PCIDevice *fpga;
    DriveInfo *flash;
    MemoryRegion *low = g_new(MemoryRegion, 1);

    boot->cpu = SUPERH_CPU(cpu_create(machine->cpu_type));
    boot->cpu->env.qnx_idle = fast;
    boot->cpu->env.keep_tlb = fast;
    icount_whole_tbs = fast;
    boot->ifs_root = v->ifs_root;
    qemu_input_handler_register(NULL, &no_pointer);
    qemu_register_reset(mmi3g_reset, boot);

    if (machine->ram_size != DDR_SIZE) {
        error_report("mmi3g: the unit has 512 MB of RAM");
        exit(1);
    }
    memory_region_add_subregion(sysmem, DDR_BASE, machine->ram);
    memory_region_init_alias(low, NULL, "mmi3g.ram-low", machine->ram,
                             LOW_DDR - DDR_BASE, LOW_SIZE);
    memory_region_add_subregion(sysmem, LOW_BASE, low);
    soc = sh7785_init(boot->cpu, sysmem, mmi3g_gps_init(gps_pos));
    pcic = sh7785_pci_init(sysmem);
    fpga = pci_new(PCI_DEVFN(0, 0), TYPE_MMI3G_FPGA);
    qdev_prop_set_uint16(DEVICE(fpga), "devid", v->devid);
    if (qemu_chr_find("ioc")) {
        qdev_prop_set_chr(DEVICE(fpga), "ioc", qemu_chr_find("ioc"));
    }
    if (qemu_chr_find("mlb")) {
        qdev_prop_set_chr(DEVICE(fpga), "mlb", qemu_chr_find("mlb"));
    }
    pci_realize_and_unref(fpga, PCI_BUS(qdev_get_child_bus(pcic, "pci")),
                          &error_fatal);
    qdev_connect_gpio_out_named(DEVICE(fpga), "irl", 0, sh7785_irl(soc));
    mmi3g_pci_devices(PCI_BUS(qdev_get_child_bus(pcic, "pci")), v);
    for (int i = 0; i < ARRAY_SIZE(slot_irq); i++) {
        qdev_connect_gpio_out(pcic, i,
                              qdev_get_gpio_in(DEVICE(fpga), slot_irq[i]));
    }

    flash = drive_get(IF_PFLASH, 0, 0);
    mmi3g_pflash_register(0, "mmi3g.flash", FLASH_SIZE,
                          flash ? blk_by_legacy_dinfo(flash) : NULL,
                          256 * KiB, 1, 2, 0x0001, 0x227e, 0x2223, 0x2201,
                          0x555, 0x2aa, 0);
    create_unimplemented_device("area4-6", 0x10000000, 0x0c000000);
    create_unimplemented_device("area7", 0x1c000000, 0x04000000);
    create_unimplemented_device("p4", 0xfc000000, 0x04000000);

    if (machine->kernel_filename) {
        boot->entry = load_ifs(machine->kernel_filename);
    } else if (flash) {
        boot->flash = blk_by_legacy_dinfo(flash);
    } else {
        error_report("mmi3g: -kernel <ifs-root.ifs> or a flash is required");
        exit(1);
    }
}

static void mmi3g_init(MachineState *machine)
{
    mmi3g_init_variant(machine, &variant_high);
}

static void mmi3g_basic_init(MachineState *machine)
{
    mmi3g_init_variant(machine, &variant_basic);
}

static char *mmi3g_get_gps(Object *obj, Error **errp)
{
    return g_strdup(gps_pos);
}

static void mmi3g_set_gps(Object *obj, const char *value, Error **errp)
{
    g_free(gps_pos);
    gps_pos = g_strdup(value);
}

static bool mmi3g_get_fast(Object *obj, Error **errp)
{
    return fast;
}

static void mmi3g_set_fast(Object *obj, bool value, Error **errp)
{
    fast = value;
}

static void mmi3g_machine_common(MachineClass *mc)
{
    object_class_property_add_str(OBJECT_CLASS(mc), "gps", mmi3g_get_gps,
                                  mmi3g_set_gps);
    object_class_property_add_bool(OBJECT_CLASS(mc), "fast", mmi3g_get_fast,
                                   mmi3g_set_fast);
    mc->default_cpu_type = TYPE_SH7785_CPU;
    mc->default_ram_size = DDR_SIZE;
    mc->default_ram_id = "mmi3g.ram";
}

static void mmi3g_machine_init(MachineClass *mc)
{
    mmi3g_machine_common(mc);
    mc->desc = "Harman/Becker MMI 3G High (SH7785)";
    mc->init = mmi3g_init;
}

static void mmi3g_basic_machine_init(MachineClass *mc)
{
    mmi3g_machine_common(mc);
    mc->desc = "Harman/Becker MMI 3G Basic (SH7785)";
    mc->init = mmi3g_basic_init;
}

DEFINE_MACHINE("mmi3g", mmi3g_machine_init)
DEFINE_MACHINE("mmi3g-basic", mmi3g_basic_machine_init)
