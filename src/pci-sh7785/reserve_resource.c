#include "server.h"
#include <sys/rsrcdbmgr.h>

int reserve_resource(uint64_t start, uint64_t end, unsigned flags, uint8_t bus)
{
    rsrc_alloc_t ralloc;

    memset(&ralloc, 0, sizeof ralloc);
    if (make_name(flags, bus) != 0)
        return -1;
    ralloc.flags = RSRCDBMGR_FLAG_NAME;
    ralloc.start = start;
    ralloc.end = end;
    ralloc.name = pci_rsrc_name;
    if (rsrcdbmgr_create(&ralloc, 1) == -1) {
        pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Unable to seed Mem - Start %llx - End %llx", __FUNCTION__,
            ralloc.start, ralloc.end);
        return -1;
    }
    if (pci_verbose)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: Start %llx - End %llx - Name %s", __FUNCTION__, ralloc.start,
            ralloc.end, ralloc.name);
    return 0;
}
