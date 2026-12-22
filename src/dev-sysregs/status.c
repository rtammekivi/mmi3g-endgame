#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int status_devctl(device_t *dev, int op, uint32_t value, size_t *len, char *buffer, uint32_t offset)
{
    device_t *first;
    device_t *entry;
    size_t avail;
    uint32_t reg;
    const char *suffix;
    const char *format;
    char *out;
    size_t size;
    size_t n;
    int used;

    if (dev == NULL) {
        hb_error("No device structure");
        return -1;
    }
    if (len == NULL) {
        hb_error("No buffer len");
        return -1;
    }
    if (buffer == NULL) {
        hb_error("No buffer");
        return -1;
    }
    first = dev->next;
    out = status_buffer;
    size = status_size;
    n = 0;
    if (offset == 0) {
        entry = first;
        while (entry != NULL) {
            if (entry->visible == VISIBLE_YES && entry->devctl == NULL) {
                reg = device_get(entry, NULL, 0);
                used = snprintf(out, size, "%-16s : 0x", entry->name);
                size -= used;
                n += used;
                out += used;
                switch (entry->access) {
                case ACCESS_RMW:
                case ACCESS_WOC:
                    suffix = "";
                    break;
                case ACCESS_WO:
                    suffix = " (last)";
                    break;
                case ACCESS_RO:
                    suffix = " (shadow)";
                    break;
                default:
                    suffix = " (unknown)";
                    break;
                }
                format = "%08X%s\n";
                if (entry->bits != 0) {
                    switch ((entry->bits - 1U) / 4) {
                    case 0:
                        format = "%01X%s\n";
                        break;
                    case 1:
                        format = "%02X%s\n";
                        break;
                    case 2:
                        format = "%03X%s\n";
                        break;
                    case 3:
                        format = "%04X%s\n";
                        break;
                    case 4:
                        format = "%05X%s\n";
                        break;
                    case 5:
                        format = "%06X%s\n";
                        break;
                    case 6:
                        format = "%07X%s\n";
                        break;
                    }
                }
                used = snprintf(out, size, format, reg, suffix);
                size -= used;
                n += used;
                out += used;
            }
            entry = entry->next;
        }
        status_len = n;
    }
    avail = status_len - offset;
    if (*len < avail)
        n = *len;
    else
        n = avail;
    memcpy(buffer, status_buffer + offset, n);
    *len = n;
    return 0;
}
