#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syspage.h>
#include <hw/inout.h>
#include "server.h"
#include "sh7785.h"

extern int pci_default_board;
extern unsigned pci_reset_delay __asm__("d_08052098");
extern int pci_pcicr __asm__("d_0805229c");
extern int pci_pciltm __asm__("d_08052298");
extern int sh7785_alt_map __asm__("d_080525b0");
extern const char pcicr_bits[] __asm__("d_08050b54");

char *bitmask_snprintf(unsigned long val, const char *p, char *buf, size_t buflen);

int sh7785_pcic_init(struct sh7785 *h)
{
	char buf[64];
	struct asinfo_entry *as;
	char *str;
	int n;
	uint64_t total, size;
	uint32_t pcicr;
	uintptr_t p;
	int bits, big;
	uint16_t v;

	if (pci_default_board) {
		PCIC_REG32(h, 0x100) = 0xa5000002;
		delay(2);
	}
	PCIC_REG32(h, 0x100) = 0xa5000000;
	delay(pci_reset_delay > 1000 ? 1000 : pci_reset_delay);
	PCIC_REG32(h, 0x08) = 0x06000000;
	total = 0;
	str = SYSPAGE_ENTRY(strings)->data;
	as = SYSPAGE_ENTRY(asinfo);
	for (n = (unsigned short)(_syspage_ptr->asinfo.entry_size / sizeof(*as)); n; n--, as++) {
		if (strcmp(str + as->name, "ram") == 0) {
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "RAM @%08x..%08x", (unsigned)as->start, (unsigned)as->end);
			total += as->end - as->start + 1;
		}
	}
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "total RAM: %dMB", (int)(total >> 20));
	for (size = 0x100000; size && total > size; size <<= 1)
		;
	switch (size >> 20) {
	case 1:
		bits = 0;
		break;
	case 2:
		bits = 1;
		break;
	case 4:
		bits = 2;
		break;
	case 8:
		bits = 3;
		break;
	case 16:
		bits = 4;
		break;
	case 32:
		bits = 5;
		break;
	case 64:
		bits = 6;
		break;
	case 128:
		bits = 7;
		break;
	case 256:
		bits = 8;
		break;
	case 512:
		bits = 9;
		break;
	default:
		fprintf(stderr, "Unknown ram size defaulting to 128MB\n");
		bits = 7;
		break;
	}
	pcicr = sh_cpu->flags;
	if (pci_pcicr)
		pcicr = pci_pcicr & 0xf4e;
	if (sh7785_alt_map) {
		big = size > 0x10000000;
		PCIC_REG32(h, 0x04) = 0x02b00147;
		PCIC_REG32(h, 0x10) = 0xff000001;
		PCIC_REG32(h, 0x14) = 0x08000000;
		PCIC_REG32(h, 0x18) = big ? 0x40000000 : 0x10000000;
		PCIC_REG32(h, 0x104) = 0x07f00001;
		PCIC_REG32(h, 0x10c) = 0x08000000;
		PCIC_REG32(h, 0x108) = big ? 0x1ff00001 : 0x07f00001;
		PCIC_REG32(h, 0x110) = big ? 0x40000000 : 0x10000000;
		PCIC_REG32(h, 0x1c0) = 0x80003801;
		PCIC_REG32(h, 0x1d0) = 0;
		PCIC_REG32(h, 0x1f0) = 0xc0000000;
		PCIC_REG32(h, 0x1f4) = 0x1ffc0000;
	} else {
		PCIC_REG32(h, 0x04) = 0x02b00147;
		PCIC_REG32(h, 0x10) = 0xff000001;
		PCIC_REG32(h, 0x14) = 0x08000000;
		PCIC_REG32(h, 0x18) = 0x0c000000;
		PCIC_REG32(h, 0x104) = 0x03f00001;
		PCIC_REG32(h, 0x10c) = 0x08000000;
		PCIC_REG32(h, 0x108) = 0x03f00001;
		PCIC_REG32(h, 0x110) = 0x0c000000;
		PCIC_REG32(h, 0x1c0) = 0x80003801;
		PCIC_REG32(h, 0x1d0) = 0;
		PCIC_REG32(h, 0x1e0) = 0xfd000000;
		PCIC_REG32(h, 0x1e4) = 0x00fc0000;
		PCIC_REG32(h, 0x1e8) = 0x10000000;
		PCIC_REG32(h, 0x1ec) = 0x03fc0000;
	}
	PCIC_REG32(h, 0x1f8) = 0;
	PCIC_REG32(h, 0x1fc) = 0x001c0000;
	if (pci_pciltm) {
		*(volatile uint8_t *)(h->regs + 0x0d) = pci_pciltm;
		pci_slogf(SLOGC_PCI, _SLOG_NOTICE, "PCILTM initialized to 0x%x", pci_pciltm);
	}
	PCIC_REG32(h, 0x100) = 0xa5000001 | pcicr;
	pci_slogf(SLOGC_PCI, _SLOG_NOTICE, "PCICR initialized to 0x%s", bitmask_snprintf(pcicr, pcicr_bits, buf, sizeof(buf)));
	p = mmap_device_io(8, 0xffea0080ULL);
	v = in16(p) & 0xf3cf;
	out16(p, v | 0x0c10);
	munmap_device_io(p, 8);
	p = mmap_device_io(8, 0xffea000eULL);
	out16(p, in16(p) & 0xfff3);
	munmap_device_io(p, 8);
	p = mmap_device_io(8, 0xffea0012ULL);
	out16(p, in16(p) & 0xf0ff);
	munmap_device_io(p, 8);
	return 0;
}
