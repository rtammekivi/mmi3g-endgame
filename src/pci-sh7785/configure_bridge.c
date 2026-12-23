#include "server.h"

const char s_bus_devfn_dword[] __asm__("s_0804f9e8") = "%s: Bus %x - Devfn %x - dword %x";
const char s_bus_devfunc[] = "%s: bus %d - devfunc %x";
const char s_configure_bridge[] = "configure_bridge";

int configure_bridge(uint8_t bus, uint8_t devfn, uint8_t secbus)
{
	uint16_t w;
	uint16_t up;
	uint8_t hdr;
	uint32_t dw;
	uint32_t tmp;
	uint64_t upper;
	uint64_t start, end;
	struct pci_bus *b;

	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, s_bus_devfunc, s_configure_bridge, bus, devfn);
	if ((b = find_bus(secbus)) == NULL && (b = alloc_bus(bus, secbus)) == NULL)
		return -1;
	if (PCI_read_config8(bus, devfn, 0x0e, 1, &hdr) != 0)
		return -1;
	hdr &= 0x7f;
	if (hdr == 0) {
		b->io_base = pci_io_base;
		b->io_limit = pci_io_limit;
		b->mem_base = pci_mem_base;
		b->mem_limit = pci_mem_limit;
		return 0;
	}
	PCI_read_config32(bus, devfn, 0x18, 1, &dw);
	dw = (((dw & ~0xff) | bus) & ~0xff00 | secbus << 8) & ~0xff0000 | 0xff0000;
	PCI_write_config32(bus, devfn, 0x18, 1, &dw);
	PCI_read_config16(bus, devfn, 4, 1, &w);
	w |= 4;
	PCI_write_config16(bus, devfn, 4, 1, &w);
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, s_bus_devfn_dword, s_configure_bridge, bus, devfn, dw);
	if (hdr == 1) {
		if (PCI_read_config16(bus, devfn, 0x1c, 1, &w) != 0)
			return -1;
		up = 0;
		if ((w & 0xf) && PCI_read_config16(bus, devfn, 0x30, 1, &up) != 0)
			return -1;
		b->io_base = (up << 16) | ((uint64_t)(w & 0xf0) << 8);
		up = 0;
		if ((w & 0xf00) && PCI_read_config16(bus, devfn, 0x32, 1, &up) != 0)
			return -1;
		b->io_limit = ((up << 16) | (uint64_t)(w & 0xf000)) + 0xfff;
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: bus %d iostart %llx - ioend %llx", s_configure_bridge, bus, b->io_base,
				b->io_limit);
		if (!(b->io_limit >= b->io_base))
			b->io_base = b->io_limit = 0;
		else if (check_range(b->io_base, b->io_limit - b->io_base, 1, bus) != 0) {
			b->io_base = b->io_limit = 0;
			w = 0xff;
			PCI_write_config16(bus, devfn, 0x1c, 1, &w);
		}

		if (PCI_read_config32(bus, devfn, 0x20, 1, &dw) != 0)
			return -1;
		b->mem_base = (uint64_t)(dw & 0xffff) << 16;
		b->mem_limit = (dw & 0xfff00000) + 0xfffff;
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: bus %d memstart %llx - memend %llx", s_configure_bridge, bus, b->mem_base,
				b->mem_limit);
		if (!(b->mem_limit >= b->mem_base))
			b->mem_base = b->mem_limit = 0;
		else if (check_range(b->mem_base, b->mem_limit - b->mem_base, 2, bus) != 0) {
			b->mem_base = b->mem_limit = 0;
			dw = 0xffff;
			PCI_write_config32(bus, devfn, 0x20, 1, &dw);
		}

		if (PCI_read_config32(bus, devfn, 0x24, 1, &dw) != 0)
			return -1;
		upper = 0;
		if (dw & 0xf) {
			if (PCI_read_config32(bus, devfn, 0x28, 1, &tmp) != 0)
				return -1;
			upper = tmp;
		}
		b->pmem_base = (upper << 32) | ((dw & 0xfff0) << 16);
		upper = 0;
		if (dw & 0xf0000) {
			if (PCI_read_config32(bus, devfn, 0x2c, 1, &tmp) != 0)
				return -1;
			upper = tmp;
		}
		b->pmem_limit = ((upper << 32) | (dw & 0xfff00000ULL)) + 0xfffff;
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: bus %d prefstart %llx - prefend %llx", s_configure_bridge, bus,
				b->pmem_base, b->pmem_limit);
		if (!(b->pmem_limit >= b->pmem_base))
			b->pmem_base = b->pmem_limit = 0;
		else if (check_range(b->pmem_base, b->pmem_limit - b->pmem_base, 2, bus) != 0) {
			b->pmem_base = b->pmem_limit = 0;
			dw = 0xffff;
			PCI_write_config32(bus, devfn, 0x24, 1, &dw);
		}

		if (b->io_base) {
			pci_hw->funcs->xlate(pci_hw_handle, b->io_base, &start, 0x40000001);
			pci_hw->funcs->xlate(pci_hw_handle, b->io_limit, &end, 0x40000001);
			reserve_resource(start, end, 2, secbus);
		}
		if (b->mem_base) {
			pci_hw->funcs->xlate(pci_hw_handle, b->mem_base, &start, 0x40000002);
			pci_hw->funcs->xlate(pci_hw_handle, b->mem_limit, &end, 0x40000002);
			reserve_resource(start, end, 4, secbus);
		}
		if (b->pmem_base) {
			pci_hw->funcs->xlate(pci_hw_handle, b->pmem_base, &start, 0x40000002);
			pci_hw->funcs->xlate(pci_hw_handle, b->pmem_limit, &end, 0x40000002);
			reserve_resource(start, end, 4, secbus);
		}
	}
	return 0;
}
