#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <hw/inout.h>

struct sh_cpu {
    uint32_t pvr;
    uint32_t pvr_mask;
    uint32_t prr;
    uint32_t prr_mask;
    uint32_t flags;
    const char *name;
};

const struct sh_cpu sh_cpus[] = {
    { 0x10200600, 0xffffff00, 0x900, 0xfffffff0, 0xe40, "SH7780 (1st cut)" },
    { 0x10200a00, 0xffffff00, 0x910, 0xfffffff0, 0xe40, "SH7780 (2nd cut)" },
    { 0x10200a00, 0xffffff00, 0x920, 0xfffffff0, 0xe40, "SH7780 (3rd cut)" },
    { 0x10200a00, 0xffffff00, 0x930, 0xffffff00, 0xe40, "SH7780 (>= 4th cut)" },
    { 0x10300000, 0xffffff00, 0x200, 0xffffff00, 0x640, "SH7785 (1st cut)" },
    { 0x10300400, 0xffffff00, 0x200, 0xffffff00, 0x640, "SH7785 (2nd cut)" },
    { 0x10300700, 0xffffff00, 0x220, 0xfffffff0, 0x640, "SH7785 (3rd cut)" },
    { 0x10300700, 0xffffff00, 0x230, 0xfffffff0, 0x640, "SH7785 (4th cut)" },
    { 0x10300700, 0xffffff00, 0x240, 0xffffff00, 0xe40, "SH7785 (>= 5th cut)" },
    { 0, 0, 0, 0, 0, 0 }
};

const struct sh_cpu *sh_cpu_identify(uint32_t *pvr, uint32_t *prr)
{
    const struct sh_cpu *cpu;
    uint32_t *regs;
    uint32_t v = 0, r = 0;

    regs = (uint32_t *)mmap_device_io(0x18, 0xff000030ULL);
    if (regs != (uint32_t *)MAP_DEVICE_FAILED) {
        v = regs[0];
        r = regs[5];
        munmap_device_io((uintptr_t)regs, 0x14);
    }
    *pvr = v;
    *prr = r;
    for (cpu = sh_cpus; cpu->name != NULL; cpu++)
        if ((v & cpu->pvr_mask) == (cpu->pvr & cpu->pvr_mask) && (r & cpu->prr_mask) == (cpu->prr & cpu->prr_mask))
            return cpu;
    return NULL;
}
