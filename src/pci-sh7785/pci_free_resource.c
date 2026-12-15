#include <errno.h>
#include "server.h"
#include <sys/rsrcdbmgr.h>

int pci_free_resource(struct pci_res *res, uint8_t bus)
{
    rsrc_request_t req;
    char what[20];
    uint64_t len;
    struct pci_bus *b;
    uint8_t hdr;

    if (bus) {
        if ((b = find_bus(bus)) == NULL)
            return EINVAL;
        hdr = b->dev->hdr_type;
        if (hdr & 2)
            bus = b->pri;
        if (pci_verbose)
            pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "%s: Header Type %x", __FUNCTION__, hdr);
    }
    memset(&req, 0, sizeof req);
    len = res->size > 0x100 ? res->size : 0x100;
    req.length = len;
    if ((res->flags & 2) || (res->flags & 4) || (res->flags & 0x20)) {
        if (make_name(4, bus) != 0)
            return EINVAL;
        req.start = res->addr & ~0xfULL;
        req.flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
        res->addr &= 0xf;
        if (pci_verbose > 2)
            strcpy(what, "Free Memory");
    } else if (res->flags & 1) {
        if (make_name(2, bus) != 0)
            return EINVAL;
        req.start = res->addr & ~0x3ULL;
        req.flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
        res->addr &= 0x3;
        if (pci_verbose > 2)
            strcpy(what, "Free Port");
    } else
        return EINVAL;
    req.end = req.start + req.length - 1;
    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s Start %llx - End %llx - Length %llx - %s", what, req.start, req.end,
            req.length, pci_rsrc_name);
    req.name = pci_rsrc_name;
    if (rsrcdbmgr_detach(&req, 1) == 0) {
        if (pci_verbose > 2)
            pci_slogf(SLOGC_PCI, _SLOG_INFO, "Address = %llx", req.start);
        return 0;
    }
    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, s_failed);
    return EINVAL;
}
