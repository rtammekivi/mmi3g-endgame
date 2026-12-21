/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qapi/error.h"
#include "hw/core/sysbus.h"
#include "hw/core/irq.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-properties-system.h"
#include "hw/sh4/sh.h"
#include "hw/sh4/sh7785.h"
#include "hw/timer/tmu012.h"
#include "system/system.h"
#include "target/sh4/cpu.h"
#include "exec/cputlb.h"
#include "accel/tcg/cpu-ops.h"
#include "exec/gdbstub.h"
#include "gdbstub/helpers.h"

enum {
    M_TMU0, M_TMU1, M_TMU2, M_TICPI, M_TMU3, M_TMU4, M_TMU5,
    M_SCIF0, M_SCIF1, M_SCIF2, M_SCIF3, M_SCIF4, M_SCIF5, M_WDT,
    M_HUDI, M_DMAC0, M_DMAC1, M_HAC0, M_HAC1, M_PCISERR, M_PCIINTA,
    M_PCIINTB, M_PCIINTC, M_PCIINTD, M_PCIC5, M_SIOF, M_HSPI, M_MMCIF,
    M_FLCTL, M_GPIO, M_SSI0, M_SSI1, M_DU, M_GDTA,
    M_IRQ0, M_IRQ7 = M_IRQ0 + 7,
    M_COUNT
};

static const struct {
    int8_t msk;
    uint8_t pri, shift;
} modules[M_COUNT] = {
    [M_TMU0] = { 0, 0, 24 },  [M_TMU1] = { 0, 0, 16 },
    [M_TMU2] = { 0, 0, 8 },   [M_TICPI] = { 0, 0, 0 },
    [M_TMU3] = { 1, 1, 24 },  [M_TMU4] = { 1, 1, 16 },
    [M_TMU5] = { 1, 1, 8 },
    [M_SCIF0] = { 2, 2, 24 }, [M_SCIF1] = { 3, 2, 16 },
    [M_SCIF2] = { 4, 2, 8 },  [M_SCIF3] = { 5, 2, 0 },
    [M_SCIF4] = { 6, 3, 24 }, [M_SCIF5] = { 7, 3, 16 },
    [M_WDT] = { 8, 3, 8 },
    [M_HUDI] = { 9, 4, 24 },  [M_DMAC0] = { 10, 4, 16 },
    [M_DMAC1] = { 11, 4, 8 },
    [M_HAC0] = { 12, 5, 24 }, [M_HAC1] = { 13, 5, 16 },
    [M_PCISERR] = { 14, 5, 8 }, [M_PCIINTA] = { 15, 5, 0 },
    [M_PCIINTB] = { 16, 6, 24 }, [M_PCIINTC] = { 17, 6, 16 },
    [M_PCIINTD] = { 18, 6, 8 }, [M_PCIC5] = { 19, 6, 0 },
    [M_SIOF] = { 20, 7, 24 }, [M_HSPI] = { 21, 7, 16 },
    [M_MMCIF] = { 22, 7, 8 },
    [M_FLCTL] = { 23, 8, 24 }, [M_GPIO] = { 24, 8, 16 },
    [M_SSI0] = { 26, 8, 8 },  [M_SSI1] = { 25, 8, 0 },
    [M_DU] = { 27, 9, 24 },   [M_GDTA] = { 28, 9, 16 },
};

