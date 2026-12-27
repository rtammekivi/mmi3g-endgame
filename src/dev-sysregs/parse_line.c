#include <ctype.h>
#include <dlfcn.h>
#include <sched.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include <hw/pci.h>
#include "bcmu.h"
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

enum { KEY_REMARK = 1, KEY_DEVICE, KEY_FPGAID, KEY_BCMU, KEY_RSRCDB, KEY_CPURANGE, KEY_CPUDEV };

typedef struct keyword {
    int id;
    const char *open;
    const char *close;
    const struct keyword *next;
} keyword_t;

static const keyword_t keywords[] = {
    { KEY_REMARK, "<remark>", "</remark>", &keywords[1] },
    { KEY_DEVICE, "<device>", "</device>", &keywords[2] },
    { KEY_FPGAID, "<fpgaid>", "</fpgaid>", &keywords[3] },
    { KEY_BCMU, "<bcmu>", "</bcmu>", &keywords[4] },
    { KEY_RSRCDB, "<rsrcdb>", "</rsrcdb>", &keywords[5] },
    { KEY_CPURANGE, "<cpurange>", "</cpurange>", &keywords[6] },
    { KEY_CPUDEV, "<cpudev>", "</cpudev>", NULL },
};

static int section_valid;
static int device_index;

#define SKIP_COMMA(p) \
    do { \
        if (*(p) == ',') \
            (p)++; \
    } while (0)

#define GET_FIRST_WORD(p, buf) \
    do { \
        w = (buf); \
        c = *(p); \
        n = 0; \
        while (c != ',' && c != 0) { \
            if (n < 3) \
                w[n++] = *(p); \
            (p)++; \
            c = *(p); \
        } \
        w[n] = 0; \
    } while (0)

#define GET_WORD(p, buf) \
    do { \
        w = (buf); \
        c = *(p); \
        n = 0; \
        while (c != ',' && c != 0) { \
            if (n < 3) \
                w[n++] = c; \
            (p)++; \
            c = *(p); \
        } \
        w[n] = 0; \
    } while (0)

#define GET_NEXT(p) \
    do { \
        c = *(p); \
        n = 0; \
        while (c != ',' && c != 0) { \
            if (n < 3) \
                w[n++] = c; \
            (p)++; \
            c = *(p); \
        } \
        w[n] = 0; \
    } while (0)

