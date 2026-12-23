#include "server.h"
#include <stddef.h>
#include <hw/pci.h>

extern int pci_no_enable __asm__("d_08052440");

int PCI_read_config8(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
{
	uint32_t tmp[64], *p;
	int i, words;
	int status;
	unsigned off;

	if (count > sizeof(tmp))
		return PCI_BUFFER_TOO_SMALL;
	off = offset & ~3;
	words = (count + 3) >> 2;
	if (words > 64)
		words = 64;
	for (i = 0, p = tmp; i < words; i++, p++, off += 4) {
		status = pci_hw->funcs->read(pci_hw_handle, bus, devfn, off, 4, p);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
	}
	memcpy(buf, (char *)tmp + (offset & 3), count);
	return 0;
}

int PCI_read_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
{
	uint16_t tmp[128], *p;
	uint32_t v;
	int i, words;
	int status;
	unsigned off;

	if (count * 2 > sizeof(tmp))
		return PCI_BUFFER_TOO_SMALL;
	if (offset & 1)
		return PCI_BAD_REGISTER_NUMBER;
	words = (count + 1) >> 1;
	off = offset & ~3;
	if (words > 64)
		words = 64;
	for (i = 0, p = tmp; i < words; i++, off += 4) {
		status = pci_hw->funcs->read(pci_hw_handle, bus, devfn, off, 4, &v);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
		*p++ = v;
		*p++ = v >> 16;
	}
	memcpy(buf, (char *)tmp + (offset & 3), count * 2);
	return 0;
}

int PCI_read_config32(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, void *buf)
{
	unsigned i;
	int status;
	uint32_t *p;

	if (offset & 3)
		return PCI_BAD_REGISTER_NUMBER;
	for (i = 0, p = buf; i < count; i++, p++, offset += 4) {
		status = pci_hw->funcs->read(pci_hw_handle, bus, devfn, offset, 4, p);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
	}
	return 0;
}

int PCI_write_config8(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
{
	uint32_t tmp[64], *p;
	int i, words;
	int status;
	unsigned off;

	if (count > sizeof(tmp))
		return PCI_BUFFER_TOO_SMALL;
	words = (count + 3) >> 2;
	off = offset & ~3;
	if (words > 64)
		words = 64;
	for (i = 0, p = tmp; i < words; i++, p++, off += 4) {
		status = pci_hw->funcs->read(pci_hw_handle, bus, devfn, off, 4, p);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
	}
	memcpy((char *)tmp + (offset & 3), buf, count);
	for (off = offset & ~3, i = 0, p = tmp; i < words; i++, p++, off += 4) {
		status = pci_hw->funcs->write(pci_hw_handle, bus, devfn, off, 4, *p);
		if (status != 0)
			return status;
	}
	return 0;
}

int PCI_write_config16(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
{
	uint16_t tmp[128], *p;
	const uint16_t *s;
	uint32_t v;
	int i, words;
	int status;
	unsigned off;

	if (count * 2 > sizeof(tmp))
		return PCI_BUFFER_TOO_SMALL;
	if (offset & 1)
		return PCI_BAD_REGISTER_NUMBER;
	words = (count + 1) >> 1;
	off = offset & ~3;
	if (words > 64)
		words = 64;
	for (i = 0, p = tmp; i < words; i++, off += 4) {
		status = pci_hw->funcs->read(pci_hw_handle, bus, devfn, off, 4, &v);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
		*p++ = v;
		*p++ = v >> 16;
	}
	for (i = 0, p = (uint16_t *)((char *)tmp + (offset & 3)), s = buf; i < count; i++)
		*p++ = *s++;
	for (i = 0, p = tmp, off = offset & ~3; i < words; i++, off += 4) {
		v = *p++;
		v |= *p++ << 16;
		status = pci_hw->funcs->write(pci_hw_handle, bus, devfn, off, 4, v);
		if (status != 0)
			return status;
	}
	return 0;
}

int PCI_write_config32(uint8_t bus, uint8_t devfn, unsigned offset, unsigned count, const void *buf)
{
	unsigned i;
	int status;
	const uint32_t *p;

	if (offset & 3)
		return PCI_BAD_REGISTER_NUMBER;
	for (i = 0, p = buf; i < count; i++, p++, offset += 4) {
		uint32_t v = *p;

		status = pci_hw->funcs->write(pci_hw_handle, bus, devfn, offset, 4, v);
		if (status != 0) {
			if (pci_verbose > 3)
				pci_slogf(SLOGC_PCI, 5, "%s: status %x", __FUNCTION__, status);
			return status;
		}
	}
	return 0;
}

void pci_enable_command(uint8_t bus, uint8_t devfn, uint16_t bits)
{
	uint16_t cmd;

	if (pci_no_enable)
		return;
	PCI_read_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
	cmd |= bits;
	PCI_write_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
}

uint16_t pci_disable_decode(uint8_t bus, uint8_t devfn)
{
	uint16_t cmd, old;

	PCI_read_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
	old = cmd;
	if (!pci_no_enable) {
		cmd &= ~(PCI_COMMAND_IO_ENABLE | PCI_COMMAND_MEM_ENABLE);
		PCI_write_config16(bus, devfn, offsetof(struct _pci_config_regs, Command), 1, &cmd);
	}
	return old;
}

struct pci_bus *find_bus(uint8_t bus)
{
	struct pci_bus *b = pci_root;

	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, 5, "%s: %d", __FUNCTION__, bus);
	for (;;) {
		if (b == NULL)
			break;
		if (b->bus == bus)
			return b;
		if (b->bus >= bus) {
			if (b->next != NULL) {
				b = b->next;
				continue;
			}
			break;
		}
		if (b->sub < bus) {
			if (b->next != NULL) {
				b = b->next;
				continue;
			}
			if (b->child != NULL) {
				b = b->child;
				continue;
			}
			break;
		}
		if (b->child != NULL) {
			b = b->child;
			continue;
		}
		if (b->next != NULL) {
			b = b->next;
			continue;
		}
		break;
	}
	return NULL;
}
