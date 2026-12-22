#include <stddef.h>
#include <stdint.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

static uint32_t read_reg(device_t *dev, int shadow)
{
    uint32_t value = 0;

    if (dev != NULL) {
        if (dev->reg != 0 && !shadow) {
            switch (dev->width) {
            case WIDTH_8:
                value = *(volatile uint8_t *)dev->reg;
                break;
            case WIDTH_16:
                value = *(volatile uint16_t *)dev->reg;
                break;
            case WIDTH_32:
                value = *(volatile uint32_t *)dev->reg;
                break;
            default:
                hb_error("Unknown accessSize inside Get32BitRegVal");
                break;
            }
            if (verbose > 2)
                hb_error("ACCESS: RD 0x%08lX from 0x%08lX", value, dev->offset);
        } else if (dev->shadow != NULL) {
            value = *dev->shadow;
            if (verbose > 2)
                hb_error("ACCESS: SHADOW RD 0x%08lX from 0x%08lX", value, dev->offset);
        }
    } else {
        hb_error("No device pointer");
    }
    return value;
}

uint32_t device_get(device_t *dev, int *len, int shadow)
{
    uint32_t ret;
    uint32_t value;
    uint32_t mask;
    int size;

    if (dev == NULL) {
        hb_error("No device pointer");
        if (len != NULL)
            *len = 0;
        return 0;
    }
    size = ((unsigned)(dev->bits - 1) >> 3) + 1;
    if (len != NULL && *len != 0 && *len != size) {
        hb_error("Try to write wrong size");
        *len = 0;
        return 0;
    }
    if (verbose > 2)
        hb_error("Getting value from register <%04X>, len <%02X>", dev->offset, size);
    ret = 0;
    if (dev->bits != 0) {
        mask = 0xffffffff;
        if (dev->bits < 32)
            mask = (1 << dev->bits) - 1;
        switch (dev->access) {
        case ACCESS_RMW:
        case ACCESS_RO:
            value = read_reg(dev, shadow);
            value >>= dev->shift;
            if (dev->negate == NEGATE_YES)
                value = ~value;
            value &= mask;
            if (len != NULL)
                *len = ((unsigned)(dev->bits - 1) >> 3) + 1;
            ret = value;
            break;
        }
    } else {
        hb_error("Found device with 0 bits");
    }
    return ret;
}

static void write_reg(device_t *dev, uint32_t value, int shadow)
{
    if (dev != NULL) {
        if (dev->reg != 0 && !shadow) {
            if (verbose > 2)
                hb_error("ACCESS: WR 0x%08lX to 0x%08lX", value, dev->offset);
            switch (dev->width) {
            case WIDTH_8:
                *(uint8_t *)dev->reg = value;
                break;
            case WIDTH_16:
                *(uint16_t *)dev->reg = value;
                break;
            case WIDTH_32:
                *(uint32_t *)dev->reg = value;
                break;
            default:
                hb_error("Unknown accessSize inside Write32BitVal");
                break;
            }
        }
        if (dev->shadow != NULL) {
            if (verbose > 2)
                hb_error("ACCESS: SHADOW_WR 0x%08lX to 0x%08lX", value, dev->offset);
            *dev->shadow = value;
        }
    } else {
        hb_error("No device pointer");
    }
}

uint32_t device_set(device_t *dev, uint32_t value, int *len, int shadow)
{
    uint32_t ret = 0;
    uint32_t reg = 0;
    uint32_t mask;
    int size;

    if (dev == NULL) {
        hb_error("No device pointer");
        if (len != NULL)
            *len = 0;
        return 0;
    }
    size = ((unsigned)(dev->bits - 1) >> 3) + 1;
    if (len != NULL && *len != 0 && *len != size) {
        hb_error("Try to read wrong size");
        *len = 0;
        return 0;
    }
    mask = 0xffffffff;
    if (dev->bits < 32)
        mask = (1 << dev->bits) - 1;
    if (dev->negate == NEGATE_YES)
        value = ~value;
    value &= mask;
    mask <<= dev->shift;
    switch (dev->access) {
    case ACCESS_RMW:
        reg = read_reg(dev, 0);
        if (!shadow) {
            reg &= ~mask;
            reg |= value << dev->shift;
        }
        write_reg(dev, reg, shadow);
        ret = reg;
        break;
    case ACCESS_WO:
    case ACCESS_WOC:
        if (!shadow)
            reg = value << dev->shift;
        else if (dev->shadow != NULL)
            reg = *dev->shadow;
        write_reg(dev, reg, shadow);
        ret = reg;
        break;
    case ACCESS_RO:
        size = 0;
        break;
    default:
        size = 0;
        break;
    }
    if (len != NULL)
        *len = size;
    return ret;
}

void device_preset(device_t *dev)
{
    while (dev != NULL) {
        switch (dev->access) {
        case ACCESS_RMW:
            if (dev->init == INIT_YES || (dev->init == INIT_POWERON && poweron))
                device_set(dev, dev->value, NULL, 0);
            else
                device_set(dev, dev->value, NULL, 1);
            break;
        case ACCESS_WO:
            *dev->shadow = device_get(dev, NULL, 0);
            break;
        case ACCESS_WOC:
            *dev->shadow = 0;
            break;
        }
        dev = dev->next;
    }
}