static const struct {
    uint16_t vect;
    uint8_t mod;
} lines[] = {
    { 0x560, M_WDT },
    { 0x580, M_TMU0 }, { 0x5a0, M_TMU1 }, { 0x5c0, M_TMU2 },
    { 0x5e0, M_TICPI },
    { 0x600, M_HUDI },
    { 0x620, M_DMAC0 }, { 0x640, M_DMAC0 }, { 0x660, M_DMAC0 },
    { 0x680, M_DMAC0 }, { 0x6a0, M_DMAC0 }, { 0x6c0, M_DMAC0 },
    { 0x6e0, M_DMAC0 },
    { 0x700, M_SCIF0 }, { 0x720, M_SCIF0 }, { 0x740, M_SCIF0 },
    { 0x760, M_SCIF0 },
    { 0x780, M_SCIF1 }, { 0x7a0, M_SCIF1 }, { 0x7c0, M_SCIF1 },
    { 0x7e0, M_SCIF1 },
    { 0x880, M_DMAC1 }, { 0x8a0, M_DMAC1 }, { 0x8c0, M_DMAC1 },
    { 0x8e0, M_DMAC1 }, { 0x900, M_DMAC1 }, { 0x920, M_DMAC1 },
    { 0x940, M_DMAC1 },
    { 0x960, M_HSPI },
    { 0x980, M_SCIF2 }, { 0x9a0, M_SCIF3 }, { 0x9c0, M_SCIF4 },
    { 0x9e0, M_SCIF5 },
    { 0xa00, M_PCISERR }, { 0xa20, M_PCIINTA }, { 0xa40, M_PCIINTB },
    { 0xa60, M_PCIINTC }, { 0xa80, M_PCIINTD },
    { 0xaa0, M_PCIC5 }, { 0xac0, M_PCIC5 }, { 0xae0, M_PCIC5 },
    { 0xb00, M_PCIC5 }, { 0xb20, M_PCIC5 },
    { 0xc00, M_SIOF },
    { 0xd00, M_MMCIF }, { 0xd20, M_MMCIF }, { 0xd40, M_MMCIF },
    { 0xd60, M_MMCIF },
    { 0xd80, M_DU },
    { 0xda0, M_GDTA }, { 0xdc0, M_GDTA }, { 0xde0, M_GDTA },
    { 0xe00, M_TMU3 }, { 0xe20, M_TMU4 }, { 0xe40, M_TMU5 },
    { 0xe80, M_SSI0 }, { 0xea0, M_SSI1 },
    { 0xec0, M_HAC0 }, { 0xee0, M_HAC1 },
    { 0xf00, M_FLCTL }, { 0xf20, M_FLCTL }, { 0xf40, M_FLCTL },
    { 0xf60, M_FLCTL },
    { 0xf80, M_GPIO }, { 0xfa0, M_GPIO }, { 0xfc0, M_GPIO },
    { 0xfe0, M_GPIO },
    { 0x240, M_IRQ0 + 0 }, { 0x280, M_IRQ0 + 1 }, { 0x2c0, M_IRQ0 + 2 },
    { 0x300, M_IRQ0 + 3 }, { 0x340, M_IRQ0 + 4 }, { 0x380, M_IRQ0 + 5 },
    { 0x3c0, M_IRQ0 + 6 }, { 0x200, M_IRQ0 + 7 },
};

#define NR_LINES ARRAY_SIZE(lines)
#define SH7785_PRR 0x240
#define FRQMR1_CLK_MODE20 0x133735fa
#define LINE_IRQ0 (NR_LINES - 8)

struct SH7785State {
    SuperHCPU *cpu;
    struct intc_desc desc;
    struct intc_source src;

    MemoryRegion ccn, ccn_a7, mmct, intc1, intc2, cpg;
    uint32_t cpg_regs[0x40];

    uint8_t *ccn_ram;
    uint32_t pmb_addr[16], pmb_data[16];

    uint32_t icr0, icr1, intpri, intreq, intmsk0, intmsk1, intmsk2;
    uint32_t int2pri[10], int2mskr, int2gpic;
    bool asserted[NR_LINES];
    int irl;
    qemu_irq *irqs;
    qemu_irq irl_in;
};

static int line_level(SH7785State *s, int i)
{
    int m = lines[i].mod;

    if (m >= M_IRQ0) {
        int n = m - M_IRQ0;

        if (s->intmsk0 & (1u << (31 - n))) {
            return 0;
        }
        return (s->intpri >> (28 - 4 * n)) & 0xf;
    }
    if (s->int2mskr & (1u << modules[m].msk)) {
        return 0;
    }
    return ((s->int2pri[modules[m].pri] >> modules[m].shift) & 0x1f) >> 1;
}

