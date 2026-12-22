#include <stddef.h>
#include <stdint.h>
#include "device.h"

uint32_t *find_shadow(device_t *dev, uint32_t offset)
{
    uint32_t *ret = NULL;
    while (dev != NULL) {
        if (dev->offset == offset) {
            ret = dev->shadow;
            break;
        }
        dev = dev->next;
    }
    return ret;
}
