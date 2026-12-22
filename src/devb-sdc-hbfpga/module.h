#ifndef MODULE_H
#define MODULE_H

#include <stdint.h>

typedef struct {
    uint8_t module;
    uint8_t major;
    uint8_t minor;
    uint8_t release;
    uint8_t year;
    uint8_t month;
    uint8_t day;
    uint8_t status;
} module_info_t;

typedef struct {
    module_info_t info;
    uint8_t status;
    int multi_write;
} module_known_t;

const module_info_t *module_info(volatile uint32_t *reg);
const char *module_version(volatile uint32_t *reg);
const module_known_t *module_find(volatile uint32_t *reg, unsigned major, unsigned minor);

#endif
