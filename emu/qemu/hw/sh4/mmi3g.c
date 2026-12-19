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
#include "hw/sh4/sh7785.h"
#include "system/address-spaces.h"
#include "system/reset.h"
#include "target/sh4/cpu.h"

#define RAM_BASE 0x08000000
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

static uint32_t load_ifs(const char *file, uint32_t ram_size)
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
    stored = QEMU_ALIGN_DOWN(RAM_BASE + ram_size - len, MiB);
    stl_le_p(img + 0x28, stored + startup_size);

    stw_le_p(img + 0x40, STARTUP_INFO_MEM);
    stw_le_p(img + 0x42, 4 + 8);
    stl_le_p(img + 0x44, RAM_BASE);
    stl_le_p(img + 0x48, ram_size);
    stw_le_p(img + 0x4c, STARTUP_INFO_ENV);
    stw_le_p(img + 0x4e, 8);
    stl_le_p(img + 0x50, 0x80000000 | (paddr + 0x80));
    stl_le_p(img + 0x54, 0);
    memset(img + 0x80, 0, 0x80);
    pstrcpy((char *)img + 0x80, 0x7e, DBG_IF);

    rom_add_blob_fixed("ifs", img, len, paddr);
    rom_add_blob_fixed("ifs-stored", img, len, stored);
    return entry;
}

static void mmi3g_init(MachineState *machine)
{
    MemoryRegion *sysmem = get_system_memory();
    MMI3GBoot *boot = g_new0(MMI3GBoot, 1);

    boot->cpu = SUPERH_CPU(cpu_create(machine->cpu_type));
    qemu_register_reset(mmi3g_reset, boot);

    memory_region_add_subregion(sysmem, RAM_BASE, machine->ram);
    sh7785_init(boot->cpu, sysmem);

    create_unimplemented_device("area0-1", 0x00000000, 0x08000000);
    create_unimplemented_device("area4-6", 0x10000000, 0x0c000000);
    create_unimplemented_device("area7", 0x1c000000, 0x04000000);
    create_unimplemented_device("p4", 0xfc000000, 0x04000000);

    if (!machine->kernel_filename) {
        error_report("mmi3g: -kernel <ifs-root.ifs> is required");
        exit(1);
    }
    boot->entry = load_ifs(machine->kernel_filename, machine->ram_size);
}

static void mmi3g_machine_init(MachineClass *mc)
{
    mc->desc = "Harman/Becker MMI 3G High (SH7785)";
    mc->init = mmi3g_init;
    mc->default_cpu_type = TYPE_SH7785_CPU;
    mc->default_ram_size = 128 * MiB;
    mc->default_ram_id = "mmi3g.ram";
}

DEFINE_MACHINE("mmi3g", mmi3g_machine_init)
