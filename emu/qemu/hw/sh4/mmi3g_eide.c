/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/cutils.h"
#include "qemu/units.h"
#include "qapi/error.h"
#include "hw/core/irq.h"
#include "hw/core/sysbus.h"
#include "hw/ide/mmio.h"
#include "hw/ide/ide-bus.h"
#include "hw/ide/ide-dev.h"
#include "hw/ide/ide-internal.h"
#include "system/dma.h"
#include "system/address-spaces.h"
#include "hw/core/qdev-properties.h"
#include "system/blockdev.h"
#include "hw/sh4/mmi3g.h"

#define XSYS_VERSION 0x08072501
#define MODULE_TABLE 0x2000
#define CD_MODEL "FUJITSU TEN DVD-ROM DV-04 FEAT1"
#define CD_FIRMWARE "1423"
#define FIFO_WINDOW 0x10000
#define STAGE_SIZE (32 * MiB)

#define CTL_WRITE (1u << 4)
#define CTL_FIFO_RST (1u << 5)
#define CTL_DMARQ (1u << 9)

struct MMI3GEide {
    MemoryRegion core;
    MemoryRegion fifo_mr;
    MemoryRegion stage_mr;
    MemoryRegion taskfile;
    AddressSpace stage_as;
    uint8_t *stage;
    DeviceState *ide;
    IDEDMA dma;
    IDEState *active;
    BlockCompletionFunc *cb;
    GByteArray *fifo;
    uint32_t regs[0x10];
    const uint32_t *modules;
    qemu_irq irq;
    bool intrq;
    bool intrq_held;
    bool dma_write_pending;
};

static bool fifo_reading(MMI3GEide *s)
{
    return !(s->regs[0] & CTL_WRITE);
}

static void eide_update(MMI3GEide *s)
{
    qemu_set_irq(s->irq, (s->regs[0x0c / 4] & 1) && !(s->regs[0x10 / 4] & 1));
}

static void eide_intrq(void *opaque, int n, int level)
{
    MMI3GEide *s = opaque;

    if (level && !s->intrq) {
        if (fifo_reading(s) && s->fifo->len) {
            s->intrq_held = true;
        } else {
            s->regs[0x0c / 4] |= 1;
        }
    } else if (!level) {
        s->regs[0x0c / 4] &= ~1;
        s->intrq_held = false;
    }
    s->intrq = level;
    eide_update(s);
}

static bool fifo_dmarq(MMI3GEide *s)
{
    if (fifo_reading(s)) {
        return s->fifo->len;
    }
    return s->active && s->dma_write_pending;
}

static void fifo_drained(MMI3GEide *s)
{
    if (s->intrq_held && !s->fifo->len) {
        s->intrq_held = false;
        s->regs[0x0c / 4] |= 1;
        eide_update(s);
    }
}

static void dma_write_try(MMI3GEide *s)
{
    IDEState *ide = s->active;
    uint32_t total;

    if (!ide || !s->dma_write_pending) {
        return;
    }
    total = ide->nsector * BDRV_SECTOR_SIZE;
    if (s->fifo->len < total) {
        return;
    }
    s->dma_write_pending = false;
    memcpy(s->stage, s->fifo->data, total);
    g_byte_array_remove_range(s->fifo, 0, total);
    s->cb(ide, 0);
}

static MemTxResult fifo_read(void *opaque, hwaddr addr, uint64_t *data,
                             unsigned size, MemTxAttrs attrs)
{
    MMI3GEide *s = opaque;
    uint32_t v = 0;

    if (s->fifo->len < size) {
        return MEMTX_ERROR;
    }
    memcpy(&v, s->fifo->data, size);
    g_byte_array_remove_range(s->fifo, 0, size);
    fifo_drained(s);
    *data = le32_to_cpu(v);
    return MEMTX_OK;
}

static MemTxResult fifo_write(void *opaque, hwaddr addr, uint64_t val,
                              unsigned size, MemTxAttrs attrs)
{
    MMI3GEide *s = opaque;
    uint32_t v = cpu_to_le32(val);

    g_byte_array_append(s->fifo, (uint8_t *)&v, size);
    dma_write_try(s);
    return MEMTX_OK;
}

