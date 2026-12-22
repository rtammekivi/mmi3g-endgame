#include <stddef.h>
#include <stdlib.h>
#include <sys/slog.h>
#include <hw/pci.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

void shutdown(int status)
{
    if (fpga_handle != NULL) {
        if (pci_detach_device(fpga_handle) != 0)
            hb_error("PCI detach device failed");
        fpga_handle = NULL;
    }
    if (pci_server != -1) {
        if (pci_detach(pci_server) != 0)
            hb_error("PCI detach failed");
        pci_server = -1;
    }
    if (status_buffer != NULL) {
        free(status_buffer);
        status_buffer = NULL;
    }
    hb_process_terminated();
    exit(status);
}

void signal_handler(int signo)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", signo);
    shutdown(0);
}
