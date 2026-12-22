#include <stdio.h>
#include <stdlib.h>
#include "module.h"

static const module_known_t known_modules[] = {
    { { 0x53, 2, 1, 6, 8, 0x44, 0x5a, 0xff }, 0, 1 },
    { { 0x53, 2, 1, 5, 8, 0x43, 0x4a, 0xff }, 2, 1 },
    { { 0x53, 2, 1, 4, 8, 0x03, 0x3a, 0xff }, 2, 1 },
    { { 0x53, 2, 1, 3, 7, 0x48, 0x3a, 0xff }, 2, 1 },
    { { 0x53, 2, 1, 2, 7, 0x19, 0x1a, 0xff }, 2, 1 },
    { { 0x53, 2, 1, 1, 7, 0x11, 0x3a, 0xff }, 2, 1 },
    { { 0 } },
};

static module_info_t *module;
static char version[80];

static uint8_t module_byte(volatile uint8_t *reg, uint8_t index)
{
    *reg = index;
    return *reg;
}

const module_info_t *module_info(volatile uint32_t *reg)
{
    if (module == NULL) {
        module = malloc(16);
        if (module == NULL)
            return NULL;
        module->module = module_byte((volatile uint8_t *)reg, 0);
        module->major = module_byte((volatile uint8_t *)reg, 1);
        module->minor = module_byte((volatile uint8_t *)reg, 2);
        module->release = module_byte((volatile uint8_t *)reg, 3);
        module->year = module_byte((volatile uint8_t *)reg, 4);
        module->month = module_byte((volatile uint8_t *)reg, 5);
        module->day = module_byte((volatile uint8_t *)reg, 6);
        module->status = module_byte((volatile uint8_t *)reg, 7);
    }
    return module;
}

const char *module_version(volatile uint32_t *reg)
{
    if (module_info(reg) == NULL)
        return NULL;
    snprintf(version, sizeof(version) - 1, "Mod:%02X Date:%02X%02X%02X Ver:%d.%d.%d", module->module, module->year,
             module->month, module->day, module->major, module->minor, module->release);
    return version;
}

const module_known_t *module_find(volatile uint32_t *reg, unsigned major, unsigned minor)
{
    const module_known_t *known = known_modules;
    const module_info_t *m;
    if (module_info(reg) == NULL)
        return NULL;
    m = module;
    for (; known->info.day != 0; known++)
        if (m->module == known->info.module &&
            (*(uint32_t *)&m->year & 0xffffff) == (*(uint32_t *)&known->info.year & 0xffffff))
            return known;
    if (major != 0 && m->major == major && m->minor >= minor)
        return known_modules;
    return NULL;
}