static int irl_level(SH7785State *s)
{
    if (s->irl >= 15 || (s->intmsk1 & 0x80000000) ||
        (s->intmsk2 & (1u << (31 - s->irl)))) {
        return 0;
    }
    return 15 - s->irl;
}

static int intc_pending(SH7785State *s, int imask)
{
    int best = -1, best_level = imask;

    if (irl_level(s) > imask) {
        return 0x200 + 0x20 * s->irl;
    }

    for (int i = 0; i < NR_LINES; i++) {
        if (s->asserted[i]) {
            int lvl = line_level(s, i);

            if (lvl > best_level) {
                best_level = lvl;
                best = i;
            }
        }
    }
    return best < 0 ? -1 : lines[best].vect;
}

static void intc_update(SH7785State *s)
{
    bool any = irl_level(s) > 0;

    for (int i = 0; i < NR_LINES; i++) {
        if (s->asserted[i] && line_level(s, i)) {
            any = true;
            break;
        }
    }
    if (any) {
        cpu_interrupt(CPU(s->cpu), CPU_INTERRUPT_HARD);
    } else {
        cpu_reset_interrupt(CPU(s->cpu), CPU_INTERRUPT_HARD);
    }
}

static void intc_set_irq(void *opaque, int n, int level)
{
    SH7785State *s = opaque;

    s->asserted[n] = level;
    intc_update(s);
}

static void intc_set_irl(void *opaque, int n, int code)
{
    SH7785State *s = opaque;

    s->irl = code;
    intc_update(s);
}

static const TCGCPUOps *cpu_tcg_ops;

static void ccn_sync(SH7785State *s)
{
    CPUSH4State *env = &s->cpu->env;

    stl_le_p(s->ccn_ram + 0x00, env->pteh);
    stl_le_p(s->ccn_ram + 0x04, env->ptel);
    stl_le_p(s->ccn_ram + 0x08, env->ttb);
    stl_le_p(s->ccn_ram + 0x0c, env->tea);
    stl_le_p(s->ccn_ram + 0x10, env->mmucr);
    stl_le_p(s->ccn_ram + 0x20, env->tra);
    stl_le_p(s->ccn_ram + 0x24, env->expevt);
    stl_le_p(s->ccn_ram + 0x28, env->intevt);
}

static void sh7785_do_interrupt(CPUState *cs)
{
    CPUSH4State *env = cpu_env(cs);

    cpu_tcg_ops->do_interrupt(cs);
    ccn_sync(container_of(env->intc_handle, SH7785State, desc));
}

static bool sh7785_exec_interrupt(CPUState *cs, int interrupt_request)
{
    CPUSH4State *env = cpu_env(cs);
    SH7785State *s = container_of(env->intc_handle, SH7785State, desc);

    if ((interrupt_request & CPU_INTERRUPT_HARD) &&
        !(env->flags & TB_FLAG_DELAY_SLOT_MASK) && cs->exception_index == -1) {
        int vect = intc_pending(s, (env->sr >> 4) & 0xf);

        if (vect < 0) {
            if (!(env->sr & (1u << SR_BL)) || env->in_sleep) {
                env->in_sleep = 0;
            }
            return true;
        }
        s->src.vect = vect;
    }
    if (cpu_tcg_ops->cpu_exec_interrupt(cs, interrupt_request)) {
        ccn_sync(s);
        return true;
    }
    return false;
}

