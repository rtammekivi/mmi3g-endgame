#ifndef SYSREGS_H
#define SYSREGS_H

#include <hw/pci.h>

extern int verbose;
extern int poweron;
extern int foreground;
extern int dma_delay;
extern const char *config_file;
extern void *dll_handle;
extern int pci_server;
extern void *fpga_handle;
extern void *pci_handle;
extern void *status_buffer;
extern struct {
    struct pci_dev_info dev;
    uint32_t reserved[8];
} __attribute__((packed)) pci_info;

void shutdown(int status);
void signal_handler(int signo);

#endif
