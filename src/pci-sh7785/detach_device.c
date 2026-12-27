#include "server.h"

extern uint16_t pci_disable_decode(uint8_t bus, uint8_t devfn);
extern int pci_free_resource(struct pci_res *res, uint8_t bus);
extern int pci_free_irq(unsigned irq);

static inline int power_down(uint8_t bus, uint8_t devfn, uint8_t cap, uint16_t pm)
{
	uint16_t cmd2, cmd, ctl = pm;

	if (PCI_read_config16(bus, devfn, 4, 1, &cmd))
		return 0;
	cmd2 = cmd & ~7;
	if (PCI_write_config16(bus, devfn, 4, 1, &cmd2))
		return 0;
	if (PCI_write_config16(bus, devfn, cap + 4, 1, &ctl))
		return 0;
	if (PCI_write_config16(bus, devfn, 4, 1, &cmd))
		return 0;
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "Powered down bus %x - devfunc %x", bus, devfn);
	return 0;
}

static inline int release(struct pci_devinfo *d)
{
	struct pci_res *rom;
	int i, reg;
	uint32_t zero = 0, prefetch = 0;

	for (i = 0, reg = 0x10; i < 6; i++, reg += 4) {
		struct pci_res *r = &d->res[i];

		prefetch |= r->flags & 0x80;
		if (r->addr && !prefetch) {
			PCI_write_config32(d->bus, d->devfn, reg, 1, &zero);
			r->addr &= (r->addr & 1) ? 3 : 0xf;
		}
	}
	rom = &d->rom;
	prefetch |= rom->flags & 0x80;
	if (rom->addr && !(rom->flags & 0x80)) {
		PCI_write_config32(d->bus, d->devfn, 0x30, 1, &zero);
		rom->addr &= 0x7fe;
	}
	if (d->io_window.addr)
		pci_free_resource(&d->io_window, d->bus);
	if (d->mem_window.addr)
		pci_free_resource(&d->mem_window, d->bus);
	if (d->pmem_window.addr)
		pci_free_resource(&d->pmem_window, d->bus);
	if (d->parent->dev->class == 0x60700)
		return 1;
	if (d->irq != 0 && d->irq != 0xffffffff)
		pci_free_irq(d->irq);
	return prefetch;
}

int detach_device(struct pci_devinfo *dev, struct pci_ocb *ocb, int force)
{
	struct pci_devinfo *d;
	unsigned n, dec, cls, type;
	int keep = 1;
	int ret = 0x86;
	int i;
	int16_t pm;

	for (d = pci_devices; d; d = d->next) {
		if (d == dev) {
			n = d->attach;
			if (n) {
				if (ocb && ocb->nattach) {
					if (force && ocb->nattach == n)
						dec = n;
					else
						dec = 1;
					d->attach -= dec;
					ocb->nattach -= dec;
				} else
					d->attach--;
			} else if (d->r11b)
				d->r11b = n;
			cls = d->r110 & 0xff0000;
			if (!d->r119 && cls && !d->attach && !d->r11b)
				keep = release(d);
			if (ocb && d->attach == 0) {
				n = 0;
				for (i = 0; i < 20; i++) {
					if (ocb->devs[i] == d) {
						ocb->devs[i] = (struct pci_devinfo *)n;
						ocb->ndevs--;
					}
				}
			}
			ret = 0;
			if (d->attach == 0 && d->r11b == 0)
				d->r110 = 0;
			goto out;
		}
	}
	return ret;
out:
	type = d->class & 0xff0000;
	if (type != 0x30000 && type != 0x60000) {
		if (type == 0xb0000)
			return ret;
		if (!d->r119 && !keep)
			pci_disable_decode(d->bus, d->devfn);
		pm = d->pm_ctl;
		if ((pm & 3) && !d->r119 && cls)
			power_down(d->bus, d->devfn, d->pm_cap, pm);
	}
	return ret;
}
