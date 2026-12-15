#include "server.h"

int make_name(unsigned flags, uint8_t bus)
{
    int n = 0, i, j;
    struct pci_bus *b;
    char tmp[12];
    uint8_t path[4];

    if (flags & 4)
        strcpy(pci_rsrc_name, "pcimemory");
    else if (flags & 2)
        strcpy(pci_rsrc_name, "io");
    else {
        pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Invalid reserve flag %x", __FUNCTION__, flags);
        return -1;
    }
    if (bus) {
        if ((b = find_bus(bus)) == NULL) {
            pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Map not found - bus %d", __FUNCTION__, bus);
            return -1;
        }
        path[n++] = bus;
        if (b->pri)
            for (b = b->parent; b != NULL && b->pri; b = b->parent)
                path[n++] = b->pri;
    }
    path[n++] = 0;
    for (i = 0, j = n - 1; i < n; i++) {
        __asm__("" : : "r"(n));
        sprintf(tmp, "/Bus%d", path[j--]);
        strcat(pci_rsrc_name, tmp);
    }
    return 0;
}
