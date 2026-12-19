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
#include "hw/block/flash.h"
#include "hw/sh4/mmi3g.h"
#include "system/blockdev.h"
#include "hw/sh4/sh7785.h"
#include "hw/pci/pci.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "chardev/char.h"
#include "system/address-spaces.h"
#include "system/reset.h"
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
#define DBG_IF "DBG_IF=scif.0xffeb0000.115200.1843200.16"

typedef struct {
    SuperHCPU *cpu;
    uint32_t entry;
} MMI3GBoot;

static void mmi3g_reset(void *opaque)
{
    MMI3GBoot *b = opaque;

    cpu_reset(CPU(b->cpu));
    b->cpu->env.pc = b->entry;
}

static uint32_t load_ifs(const char *file)
{
    g_autofree uint8_t *img = NULL;
    gsize len;
    uint32_t paddr, entry, startup_size, stored;

    if (!g_file_get_contents(file, (gchar **)&img, &len, NULL) || len < 0x100
        || ldl_le_p(img) != IFS_SIGNATURE) {
        error_report("mmi3g: '%s' is not an IFS image", file);
        exit(1);
    }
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
    stl_le_p(img + 0x64, 0);
    memset(img + 0x80, 0, 0x80);
    pstrcpy((char *)img + 0x80, 0x7e, DBG_IF);

    rom_add_blob_fixed("ifs", img, len, paddr);
    rom_add_blob_fixed("ifs-stored", img, len, stored);
    return entry;
}

static PCIDevice *pci_stub(PCIBus *bus, int devfn, const char *name,
                           uint16_t vendor, uint16_t device, uint32_t class)
{
    PCIDevice *d = pci_new(devfn, TYPE_MMI3G_PCI_STUB);

    qdev_prop_set_string(DEVICE(d), "name", name);
    qdev_prop_set_uint16(DEVICE(d), "vendor", vendor);
    qdev_prop_set_uint16(DEVICE(d), "device", device);
    qdev_prop_set_uint32(DEVICE(d), "class", class);
    return d;
}

static void mmi3g_pci_devices(PCIBus *bus)
{
    PCIDevice *d;

    d = pci_stub(bus, PCI_DEVFN(1, 0), "goforce", 0x10de, 0x0187, 0x030000);
    qdev_prop_set_uint32(DEVICE(d), "bar0", 16 * MiB);
    qdev_prop_set_uint32(DEVICE(d), "bar1", 128 * MiB);
    qdev_prop_set_uint32(DEVICE(d), "ram-bars", 1 << 1);
    pci_realize_and_unref(d, bus, &error_fatal);

    pci_create_simple_multifunction(bus, PCI_DEVFN(2, 0), "pci-ohci");
    pci_create_simple_multifunction(bus, PCI_DEVFN(2, 1), "pci-ohci");
    pci_create_simple_multifunction(bus, PCI_DEVFN(2, 2), "usb-ehci");

    d = pci_stub(bus, PCI_DEVFN(4, 0), "dm642", 0x104c, 0x9065, 0xff0000);
    qdev_prop_set_uint32(DEVICE(d), "bar0", 4 * MiB);
    qdev_prop_set_uint32(DEVICE(d), "bar1", 8 * MiB);
    qdev_prop_set_uint32(DEVICE(d), "bar2", 16);
    qdev_prop_set_uint32(DEVICE(d), "io-bars", 1 << 2);
    pci_realize_and_unref(d, bus, &error_fatal);
}

static void mmi3g_init(MachineState *machine)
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
    qemu_register_reset(mmi3g_reset, boot);

    if (machine->ram_size != DDR_SIZE) {
        error_report("mmi3g: the unit has 512 MB of RAM");
        exit(1);
    }
    memory_region_add_subregion(sysmem, DDR_BASE, machine->ram);
    memory_region_init_alias(low, NULL, "mmi3g.ram-low", machine->ram,
                             LOW_DDR - DDR_BASE, LOW_SIZE);
    memory_region_add_subregion(sysmem, LOW_BASE, low);
    soc = sh7785_init(boot->cpu, sysmem);
    pcic = sh7785_pci_init(sysmem);
    fpga = pci_new(PCI_DEVFN(0, 0), TYPE_MMI3G_FPGA);
    if (qemu_chr_find("ioc")) {
        qdev_prop_set_chr(DEVICE(fpga), "ioc", qemu_chr_find("ioc"));
    }
    if (qemu_chr_find("mlb")) {
        qdev_prop_set_chr(DEVICE(fpga), "mlb", qemu_chr_find("mlb"));
    }
    pci_realize_and_unref(fpga, PCI_BUS(qdev_get_child_bus(pcic, "pci")),
                          &error_fatal);
    qdev_connect_gpio_out_named(DEVICE(fpga), "irl", 0, sh7785_irl(soc));
    mmi3g_pci_devices(PCI_BUS(qdev_get_child_bus(pcic, "pci")));
    for (int i = 0; i < ARRAY_SIZE(slot_irq); i++) {
        qdev_connect_gpio_out(pcic, i,
                              qdev_get_gpio_in(DEVICE(fpga), slot_irq[i]));
    }

    flash = drive_get(IF_PFLASH, 0, 0);
    pflash_cfi02_register(0, "mmi3g.flash", FLASH_SIZE,
                          flash ? blk_by_legacy_dinfo(flash) : NULL,
                          256 * KiB, 1, 4, 0x0001, 0x227e, 0x2223, 0x2201,
                          0x555, 0x2aa, 0);
    create_unimplemented_device("area4-6", 0x10000000, 0x0c000000);
    create_unimplemented_device("area7", 0x1c000000, 0x04000000);
    create_unimplemented_device("p4", 0xfc000000, 0x04000000);

    if (!machine->kernel_filename) {
        error_report("mmi3g: -kernel <ifs-root.ifs> is required");
        exit(1);
    }
    boot->entry = load_ifs(machine->kernel_filename);
}

static void mmi3g_machine_init(MachineClass *mc)
{
    mc->desc = "Harman/Becker MMI 3G High (SH7785)";
    mc->init = mmi3g_init;
    mc->default_cpu_type = TYPE_SH7785_CPU;
    mc->default_ram_size = DDR_SIZE;
    mc->default_ram_id = "mmi3g.ram";
}

DEFINE_MACHINE("mmi3g", mmi3g_machine_init)