static void intc_hook_cpu(SH7785State *s)
{
    static TCGCPUOps ops;
    CPUClass *cc = CPU_GET_CLASS(s->cpu);

    if (cc->tcg_ops != &ops) {
        cpu_tcg_ops = cc->tcg_ops;
        ops = *cc->tcg_ops;
        ops.cpu_exec_interrupt = sh7785_exec_interrupt;
        ops.do_interrupt = sh7785_do_interrupt;
        cc->tcg_ops = &ops;
    }
    s->src.pending = 1;
    s->desc.sources = &s->src;
    s->desc.nr_sources = 1;
    s->cpu->env.intc_handle = &s->desc;
}

qemu_irq sh7785_irq_pin(SH7785State *s, int n)
{
    return s->irqs[LINE_IRQ0 + n];
}

qemu_irq sh7785_irl(SH7785State *s)
{
    return s->irl_in;
}

static uint32_t int2a(SH7785State *s, bool masked)
{
    uint32_t v = 0;

    for (int i = 0; i < LINE_IRQ0; i++) {
        int m = lines[i].mod;

        if (s->asserted[i] &&
            !(masked && (s->int2mskr & (1u << modules[m].msk)))) {
            v |= 1u << modules[m].msk;
        }
    }
    return v;
}

static uint64_t intc1_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785State *s = opaque;

    switch (addr) {
    case 0x00:
        return s->icr0;
    case 0x10:
        return s->intpri;
    case 0x1c:
        return s->icr1;
    case 0x24:
        return s->intreq | (s->irl < 15 ? 0x80000000 : 0);
    case 0x44:
        return s->intmsk0;
    case 0x48:
        return s->intmsk1;
    }
    qemu_log_mask(LOG_UNIMP, "sh7785-intc: read 0xffd%05" HWADDR_PRIx "\n",
                  addr);
    return 0;
}

static void intc1_write(void *opaque, hwaddr addr, uint64_t val,
                        unsigned size)
{
    SH7785State *s = opaque;

    switch (addr) {
    case 0x00:
        s->icr0 = val;
        break;
    case 0x10:
        s->intpri = val;
        break;
    case 0x1c:
        s->icr1 = val;
        break;
    case 0x24:
        s->intreq &= val;
        break;
    case 0x44:
        s->intmsk0 |= val;
        break;
    case 0x48:
        s->intmsk1 |= val;
        break;
    case 0x64:
        s->intmsk0 &= ~val;
        break;
    case 0x68:
        s->intmsk1 &= ~val;
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "sh7785-intc: write 0xffd%05" HWADDR_PRIx
                      " = 0x%" PRIx64 "\n", addr, val);
    }
    intc_update(s);
}

static uint64_t intc2_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785State *s = opaque;

    if (addr < 0x28) {
        return s->int2pri[addr / 4];
    }
    switch (addr) {
    case 0x30:
        return int2a(s, false);
    case 0x34:
        return int2a(s, true);
    case 0x38:
        return s->int2mskr;
    case 0x80:
        return s->intmsk2;
    case 0x90:
        return s->int2gpic;
    }
    qemu_log_mask(LOG_UNIMP, "sh7785-intc: read 0xffd4%04" HWADDR_PRIx "\n",
                  addr);
    return 0;
}

static void intc2_write(void *opaque, hwaddr addr, uint64_t val,
                        unsigned size)
{
    SH7785State *s = opaque;

    if (addr < 0x28) {
        s->int2pri[addr / 4] = val;
    } else {
        switch (addr) {
        case 0x38:
            s->int2mskr |= val;
            break;
        case 0x3c:
            s->int2mskr &= ~val;
            break;
        case 0x80:
            s->intmsk2 |= val;
            break;
        case 0x84:
            s->intmsk2 &= ~val;
            break;
        case 0x90:
            s->int2gpic = val;
            break;
        default:
            qemu_log_mask(LOG_UNIMP, "sh7785-intc: write 0xffd4%04"
                          HWADDR_PRIx " = 0x%" PRIx64 "\n", addr, val);
        }
    }
    intc_update(s);
}

static const MemoryRegionOps intc1_ops = {
    .read = intc1_read,
    .write = intc1_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
};

