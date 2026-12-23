#include "server.h"

extern int pci_no_assign __asm__("d_08052444");
extern uint16_t pci_disable_decode(uint8_t bus, uint8_t devfn);
extern void pci_enable_command(uint8_t bus, uint8_t devfn, uint16_t bits);
extern uint64_t bar_size(uint8_t bus, uint8_t devfn, unsigned reg, unsigned type, int is64);
extern int alloc_resource(uint64_t addr, unsigned size, unsigned flags, uint8_t bus);

int scan_windows(uint8_t bus, uint8_t devfn, struct pci_devinfo *dev)
{
	struct pci_res *cur;
	int i, reg, is64;
	unsigned alloc;
	int nbars = 6;
	unsigned cls;
	uint16_t cmd;
	struct pci_bus *b;
	uint32_t bar;
	uint64_t io_xl;
	uint32_t upper;
	uint64_t addr, mem_xl, rom_xl, size;

	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "%s: bus %d - devfn %x", __FUNCTION__, bus, devfn);
	if ((b = find_bus(bus)) == NULL) {
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Unable to find bus", __FUNCTION__);
		return -1;
	}
	cls = dev->class & 0xff0000;
	cmd = pci_disable_decode(bus, devfn);
	alloc = cmd & 3;
	if (!pci_no_assign)
		cmd |= (cls == 0x30000 || cls == 0x60000 || cls == 0xb0000) ? 4 : 0;
	if ((dev->hdr_type & 0x7f) == 2)
		nbars = 1;
	for (i = 0; i < nbars; i++) {
		cur = &dev->res[i];
		reg = i * 4 + 0x10;
		PCI_read_config32(bus, devfn, reg, 1, &bar);
		if (bar & 1) {
			size = bar_size(bus, devfn, reg, 1, 0);
			if (size == 0)
				continue;
			cur->size = size;
			b->io_size += size;
			cur->flags |= 1;
			if (check_range((uint64_t)bar & 0xfffffffcULL, size, cur->flags, bus)) {
				pci_slogf(SLOGC_PCI, _SLOG_WARNING,
				    "Range check failed (IO) - Dev %x - Vend %x - Class %x - Addr %x - Size %llx",
				    dev->device, dev->vendor, dev->class, bar & ~3, size);
				if (cls != 0x10000 && cls != 0x30000)
					alloc = 0;
			}
			if (pci_verbose)
				pci_slogf(SLOGC_PCI, _SLOG_INFO, "IO %x %llx", bar & ~3, size);
			cur->addr = (alloc == 0) ? (bar &= 3) : bar;
			if (alloc == 0 || (bar & ~3) == 0) {
				PCI_write_config32(bus, devfn, reg, 1, &bar);
				continue;
			}
			pci_hw->funcs->xlate(pci_hw_handle, cur->addr, &io_xl, cur->flags | 0x40000000);
			if (alloc_resource((uint64_t)(uint32_t)io_xl & 0xfffffffcULL, size, 2, bus))
				pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc failed %llx - Size %llx", __FUNCTION__, io_xl, size);
			cur->addr = io_xl;
			cur->flags |= 0x80;
			continue;
		}
		is64 = 0;
		if ((bar & 6) == 4) {
			upper = 0;
			PCI_read_config32(bus, devfn, reg + 4, 1, &upper);
			size = upper;
			addr = (size << 32) | bar;
			i++;
			is64 = 1;
		} else
			addr = bar;
		size = bar_size(bus, devfn, reg, 2, is64);
		if (size <= 7)
			continue;
		cur->size = size;
		cur->flags |= 2;
		if (addr & 8) {
			cur->flags |= 0x20;
			b->pmem_size += size;
		} else
			b->mem_size += size;
		if (check_range(addr & ~0xfULL, size, cur->flags, bus)) {
			pci_slogf(SLOGC_PCI, _SLOG_WARNING,
			    "Range check failed (MEM) - Dev %x - Vend %x - Class %x - Addr %llx - Size %llx",
			    dev->device, dev->vendor, dev->class, addr & ~0xfULL, size);
			if (cls != 0x10000 && cls != 0x30000 && cls != 0xb0000)
				alloc = 0;
		}
		if (pci_verbose)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "MEM %llx %llx %s", addr & ~0xfULL, size, (addr & 8) ? "pref" : "");
		cur->addr = (alloc == 0) ? (addr &= 0xf) : addr;
		if (alloc == 0) {
			PCI_write_config32(bus, devfn, reg, 1, &addr);
			if (is64) {
				addr >>= 32;
				PCI_write_config32(bus, devfn, reg + 4, 1, &addr);
			}
		} else {
			pci_hw->funcs->xlate(pci_hw_handle, addr, &mem_xl, cur->flags | 0x40000000);
			if (alloc_resource(mem_xl & ~0xfULL, size, 4, bus))
				pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc failed %llx - Size %llx", __FUNCTION__, mem_xl, size);
			cur->addr = mem_xl;
			cur->flags |= 0x80;
		}
	}
	if (nbars < 6) {
		pci_enable_command(bus, devfn, cmd);
		return 0;
	}
	PCI_read_config32(bus, devfn, 0x30, 1, &bar);
	cur = &dev->rom;
	size = bar_size(bus, devfn, 0x30, 2, 0);
	if (size > 7) {
		cur->addr = (alloc == 0) ? (bar &= 0x7fe) : bar;
		cur->size = size;
		b->mem_size += size;
		cur->flags |= 4;
		if (check_range((uint64_t)bar & 0xfffffffeULL, size, cur->flags, bus) && pci_verbose)
			pci_slogf(SLOGC_PCI, _SLOG_WARNING,
			    "Range check failed (ROM) - Dev %x - Vend %x - Class %x - Addr %x - Size %llx",
			    dev->device, dev->vendor, dev->class, bar & ~1, size);
		if (pci_verbose)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "ROM %x - %llx", bar & ~1, size);
	}
	if (alloc == 0) {
		bar &= 0x7fe;
		PCI_write_config32(bus, devfn, 0x30, 1, &bar);
	} else {
		pci_hw->funcs->xlate(pci_hw_handle, cur->addr, &rom_xl, cur->flags | 0x40000000);
		alloc_resource(rom_xl, size, 4, bus);
		cur->flags |= 0x80;
		pci_enable_command(bus, devfn, cmd);
		if (pci_verbose) {
			for (i = 0; i < 6; i++) {
				cur = &dev->res[i];
				if (cur->flags != 0) {
					if (cur->flags & 1)
						pci_slogf(SLOGC_PCI, _SLOG_INFO, "IO %llx %llx", cur->addr & ~3, cur->size);
					else if (cur->flags & 2)
						pci_slogf(SLOGC_PCI, _SLOG_INFO, "MEM %llx %llx", cur->addr & ~0xf, cur->size);
					else
						pci_slogf(SLOGC_PCI, _SLOG_INFO, "ROM %llx %llx", cur->addr & ~1, cur->size);
				}
			}
		}
	}
	return 0;
}