device_t *parse_line(void **handle, char *text, int *state, area_t *areas, int line, int *errors)
{
    char function[32];
    char access_text[4];
    char flag_text[4];
    char visible_text[4];
    char *p;
    const keyword_t *key;
    int id;
    size_t len;
    dev_type_t type;
    char *name = NULL;
    int i;
    char c;
    char *w;
    int n;
    uint32_t offset;
    uint32_t vendor;
    uint32_t device;
    uint32_t reg;
    uint32_t version;
    uint32_t mask;
    uint32_t real;
    access_t access;
    init_t init;
    negate_t negate;
    visible_t visible;
    int ack;
    int retry;
    uint32_t base;
    uint32_t size;
    uint32_t irq;
    uint32_t prio;
    uint32_t bits;
    uint32_t shift;
    uint32_t value;
    uint32_t width;
    uint32_t max_bits;
    int max;
    const char *failure;
    int ret;
    int enable;
    uintptr_t vaddr;
    cpu_area_t *range;
    int error;
    device_t *dev = NULL;
    cpu_area_t *cpu = NULL;
    area_t *pci = NULL;

    if (text == NULL) {
        hb_error("No input line?");
        return NULL;
    }
    if (state == NULL) {
        hb_error("No section found place");
        return NULL;
    }
    if (handle == NULL) {
        hb_error("No place for pci handle");
        return NULL;
    }
    if (errors == NULL) {
        hb_error("No place for error count");
        return NULL;
    }
    id = 0;
    for (key = keywords; key != NULL; key = key->next) {
        len = strlen(key->open);
        if (strncasecmp(text, key->open, len) == 0) {
            id = key->id;
            break;
        }
    }
    p = text + len;
    error = 0;
    type = DEV_PCI;
    switch (id) {
    case KEY_CPUDEV:
        type = DEV_CPU;
    case KEY_DEVICE:
        if (section_valid) {
            n = 0;
            while (!iscntrl(p[n]) && p[n] != ',')
                n++;
            name = malloc(n + 1);
            if (name == NULL) {
                hb_error("[line %d] Error allocating device name string", line);
                error = 1;
            }
            for (i = 0; i < n; i++) {
                if (name != NULL)
                    name[i] = *p;
                p++;
            }
            if (name != NULL)
                name[i] = 0;
            SKIP_COMMA(p);
            offset = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            GET_FIRST_WORD(p, access_text);
            access = 0;
            if (strcmp(w, "RO") == 0)
                access = ACCESS_RO;
            if (strcmp(w, "RMW") == 0)
                access = ACCESS_RMW;
            if (strcmp(w, "WO") == 0)
                access = ACCESS_WO;
            if (strcmp(w, "WOC") == 0)
                access = ACCESS_WOC;
            SKIP_COMMA(p);
            bits = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            shift = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            value = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            GET_WORD(p, flag_text);
            init = 0;
            if (strcmp(w, "YES") == 0)
                init = INIT_YES;
            if (strcmp(w, "NO") == 0)
                init = INIT_NO;
            if (strcmp(w, "POWERON") == 0)
                init = INIT_POWERON;
            SKIP_COMMA(p);
            GET_NEXT(p);
            negate = 0;
            if (strcmp(w, "YES") == 0)
                negate = NEGATE_YES;
            if (strcmp(w, "NO") == 0)
                negate = NEGATE_NO;
            SKIP_COMMA(p);
            width = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            GET_WORD(p, visible_text);
            visible = 0;
            if (strcmp(w, "YES") == 0)
                visible = VISIBLE_YES;
            if (strcmp(w, "NO") == 0)
                visible = VISIBLE_NO;
            SKIP_COMMA(p);
            c = *p;
            n = 0;
            while (c != '<' && c != ',' && c != 0) {
                function[n++] = c;
                p++;
                c = *p;
            }
            function[n] = 0;
            if (key != NULL) {
                if (strncmp(p, key->close, strlen(key->close)) == 0) {
                    if (name == NULL) {
                        hb_error("[line %d] No device name", line);
                        error = 1;
                    }
                    switch (type) {
                    case DEV_PCI:
                        for (pci = areas; pci != NULL; pci = pci->next)
                            if (offset >= pci->base && offset < pci->base + pci->size)
                                break;
                        break;
                    case DEV_CPU:
                        for (cpu = cpu_areas; cpu != NULL; cpu = cpu->next)
                            if (offset >= cpu->base && offset < cpu->base + cpu->size)
                                break;
                        break;
                    default:
                        hb_error("[line %d] unknown device type", line);
                        error = 1;
                        break;
                    }
                    if (width != WIDTH_8 && width != WIDTH_16 && width != WIDTH_32) {
                        hb_error("[line %d] access size invalid", line);
                        error = 1;
                    }
                    max_bits = width * 8;
                    if (bits > max_bits || bits == 0) {
                        hb_error("[line %d] Number of Bits (%d) out of range (1..%d)", line, bits, max_bits);
                        error = 1;
                    }
                    if (shift > max_bits - 1) {
                        hb_error("[line %d] Number of Shifts (%d) out of range (0..%d)", line, shift, max_bits - 1);
                        error = 1;
                    }
                    if (shift + bits > max_bits || shift + bits == 0) {
                        hb_error("[line %d] Sum of Bits and Shifts (%d) out of range (1..%d)", line, shift + bits, max_bits);
                        error = 1;
                    }
                    if (bits < 32 && value >= 1U << bits) {
                        hb_error("[line %d] Default value (0x%08lX) out of range for %d bits", line, value, bits);
                        error = 1;
                    }
                    if (init == 0) {
                        hb_error("[line %d] Default init mode invalid", line);
                        error = 1;
                    }
                    if (negate == 0) {
                        hb_error("[line %d] Negate mode invalid", line);
                        error = 1;
                    }
                    if (access == 0) {
                        hb_error("[line %d] Access mode invalid", line);
                        error = 1;
                    }
                    if (visible == 0) {
                        hb_error("[line %d] Visibility mode invalid", line);
                        error = 1;
                    }
                    if ((type == DEV_PCI && pci != NULL) || (type == DEV_CPU && cpu != NULL)) {
                        if (!error) {
                            dev = malloc(sizeof(*dev));
                            if (dev != NULL) {
                                dev->index = device_index++;
                                dev->name = name;
                                dev->attr = NULL;
                                dev->type = type;
    if (type == DEV_PCI) {
                                    if (pci != NULL) {
                                        offset -= pci->base;
                                        dev->offset = offset;
                                        dev->pci = pci;
                                        dev->cpu = NULL;
                                    }
                                } else if (cpu != NULL) {
                                    dev->offset = offset - cpu->base;
                                    dev->pci = NULL;
                                    dev->cpu = cpu;
                                }
                                dev->reg = 0; dev->bits = bits; dev->shift = shift; dev->width = width; dev->value = value; dev->access = access; dev->init = init; dev->negate = negate; dev->own_shadow = 0; dev->visible = visible; dev->devctl = NULL;
    if (dll_handle != NULL && function[0] != 0 && strcmp(function, "NULL") != 0) {
                                    dev->devctl = dlsym(dll_handle, function);
                                    if (dev->devctl == NULL) {
                                        hb_error("[line %d] function not found", line);
                                        error = 1;
                                    }
                                }
                            }
                        } else {
                            hb_error("[line %d] line ignored", line);
                            error = 1;
                        }
                    } else if (verbose > 0) {
                        hb_error("[line %d] Device address out of range, ignored", line);
                    }
                } else {
                    hb_error("[line %d] Device line error", line);
                    error = 1;
                }
            } else {
                hb_error("[line %d] Internal software error", line);
                error = 1;
            }
        }
        break;
    case KEY_CPURANGE:
        if (*state == SECTION_VALID) {
            base = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            size = strtoul(p, &p, 0);
            if (key == NULL) {
                hb_error("[line %d] Internal software error", line);
            } else if (strncmp(p, key->close, strlen(key->close)) == 0) {
                if (size != 0 && (base & 3) == 0 && (size & 3) == 0) {
                    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Attach to cpudev");
                    vaddr = cpu_map(base, size);
                    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-CPU-Device attached");
                    if (vaddr != (uintptr_t)-1) {
                        range = malloc(sizeof(*range));
                        if (range != NULL) {
                            range->base = base;
                            range->size = size;
                            range->next = cpu_areas;
                            range->vaddr = vaddr;
                            cpu_areas = range;
                            if (verbose > 0)
                                hb_error("CPU range section found <%04X:%04X>", base, size);
                        } else {
                            error = 1;
                            hb_error("No mem for cpu range element");
                        }
                    } else {
                        error = 1;
                        hb_error("Attach cpu range failed");
                    }
                } else {
                    error = 1;
                    hb_error("[line %d] format error <%s>", line, text);
                }
            } else {
                error = 1;
                hb_error("[line %d] format error <%s>", line, text);
            }
        }
        break;
    case KEY_FPGAID:
        section_valid = 0;
        if (*state == SECTION_VALID) {
            *state = SECTION_DONE;
        } else if (*state == SECTION_NONE) {
            vendor = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            device = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            reg = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            version = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            mask = strtoul(p, &p, 0);
            if (key != NULL) {
                if (strncmp(p, key->close, strlen(key->close)) == 0) {
                    if (vendor <= 0xffff && device <= 0xffff) {
                        uint16_t vid = vendor;
                        uint16_t did = device;
                        if (vid == 0xffff && did == 0xffff) {
                            hb_error("Test mode selected");
                            section_valid = 1;
                            *state = SECTION_VALID;
                        } else if (vid == 0 && did == 0xffff) {
                            hb_error("cpu register access mode selected");
                            section_valid = 1;
                            *state = SECTION_VALID;
                        } else {
                            TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Attach PCI");
                            if (pci_server == -1)
                                pci_server = pci_attach(0);
                            if (pci_server != -1) {
                                TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Attach to device");
                                int ret = fpga_attach(handle, vid, did, areas);
                                TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Device attached");
                                if (ret == 0) {
                                    char *vaddr = NULL;
                                    for (pci = areas; pci != NULL; pci = pci->next)
                                        if (reg >= pci->base && reg < pci->base + pci->size) {
                                            vaddr = (char *)pci->vaddr;
                                            break;
                                        }
                                    if (vaddr != NULL) {
                                        real = *(uint32_t *)(vaddr + reg);
                                        if ((real & mask) == (version & mask)) {
                                            if (verbose > 0)
                                                hb_error("Valid section found <%04X:%04X:%08X:%08X>", vid, did, real,
                                                         mask);
                                            section_valid = 1;
                                            *state = SECTION_VALID;
                                        } else if (verbose > 2)
                                            hb_error("Section version mismatch file<0x%08lX> real<0x%08lX>", version,
                                                     real);
                                    } else {
                                        hb_error("Section register not in valid section");
                                    }
                                    if (*state != SECTION_VALID && *handle != NULL && pci_detach_device(*handle) != 0)
                                        hb_error("Detach device failed");
                                } else if (verbose > 2)
                                    hb_error("Specified FPGA not found");
                            } else {
                                error = 1;
                                hb_error("[line %d] Can't attach PCI-Server", line);
                            }
                        }
                    } else {
                        error = 1;
                        hb_error("[line %d] format error <%s>", line, text);
                    }
                } else {
                    error = 1;
                    hb_error("[line %d] format error <%s>", line, text);
                }
            } else {
                hb_error("[line %d] Internal software error", line);
            }
        }
        break;
    case KEY_BCMU:
        if (section_valid) {
            offset = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            irq = strtoul(p, &p, 0);
            SKIP_COMMA(p);
            GET_FIRST_WORD(p, flag_text);
            ack = 0;
            if (strcmp(w, "YES") == 0)
                ack = 1;
            SKIP_COMMA(p);
            GET_NEXT(p);
            retry = -1;
            if (strcmp(w, "NO") == 0)
                retry = 0;
            if (strcmp(w, "YES") == 0)
                retry = 1;
            SKIP_COMMA(p);
            prio = strtoul(p, &p, 0);
            if (key != NULL) {
                if (strncmp(p, key->close, strlen(key->close)) == 0) {
                    if (ack == -1) {
                        hb_error("[line %d] BCMU Ack invalid", line);
                        error = 1;
                    }
                    if (retry == -1) {
                        hb_error("[line %d] BCMU Retry invalid", line);
                        error = 1;
                    }
                    if (irq > 14) {
                        hb_error("[line %d] BCMU Interrupt line value (0x%08lX) out of range (0..15)", line, irq);
                        error = 1;
                    }
                    max = sched_get_priority_max(sched_getscheduler(0));
                    if (prio > max) {
                        hb_error("[line %d] BCMU Interrupt priority value (0x%08lX) out of range (0..%d)", line, prio, max);
                        error = 1;
                    }
                    if (!error) {
                        if (max > 0)
                            failure = "Can't map BCMU device memory";
                        if (bcmu_attach((uint32_t)handle, offset, irq & 0xf, ack, retry, prio) != 0)
                            hb_error(failure);
                        else if (verbose > 2)
                            hb_error("BCMU attached Base 0x%08lX, Intr %d, Ack %d, Rtry %d", offset, irq & 0xf, ack, retry);
                    }
                } else {
                    error = 1;
                    hb_error("[line %d] format error <%s>", line, text);
                }
            } else {
                hb_error("[line %d] Internal software error", line);
            }
        }
        break;
    case KEY_RSRCDB:
        if (section_valid) {
            GET_FIRST_WORD(p, flag_text);
            enable = 0;
            if (strcmp(w, "YES") == 0)
                enable = 1;
            SKIP_COMMA(p);
            prio = strtoul(p, &p, 0);
            if (key != NULL) {
                if (strncmp(p, key->close, strlen(key->close)) == 0) {
                    if (enable) {
                        ret = register_dma_channels(20001, verbose + 2, pci_info.dev.VendorId, pci_info.dev.DeviceId, prio);
                        if (verbose > 2)
                            hb_error("[line %d] rsrc init %d", line, ret);
                        if (ret != 0) {
                            error = 1;
                            hb_error("[line %d] rsrc error %d <%s>", line, ret, strerror(ret));
                        }
                    }
                } else {
                    error = 1;
                    hb_error("[line %d] format error <%s>", line, text);
                }
            } else {
                hb_error("[line %d] Internal software error", line);
            }
        }
        break;
    case KEY_REMARK:
        if (verbose > 3)
            hb_error("[line %d] Remark line found<%s>", line, text);
        break;
    default:
        error = 1;
        hb_error("[line %d] Unknown line<%s>", line, text);
        break;
    }
    if (errors != NULL) {
        if (error)
            (*errors)++;
    }
    return dev;
}