static const MemoryRegionOps intc2_ops = {
    .read = intc2_read,
    .write = intc2_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
};

static void ccn_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    SH7785State *s = opaque;
    CPUSH4State *env = &s->cpu->env;
    uint32_t old = ldl_le_p(s->ccn_ram + (addr & ~3));

    if (size == 4) {
        stl_le_p(s->ccn_ram + addr, val);
    } else if (size == 2) {
        stw_le_p(s->ccn_ram + addr, val);
    } else {
        s->ccn_ram[addr] = val;
    }
    val = ldl_le_p(s->ccn_ram + (addr & ~3));
    addr &= ~3;
    switch (addr) {
    case 0x00:
        if ((env->pteh & 0xff) != (val & 0xff)) {
            tlb_flush(CPU(s->cpu));
        }
        env->pteh = val;
        break;
    case 0x04:
        env->ptel = val;
        break;
    case 0x08:
        env->ttb = val;
        break;
    case 0x0c:
        env->tea = val;
        break;
    case 0x10:
        if (val & MMUCR_TI) {
            cpu_sh4_invalidate_tlb(env);
        }
        env->mmucr = val & ~MMUCR_TI;
        break;
    case 0x20:
        env->tra = val & 0x3fc;
        break;
    case 0x24:
        env->expevt = val & 0xfff;
        break;
    case 0x28:
        env->intevt = val & 0x3fff;
        break;
    case 0x30:
    case 0x40:
    case 0x44:
        stl_le_p(s->ccn_ram + addr, old);
        break;
    case 0x1c:
    case 0x38:
    case 0x3c:
    case 0x70:
    case 0x74:
    case 0x78:
        break;
    default:
        qemu_log_mask(LOG_UNIMP, "sh7785-ccn: write 0xff000%03" HWADDR_PRIx
                      " = 0x%" PRIx64 "\n", addr, val);
    }
    ccn_sync(s);
}

static uint64_t cpg_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785State *s = opaque;

    return s->cpg_regs[addr / 4];
}

static void cpg_write(void *opaque, hwaddr addr, uint64_t val, unsigned size)
{
    SH7785State *s = opaque;

    qemu_log_mask(LOG_UNIMP, "sh7785-cpg: write 0xffc800%02" HWADDR_PRIx
                  " = 0x%" PRIx64 "\n", addr, val);
    s->cpg_regs[addr / 4] = val;
}

static const MemoryRegionOps cpg_ops = {
    .read = cpg_read,
    .write = cpg_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .impl.min_access_size = 4,
    .impl.max_access_size = 4,
};