static const MemoryRegionOps fifo_ops = {
    .read_with_attrs = fifo_read,
    .write_with_attrs = fifo_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static void eide_start_dma(const IDEDMA *dma, IDEState *ide,
                           BlockCompletionFunc *cb)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);

    s->active = ide;
    s->cb = cb;
    if (ide->drive_kind != IDE_CD && ide->dma_cmd == IDE_DMA_WRITE) {
        s->dma_write_pending = true;
        dma_write_try(s);
    } else {
        cb(ide, 0);
    }
}

static int32_t eide_prepare_buf(const IDEDMA *dma, int32_t limit)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);
    IDEState *ide = s->active;

    if (limit > STAGE_SIZE) {
        qemu_log_mask(LOG_UNIMP, "eide: DMA of %d bytes\n", limit);
        return 0;
    }
    qemu_sglist_init(&ide->sg, s->ide, 1, &s->stage_as);
    qemu_sglist_add(&ide->sg, 0, limit);
    ide->io_buffer_size = limit;
    return limit;
}

static void eide_commit_buf(const IDEDMA *dma, uint32_t tx_bytes)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);

    if (s->active && s->active->dma_cmd == IDE_DMA_READ) {
        g_byte_array_append(s->fifo, s->stage, tx_bytes);
    }
}

static int eide_rw_buf(const IDEDMA *dma, bool is_write)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);
    IDEState *ide = s->active;
    int32_t n = ide->io_buffer_size - ide->io_buffer_index;

    if (n <= 0) {
        return 1;
    }
    if (is_write) {
        g_byte_array_append(s->fifo, ide->io_buffer + ide->io_buffer_index, n);
    } else {
        if (s->fifo->len < n) {
            return 0;
        }
        memcpy(ide->io_buffer + ide->io_buffer_index, s->fifo->data, n);
        g_byte_array_remove_range(s->fifo, 0, n);
    }
    ide->io_buffer_index = ide->io_buffer_size;
    return 1;
}

static void eide_set_inactive(const IDEDMA *dma, bool more)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);

    if (!more) {
        s->active = NULL;
        s->dma_write_pending = false;
    }
}

static void eide_dma_nop(const IDEDMA *dma)
{
}

static void eide_dma_reset(const IDEDMA *dma)
{
    MMI3GEide *s = container_of(dma, MMI3GEide, dma);

    s->active = NULL;
    s->dma_write_pending = false;
    s->intrq_held = false;
    g_byte_array_set_size(s->fifo, 0);
}

static const IDEDMAOps eide_dma_ops = {
    .start_dma = eide_start_dma,
    .prepare_buf = eide_prepare_buf,
    .commit_buf = eide_commit_buf,
    .rw_buf = eide_rw_buf,
    .restart_dma = eide_dma_nop,
    .set_inactive = eide_set_inactive,
    .reset = eide_dma_reset,
};

static uint64_t core_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GEide *s = opaque;

    if (addr >= MODULE_TABLE) {
        unsigned i = (addr - MODULE_TABLE) / 4;

        for (unsigned k = 0; k <= i; k++) {
            if (s->modules[k] == 0xffffffff) {
                return 0xffffffff;
            }
        }
        return s->modules[i];
    }
    switch (addr) {
    case 0x00:
        return s->regs[0] | (fifo_dmarq(s) ? CTL_DMARQ : 0);
    case 0x04:
        return 0;
    case 0x14:
        return XSYS_VERSION;
    }
    if (addr < sizeof(s->regs)) {
        return s->regs[addr / 4];
    }
    qemu_log_mask(LOG_UNIMP, "eide: read 0x%04" HWADDR_PRIx "\n", addr);
    return 0;
}

static void core_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    MMI3GEide *s = opaque;

    if (addr == 0x00) {
        if (val & CTL_FIFO_RST) {
            g_byte_array_set_size(s->fifo, 0);
            fifo_drained(s);
        }
        s->regs[0] = val & ~(CTL_FIFO_RST | CTL_DMARQ);
        return;
    }
    if (addr == 0x0c) {
        s->regs[0x0c / 4] &= ~val;
        eide_update(s);
        return;
    }
    if (addr < sizeof(s->regs)) {
        s->regs[addr / 4] = val;
        eide_update(s);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "eide: write 0x%04" HWADDR_PRIx " = 0x%" PRIx64
                  "\n", addr, val);
}

