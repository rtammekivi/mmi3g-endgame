#include <errno.h>
#include "server.h"

int check_range(uint64_t addr, uint64_t size, unsigned flags, uint8_t bus)
{
    struct pci_bus *b = NULL;
    uint64_t base, limit;

    if (bus && (b = find_bus(bus)) == NULL) {
        pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: bus not found %d", __FUNCTION__, bus);
        return EINVAL;
    }
    if (flags & 1) {
        if (bus && (b->io_base || b->io_limit)) {
            base = b->io_base;
            limit = b->io_limit;
        } else {
            base = pci_io_base;
            limit = pci_io_limit;
        }
        if (base == 0xf000 && size == 0xfff)
            limit = 0xffff;
    } else {
        if (bus) {
            if (flags & 0x20) {
                base = b->pmem_base;
                limit = b->pmem_limit;
            } else {
                base = b->mem_base;
                limit = b->mem_limit;
            }
        }
        if (!bus || (!base && !limit)) {
            base = pci_mem_base;
            limit = pci_mem_limit;
        }
    }
    if (addr >= base && addr + size - 1 <= limit)
        return 0;
    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "Range failed %llx - %llx", addr, size);
    return 1;
}
