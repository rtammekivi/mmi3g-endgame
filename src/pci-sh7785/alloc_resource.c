#include <errno.h>
#include "server.h"
#include <sys/rsrcdbmgr.h>

int alloc_resource(uint64_t addr, unsigned size, unsigned flags, uint8_t bus)
{
    rsrc_request_t req;

    if (!addr || !size)
        return 0;
    memset(&req, 0, sizeof req);
    if (make_name(flags, bus) != 0)
        return EINVAL;
    req.end = addr + size;
    req.name = pci_rsrc_name;
    req.start = addr;
    req.length = size;
    req.flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME | flags;
    if (rsrcdbmgr_attach(&req, 1) == -1) {
        if (pci_verbose > 2)
            pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Unable to seed resource Addr %llx - Size %x", __FUNCTION__,
                addr, size);
        return ENOMEM;
    }
    return 0;
}
