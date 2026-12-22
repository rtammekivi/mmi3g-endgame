#ifndef SYSREGS_H
#define SYSREGS_H

#include <hw/pci.h>
#include <sys/iofunc.h>

extern int verbose;
extern int poweron;
extern int foreground;
extern int dma_delay;
extern const char *config_file;
extern void *dll_handle;
extern int pci_server;
extern void *fpga_handle;
extern void *pci_handle;
extern int resmgr_id;
extern const int signals[];
extern void *status_buffer;
extern struct {
    struct pci_dev_info dev;
    uint32_t reserved[8];
} __attribute__((packed)) pci_info;

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb);
int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb);
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb);
void *dma_error_thread(void *arg);
void shutdown(int status);
void signal_handler(int signo);

#endif
