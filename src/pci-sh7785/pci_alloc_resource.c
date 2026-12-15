#include <errno.h>
#include "server.h"
#include <sys/rsrcdbmgr.h>

const char s_failed[] __asm__("s_0804f870") = "Failed";

int pci_alloc_resource(struct pci_res *res, unsigned align, uint8_t bus)
{
    rsrc_request_t req;
    struct pci_bus *b = NULL;
    int i;

    if (res->flags & 0x80)
        return 0;
    if (bus && (b = find_bus(bus)) == NULL)
        return EINVAL;
    memset(&req, 0, sizeof req);
    req.length = res->size > 0x100 ? res->size : 0x100;
    if ((res->flags & 2) || (res->flags & 4) || (res->flags & 0x20)) {
        res->addr &= 0xf;
        for (i = 0; i < pci_nwindows; i++) {
            req.flags = RSRCDBMGR_FLAG_NAME | RSRCDBMGR_FLAG_ALIGN;
            if (make_name(4, bus) != 0)
                return EINVAL;
            if (bus) {
                if (res->flags & 0x20) {
                    pci_hw->funcs->xlate(pci_hw_handle, b->pmem_base, &req.start, 0x40000002);
                    pci_hw->funcs->xlate(pci_hw_handle, b->pmem_limit, &req.end, 0x40000002);
                } else {
                    pci_hw->funcs->xlate(pci_hw_handle, b->mem_base, &req.start, 0x40000002);
                    pci_hw->funcs->xlate(pci_hw_handle, b->mem_limit, &req.end, 0x40000002);
                }
            } else {
                req.start = pci_windows[i].start;
                req.end = pci_windows[i].end;
                req.flags |= RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_TOPDOWN;
            }
            req.align = align ? align : req.length;
            if (req.start == req.end) {
                req.start = req.end = 0;
                req.flags |= RSRCDBMGR_FLAG_TOPDOWN;
            } else
                req.flags |= RSRCDBMGR_FLAG_RANGE;
            req.name = pci_rsrc_name;
            if (pci_verbose > 2)
                pci_slogf(SLOGC_PCI, _SLOG_INFO, "Memory Request Start %llx - End %llx - Size = %llx - Name %s",
                    req.start, req.end, req.length, req.name);
            if (rsrcdbmgr_attach(&req, 1) == 0)
                break;
            if (pci_verbose > 2)
                pci_slogf(SLOGC_PCI, _SLOG_INFO, s_failed);
            if (bus)
                return EINVAL;
        }
    } else if (res->flags & 1) {
        res->addr &= 3;
        if (bus) {
            pci_hw->funcs->xlate(pci_hw_handle, b->io_base, &req.start, 0x40000001);
            pci_hw->funcs->xlate(pci_hw_handle, b->io_limit, &req.end, 0x40000001);
        } else {
            req.end = 0;
            req.start = 0;
        }
        if (make_name(2, bus) != 0)
            return EINVAL;
        req.name = pci_rsrc_name;
        req.align = align ? align : req.length;
        if (req.start == req.end) {
            req.start = pci_io_alloc_base;
            req.end = pci_io_alloc_limit;
            req.flags = RSRCDBMGR_FLAG_TOPDOWN | RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_ALIGN;
        } else
            req.flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_ALIGN;
        req.flags |= RSRCDBMGR_FLAG_NAME;
        if (pci_verbose > 2)
            pci_slogf(SLOGC_PCI, _SLOG_INFO, "Port Request Start %llx - End %llx - Size = %llx - Name %s",
                req.start, req.end, req.length, pci_rsrc_name);
        if (rsrcdbmgr_attach(&req, 1) != 0) {
            if (pci_verbose > 2)
                pci_slogf(SLOGC_PCI, _SLOG_INFO, s_failed);
            return EINVAL;
        }
    } else
        return EINVAL;
    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "Address = %llx - End %llx", req.start, req.end);
    res->addr |= req.start;
    return 0;
}