static const MemoryRegionOps core_ops = {
    .read = core_read,
    .write = core_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static MemoryRegion *ide_regs(MMI3GEide *s)
{
    return sysbus_mmio_get_region(SYS_BUS_DEVICE(s->ide), 0);
}

static uint64_t taskfile_read(void *opaque, hwaddr addr, unsigned size)
{
    MMI3GEide *s = opaque;
    uint64_t v = 0;

    memory_region_dispatch_read(ide_regs(s), addr, &v, size_memop(size),
                                MEMTXATTRS_UNSPECIFIED);
    return v;
}

static void taskfile_write(void *opaque, hwaddr addr, uint64_t val,
                           unsigned size)
{
    MMI3GEide *s = opaque;
    IDEState *ide = ide_bus_active_if(IDE_BUS(qdev_get_child_bus(s->ide,
                                                                "ide.0")));

    if (addr >> 2 == 0 && mmi3g_dv04_data_write(ide, val)) {
        return;
    }
    if (addr >> 2 == 7) {
        mmi3g_dv04_command(ide, val);
    }
    memory_region_dispatch_write(ide_regs(s), addr, val, size_memop(size),
                                 MEMTXATTRS_UNSPECIFIED);
}

static const MemoryRegionOps taskfile_ops = {
    .read = taskfile_read,
    .write = taskfile_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
};

MMI3GEide *mmi3g_eide_init(Object *owner, MemoryRegion *bar, hwaddr base,
                           qemu_irq irq, const uint32_t *modules,
                           DriveInfo *master, DriveInfo *slave)
{
    MMI3GEide *s = g_new0(MMI3GEide, 1);
    SysBusDevice *sbd;

    s->modules = modules;
    s->irq = irq;
    memory_region_init_io(&s->core, owner, &core_ops, s, "fpga-eide", 0x4000);
    memory_region_add_subregion(bar, base, &s->core);

    s->ide = qdev_new(TYPE_MMIO_IDE);
    qdev_prop_set_uint32(s->ide, "shift", 2);
    sbd = SYS_BUS_DEVICE(s->ide);
    sysbus_connect_irq(sbd, 0, qemu_allocate_irq(eide_intrq, s, 0));
    sysbus_realize_and_unref(sbd, &error_fatal);
    memory_region_add_subregion_overlap(bar, base + 0x40,
                                        sysbus_mmio_get_region(sbd, 0), 1);
    memory_region_add_subregion_overlap(bar, base + 0x78,
                                        sysbus_mmio_get_region(sbd, 1), 2);
    mmio_ide_init_drives(s->ide, master, slave);
    if (master && master->media_cd) {
        IDEState *cd = &IDE_BUS(qdev_get_child_bus(s->ide, "ide.0"))->ifs[0];

        pstrcpy(cd->drive_model_str, sizeof(cd->drive_model_str), CD_MODEL);
        pstrcpy(cd->version, sizeof(cd->version), CD_FIRMWARE);
        mmi3g_dv04_attach(cd);
        memory_region_init_io(&s->taskfile, owner, &taskfile_ops, s,
                              "fpga-eide-taskfile", 8 << 2);
        memory_region_add_subregion_overlap(bar, base + 0x40, &s->taskfile,
                                            2);
    }

    s->fifo = g_byte_array_new();
    memory_region_init_io(&s->fifo_mr, owner, &fifo_ops, s, "fpga-eide-fifo",
                          FIFO_WINDOW);
    memory_region_add_subregion(bar, base + FIFO_WINDOW, &s->fifo_mr);
    memory_region_init_ram_flags_nomigrate(&s->stage_mr, owner,
                                           base ? "fpga-eide-stage1" :
                                                  "fpga-eide-stage0",
                                           STAGE_SIZE, 0, &error_fatal);
    s->stage = memory_region_get_ram_ptr(&s->stage_mr);
    address_space_init(&s->stage_as, &s->stage_mr, "fpga-eide-stage");
    s->dma.ops = &eide_dma_ops;
    IDE_BUS(QLIST_FIRST(&s->ide->child_bus))->dma = &s->dma;
    return s;
}
