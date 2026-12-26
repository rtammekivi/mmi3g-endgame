#include "fpga.h"

int fpga_regmap_init(regmap_t *map)
{
    switch (map->type) {
    case 0:
        map->regsOffset = 0x08000000;
        map->regsSize = 0x04000000;
        map->vramOffset = 0x0c000000;
        map->pnp = 0x00e00000;
        map->mode = 0;
        map->engine = 0x00200000;
        map->queue = 0x00300000;
        map->vcap = 0x00400000;
        map->irq = 0x00800000;
        map->misc = 0x02000000;
        map->scratch = 0x03000000;
        map->scratchSize = 0x01000000;
        break;
    case 1:
        map->regsOffset = 0x04000000;
        map->regsSize = 0x03000000;
        map->vramOffset = 0x08000000;
        map->pnp = NOT_SET;
        map->mode = 0;
        map->engine = 0x00040000;
        map->queue = 0x00048000;
        map->vcap = 0;
        map->irq = 0x00060000;
        map->misc = 0x00020000;
        map->scratch = 0x02000000;
        map->scratchSize = 0x01000000;
        break;
    case 2:
        map->regsOffset = 0x04000000;
        map->regsSize = 0x04000000;
        map->vramOffset = 0x0e000000;
        map->pnp = NOT_SET;
        map->mode = 0x00010000;
        map->engine = 0x00050000;
        map->queue = 0x00058000;
        map->vcap = 0;
        map->irq = 0x00070000;
        map->misc = 0x00030000;
        map->scratch = 0x03000000;
        map->scratchSize = 0x01000000;
        break;
    default:
        return -1;
    }
    return 0;
}

void fpga_regmap_set_pointers(regptrs_t *regs, regmap_t *map, char *base, char *vram)
{
    if (map->pnp != NOT_SET)
        regs->pnp = base + map->pnp;
    else
        regs->pnp = NULL;
    regs->base = base;
    regs->vram = vram;
    regs->mode = (void *)(base + map->mode);
    regs->engine = (void *)(base + map->engine);
    regs->queue = (void *)(base + map->queue);
    regs->vcap = (void *)(base + map->vcap);
    regs->irq = (void *)(base + map->irq);
    regs->misc = (void *)(base + map->misc);
    regs->scratch = base + map->scratch;
}
