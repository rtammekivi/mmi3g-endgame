#include "server.h"

struct pci_bus *alloc_bus(uint8_t pri, uint8_t sec)
{
    struct pci_bridge *br = pci_bridges;
    int found = 0;
    struct pci_bus *p = pci_root;
    struct pci_resv *resv;
    struct pci_bus *bus;

    if (pci_verbose > 2)
        pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: %d %d", __FUNCTION__, pri, sec);
    if ((resv = calloc(1, sizeof *resv)) == NULL)
        return NULL;
    if ((bus = calloc(1, sizeof *bus)) == NULL) {
        free(resv);
        return NULL;
    }
    if (sec > pci_max_bus)
        pci_max_bus = sec;
    if (p == NULL)
        pci_root = bus;
    else {
        if ((p = find_bus(pri)) == NULL) {
            free(resv);
            free(bus);
            return NULL;
        }
        bus->parent = p;
        if (p->child == NULL) {
            p->child = bus;
            p->sub = sec;
        } else {
            p = p->child;
            if (p->pri == pri) {
                if (p->next == NULL)
                    p->next = bus;
                else {
                    do
                        p = p->next;
                    while (p->next != NULL);
                    p->next = bus;
                }
            }
        }
    }
    bus->resv = resv;
    *resv = pci_resv_default;
    resv->bus = sec;
    for (; br != NULL; br = br->next) {
        if (br->pri == pri && br->sec == sec) {
            found = 1;
            break;
        }
    }
    bus->pri = pri;
    bus->bus = sec;
    if (found) {
        if (br->sec >= pci_last_bus) {
            pci_last_bus = br->sec + 1;
            pci_root->sub = br->sec;
        }
        bus->sub = br->sub;
    } else {
        if ((uint8_t)(pci_last_bus + 1) < sec) {
            pci_last_bus = sec + 1;
            pci_root->sub = sec;
        } else {
            pci_last_bus++;
            pci_root->sub = pci_last_bus;
        }
    }
    sprintf(bus->name, "bus%02d", sec);
    return bus;
}