static const MemoryRegionOps ccn_ops = {
    .write = ccn_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

#define MM_TYPE(a) (((a) >> 24) & 7)
#define MM_IS_PMB(a) (((a) & 0x00f00000) == 0x00100000)

static uint64_t mmct_read(void *opaque, hwaddr addr, unsigned size)
{
    SH7785State *s = opaque;
    CPUSH4State *env = &s->cpu->env;

    switch (MM_TYPE(addr)) {
    case 2:
        return cpu_sh4_read_mmaped_itlb_addr(env, addr);
    case 3:
        return cpu_sh4_read_mmaped_itlb_data(env, addr);
    case 6:
        if (MM_IS_PMB(addr)) {
            return s->pmb_addr[(addr >> 8) & 15];
        }
        return cpu_sh4_read_mmaped_utlb_addr(env, addr);
    case 7:
        if (MM_IS_PMB(addr)) {
            return s->pmb_data[(addr >> 8) & 15];
        }
        return cpu_sh4_read_mmaped_utlb_data(env, addr);
    }
    return 0;
}

static void mmct_write(void *opaque, hwaddr addr, uint64_t val,
                       unsigned size)
{
    SH7785State *s = opaque;
    CPUSH4State *env = &s->cpu->env;

    switch (MM_TYPE(addr)) {
    case 2:
        cpu_sh4_write_mmaped_itlb_addr(env, addr, val);
        break;
    case 3:
        cpu_sh4_write_mmaped_itlb_data(env, addr, val);
        break;
    case 6:
        if (MM_IS_PMB(addr)) {
            s->pmb_addr[(addr >> 8) & 15] = val;
        } else {
            cpu_sh4_write_mmaped_utlb_addr(env, addr, val);
        }
        break;
    case 7:
        if (MM_IS_PMB(addr)) {
            s->pmb_data[(addr >> 8) & 15] = val;
        } else {
            cpu_sh4_write_mmaped_utlb_data(env, addr, val);
        }
        break;
    }
}

static const MemoryRegionOps mmct_ops = {
    .read = mmct_read,
    .write = mmct_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid.min_access_size = 1,
    .valid.max_access_size = 4,
};

static const struct {
    hwaddr base;
    bool split;
} scifs[6] = {
    { 0xffea0000, true },
    { 0xffeb0000, true },
    { 0xffec0000, false },
    { 0xffed0000, false },
    { 0xffee0000, false },
    { 0xffef0000, false },
};

static int line_of(uint16_t vect)
{
    for (int i = 0; i < NR_LINES; i++) {
        if (lines[i].vect == vect) {
            return i;
        }
    }
    g_assert_not_reached();
}

static void map_p4_a7(MemoryRegion *sysmem, MemoryRegion *mr, Object *owner,
                      hwaddr base)
{
    MemoryRegion *alias = g_new(MemoryRegion, 1);

    memory_region_add_subregion(sysmem, base, mr);
    memory_region_init_alias(alias, owner, "a7", mr, 0,
                             memory_region_size(mr));
    memory_region_add_subregion(sysmem, A7ADDR(base), alias);
}

static int plugin_reg_get(CPUState *cs, GByteArray *buf, int n)
{
    CPUSH4State *env = &SUPERH_CPU(cs)->env;

    if (n < 16) {
        bool bank = n < 8 && (env->sr & (1u << SR_MD)) && (env->sr & (1u << SR_RB));
        return gdb_get_reg32(buf, env->gregs[bank ? n + 16 : n]);
    }
    switch (n) {
    case 16:
        return gdb_get_reg32(buf, env->pc);
    case 17:
        return gdb_get_reg32(buf, env->pr);
    default:
        return gdb_get_reg32(buf, cpu_read_sr(env));
    }
}

static void plugin_regs(SuperHCPU *cpu)
{
    static GDBFeature feature;
    GDBFeatureBuilder b;
    CPUState *cs = CPU(cpu);
    char name[8];
    int i;

    gdb_feature_builder_init(&b, &feature, "org.qemu.mmi3g.regs", "mmi3g-regs.xml",
                             cs->gdb_num_regs);
    for (i = 0; i < 16; i++) {
        snprintf(name, sizeof(name), "r%d", i);
        gdb_feature_builder_append_reg(&b, g_strdup(name), 32, i, "uint32", NULL);
    }
    gdb_feature_builder_append_reg(&b, "pc", 32, 16, "uint32", NULL);
    gdb_feature_builder_append_reg(&b, "pr", 32, 17, "uint32", NULL);
    gdb_feature_builder_append_reg(&b, "sr", 32, 18, "uint32", NULL);
    gdb_feature_builder_end(&b);
    gdb_register_coprocessor(cs, plugin_reg_get, NULL, &feature);
}

SH7785State *sh7785_init(SuperHCPU *cpu, MemoryRegion *sysmem,
                         Chardev *scif0)
{
    SH7785State *s = g_new0(SH7785State, 1);
    static const char *const names[4] = { "eri", "rxi", "bri", "txi" };

    s->cpu = cpu;
    plugin_regs(cpu);
    intc_hook_cpu(s);
    s->irqs = qemu_allocate_irqs(intc_set_irq, s, NR_LINES);
    s->irl_in = qemu_allocate_irq(intc_set_irl, s, 0);
    s->irl = 15;
    s->intmsk0 = 0xff000000;
    s->intmsk1 = 0xff000000;
    s->intmsk2 = 0xffffffff;
    s->icr0 = 0x00c00000;

    memory_region_init_rom_device(&s->ccn, NULL, &ccn_ops, s, "sh7785-ccn",
                                  0x1000, &error_fatal);
    s->ccn_ram = memory_region_get_ram_ptr(&s->ccn);
    stl_le_p(s->ccn_ram + 0x30, SUPERH_CPU_GET_CLASS(cpu)->pvr);
    stl_le_p(s->ccn_ram + 0x40, SUPERH_CPU_GET_CLASS(cpu)->cvr);
    stl_le_p(s->ccn_ram + 0x44, SH7785_PRR);
    ccn_sync(s);
    map_p4_a7(sysmem, &s->ccn, NULL, 0xff000000);

    s->cpg_regs[0x14 / 4] = FRQMR1_CLK_MODE20;
    memory_region_init_io(&s->cpg, NULL, &cpg_ops, s, "sh7785-cpg", 0x100);
    map_p4_a7(sysmem, &s->cpg, NULL, 0xffc80000);
    map_p4_a7(sysmem, sh7785_wdt_init(), NULL, 0xffcc0000);

    memory_region_init_io(&s->mmct, NULL, &mmct_ops, s, "sh7785-mmct",
                          0x08000000);
    memory_region_add_subregion(sysmem, 0xf0000000, &s->mmct);

    memory_region_init_io(&s->intc1, NULL, &intc1_ops, s, "sh7785-intc",
                          0x100);
    map_p4_a7(sysmem, &s->intc1, NULL, 0xffd00000);
    memory_region_init_io(&s->intc2, NULL, &intc2_ops, s, "sh7785-intc2",
                          0x100);
    map_p4_a7(sysmem, &s->intc2, NULL, 0xffd40000);

    tmu012_init(sysmem, 0xffd80000, TMU012_FEAT_3CHAN, SH7785_PCK_HZ,
                s->irqs[line_of(0x580)], s->irqs[line_of(0x5a0)],
                s->irqs[line_of(0x5c0)], s->irqs[line_of(0x5e0)]);
    tmu012_init(sysmem, 0xffdc0000, TMU012_FEAT_3CHAN, SH7785_PCK_HZ,
                s->irqs[line_of(0xe00)], s->irqs[line_of(0xe20)],
                s->irqs[line_of(0xe40)], NULL);

    for (int d = 0; d < 2; d++) {
        qemu_irq irqs[6];

        for (int i = 0; i < 6; i++) {
            irqs[i] = s->irqs[line_of((d ? 0x880 : 0x620) + 0x20 * i)];
        }
        sh7785_dmac_init(sysmem, d ? 0xfcc08000 : 0xfc808000, 6 * d, irqs);
    }

    for (int i = 0; i < 6; i++) {
        DeviceState *dev = qdev_new(TYPE_SH7785_SCIF);
        SysBusDevice *sb = SYS_BUS_DEVICE(dev);
        int first = line_of(scifs[i].split ? 0x700 + 0x80 * i : 0x980 +
                            0x20 * (i - 2));

        qdev_prop_set_chr(dev, "chardev",
                          i == 0 && scif0 ? scif0 : serial_hd(i));
        qdev_prop_set_bit(dev, "combined", !scifs[i].split);
        sysbus_realize_and_unref(sb, &error_fatal);
        map_p4_a7(sysmem, sysbus_mmio_get_region(sb, 0), OBJECT(dev),
                  scifs[i].base);
        for (int k = 0; k < (scifs[i].split ? 4 : 1); k++) {
            qdev_connect_gpio_out_named(dev, names[k], 0, s->irqs[first + k]);
        }
    }
    return s;
}
