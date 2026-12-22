#ifndef SYSREGS_H
#define SYSREGS_H

#include <hw/pci.h>

extern int verbose;
extern int poweron;
extern void *pci_handle;
extern struct {
    struct pci_dev_info dev;
    uint32_t reserved[8];
} __attribute__((packed)) pci_info;

#endif
