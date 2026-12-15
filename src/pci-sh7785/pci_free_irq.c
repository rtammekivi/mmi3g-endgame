#include "server.h"
#include <sys/rsrcdbmgr.h>

int pci_free_irq(unsigned irq)
{
    rsrc_request_t req = { 1, 0, irq, irq, RSRCDBMGR_IRQ | RSRCDBMGR_FLAG_RANGE };

    if (rsrcdbmgr_detach(&req, 1) == 0) {
        if (pci_verbose > 2)
            pci_slogf(SLOGC_PCI, _SLOG_INFO, "Free IRQ %d", irq);
        return req.start;
    }
    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: IRQ Free Failed", __FUNCTION__);
    return 0;
}
