#include <ctype.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

#define BUFFER_SIZE 0x1000
#define LINE_SIZE 200

int read_config(void **handle, int fd, device_t **devices, int *num, area_t *areas)
{
    int state = SECTION_NONE;
    int errors;
    int line;
    char *text;
    char *buffer;
    int len;
    char *in;
    char *end;
    char *out;
    char c;
    device_t *dev;
    device_t *last;

    if (devices == NULL) {
        hb_error("No destination for device handle");
        return 1;
    }
    if (num == NULL) {
        hb_error("No destination for num devices");
        return 1;
    }
    errors = 0;
    line = 0;
    last = *devices;
    buffer = malloc(BUFFER_SIZE);
    if (buffer != NULL) {
        text = malloc(LINE_SIZE);
        if (text != NULL) {
            len = 0;
            out = text;
            end = buffer;
            in = buffer;
            do {
                if (in == end) {
                    len = read(fd, buffer, BUFFER_SIZE);
                    if (len == -1) {
                        hb_error("Read error <%s>", strerror(errno));
                        len = 0;
                    }
                    end = buffer + len;
                    in = buffer;
                }
                while (in < end && state != SECTION_DONE) {
                    c = *in++;
                    if (!isspace(c)) {
                        *out++ = c;
                    } else if (c == '\n') {
                        line++;
                        *out = 0;
                        out = text;
                        if (*text) {
                            dev = parse_line(handle, text, &state, areas, line, &errors);
                            if (dev != NULL) {
                                dev->shadow = find_shadow(*devices, dev->offset);
                                if (dev->shadow == NULL) {
                                    dev->shadow = malloc(sizeof(*dev->shadow));
                                    if (dev->shadow != NULL) {
                                        *dev->shadow = 0;
                                        dev->own_shadow = 1;
                                    } else {
                                        hb_error("Internal error, can't alloc mem for shadow");
                                        errors++;
                                    }
                                }
                                dev->next = NULL;
                                if (last == NULL)
                                    *devices = dev;
                                else
                                    last->next = dev;
                                last = dev;
                                *num = dev->index + 1;
                            }
                        }
                    }
                }
            } while (len != 0 && state != SECTION_DONE);
            free(text);
        } else {
            hb_error("cannot allocate memory for line read");
            errors++;
        }
        free(buffer);
    } else {
        hb_error("cannot allocate memory for file buffer");
        errors++;
    }
    if (state == SECTION_NONE) {
        hb_error("No valid device section found");
        errors++;
    }
    return errors;
}

void status_device_add(device_t **devices, int *num)
{
    device_t *dev;

    if (devices == NULL) {
        hb_error("No device table");
    } else if (num == NULL) {
        hb_error("No destination for num devices");
    } else {
        dev = malloc(sizeof(*dev));
        if (dev != NULL) {
            dev->index = (*num)++;
            dev->attr = NULL;
            dev->name = "Status";
            dev->bits = 0;
            dev->shift = 0;
            dev->access = ACCESS_WOC;
            dev->init = INIT_NO;
            dev->negate = NEGATE_NO;
            dev->visible = VISIBLE_YES;
            dev->type = DEV_PCI;
            dev->offset = 0;
            dev->pci = NULL;
            dev->cpu = NULL;
            dev->reg = 0;
            dev->value = 0;
            dev->width = 0;
            dev->own_shadow = 0;
            dev->devctl = status_devctl;
            dev->next = *devices;
            *devices = dev;
        }
    }
}
