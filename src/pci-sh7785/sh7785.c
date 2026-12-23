#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <hw/inout.h>
#include <sys/mman.h>
#include <sys/rsrcdbmgr.h>
#include <sys/syspage.h>
#include "server.h"
#include "sh7785.h"

extern char *pci_cfg_file __asm__("d_08052438");
extern int sh7785_alt_map __asm__("d_080525b0");
extern int load_config(const char *file) __asm__("FUN_08042400");
int detect_cpu(void);
int seed_resources(void);
extern int pci_default_board;
extern unsigned pci_reset_delay __asm__("d_08052098");
extern int pci_pcicr __asm__("d_0805229c");
extern int pci_pciltm __asm__("d_08052298");
extern const char pcicr_bits[];
char *bitmask_snprintf(unsigned long val, const char *p, char *buf, size_t buflen);
extern char *const sh7785_opts[] __asm__("d_080525b4");
extern int sh7785_scan(struct sh7785 *h) __asm__("FUN_0804dd80");
int sh7785_probe(void *hdl);
int errmon_start(struct sh7785 *h);
void errmon_stop(struct sh7785 *h);
extern int pci_irq[16][8] __asm__("d_080525fc");

int sh7785_setup(struct sh7785 *h)
{
	rsrc_request_t req[2];
	rsrc_alloc_t ra[2];
	uintptr_t p;
	int ret;

	if (detect_cpu() == 0)
		return -1;
	if ((ret = load_config(pci_cfg_file)) != 0)
		return -1;
	p = mmap_device_io(8, 0xfe000008ULL);
	out32(p, 1);
	munmap_device_io(p, 8);
	seed_resources();
	memset(req, 0, sizeof(req));
	p = mmap_device_io(4, 0xff000070ULL);
	if ((int)in32(p) < 0)
		sh7785_alt_map = 1;
	else
		sh7785_alt_map = ret;
	munmap_device_io(p, 4);
	req[0].length = 0x40000;
	req[0].align = 0;
	req[0].start = 0xfe040000ULL;
	req[0].end = 0xfe07ffffULL;
	req[0].flags = RSRCDBMGR_MEMORY;
	if (rsrcdbmgr_attach(req, 1) != 0) {
		perror("Unable to allocate PCI CNFG memory space: ");
		return ENOMEM;
	}
	h->cfg_base = 0xfe040000ULL;
	h->regs = mmap_device_memory(0, 0x40000, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, 0xfe040000ULL);
	if (h->regs == MAP_FAILED) {
		perror("Unable to mmap PCI CNFG device memory: ");
		return ENODEV;
	}
	if (sh7785_alt_map) {
		req[0].length = 0x20000000;
		req[0].align = 0;
		req[0].start = 0xc0000000ULL;
		req[0].end = 0xdfffffffULL;
		req[0].flags = RSRCDBMGR_FLAG_RANGE;
		ret = rsrcdbmgr_attach(req, 1);
	} else {
		req[1].length = 0x4000000;
		req[1].align = 0;
		req[1].start = 0x10000000ULL;
		req[1].end = 0x13ffffffULL;
		req[1].flags = RSRCDBMGR_FLAG_RANGE;
		req[0].length = 0x1000000;
		req[0].align = 0;
		req[0].start = 0xfd000000ULL;
		req[0].end = 0xfdffffffULL;
		req[0].flags = RSRCDBMGR_FLAG_RANGE;
		ret = rsrcdbmgr_attach(req, 2);
	}
	if (ret != 0) {
		perror("Unable to allocate PCI memory space1: ");
		return ENOMEM;
	}
	h->mem_base = req[0].start;
	req[0].length = 0x200000;
	req[0].align = 0;
	req[0].start = 0xfe200000ULL;
	req[0].end = 0xfe3fffffULL;
	req[0].flags = RSRCDBMGR_FLAG_RANGE;
	if (rsrcdbmgr_attach(req, 1) != 0) {
		perror("Unable to allocate IO space: ");
		return ENOMEM;
	}
	h->io_base = req[0].start;
	h->io_pci = req[0].start;
	ra[0].start = req[0].start;
	ra[0].end = req[0].start + 0x1fffff;
	ra[0].flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_IO_PORT;
	if (rsrcdbmgr_create(ra, 1) == -1) {
		perror("Unable to create IO space type: ");
		return ENOMEM;
	}
	if (sh7785_alt_map) {
		ra[0].start = 0xc0000000ULL;
		ra[0].end = 0xdfffffffULL;
		ra[0].flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_PCI_MEMORY;
		ret = rsrcdbmgr_create(ra, 1);
	} else {
		ra[1].start = 0x10000000ULL;
		ra[1].end = 0x13ffffffULL;
		ra[1].flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_PCI_MEMORY;
		ra[0].start = 0xfd000000ULL;
		ra[0].end = 0xfdffffffULL;
		ra[0].flags = RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_PCI_MEMORY;
		ret = rsrcdbmgr_create(ra, 2);
	}
	if (ret == -1) {
		perror("Unable to create PCI memory type1: ");
		return ENOMEM;
	}
	return 0;
}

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

int sh7785_init(char *opts, void **hdl)
{
	struct sh7785 *h;
	char *value;
	int ret;

	if ((h = calloc(1, sizeof *h)) == NULL)
		return ENOMEM;
	while (opts && *opts)
		getsubopt(&opts, sh7785_opts, &value);
	if ((ret = sh7785_setup(h)) == 0 && sh7785_probe(h) == 0 && (ret = sh7785_pcic_init(h)) == 0) {
		*hdl = h;
		sh7785_scan(h);
		errmon_start(h);
		return 0;
	}
	free(h);
	return ret;
}

int sh7785_shutdown(void *hdl)
{
	struct sh7785 *h = hdl;

	errmon_stop(h);
	munmap_device_memory(h->regs, 0x40000);
	free(h);
	return 0;
}

static inline uint32_t pcic_read(uint8_t *regs, unsigned off)
{
	return *(volatile uint32_t *)(regs + off);
}

static inline void pcic_write(void *off, uintptr_t regs, uint32_t val)
{
	*(volatile uint32_t *)(regs + (uintptr_t)off) = val;
}

int sh7785_read(void *hdl, unsigned bus, unsigned devfn, unsigned reg, unsigned size, void *val)
{
	struct sh7785 *h = hdl;
	unsigned dev = (devfn >> 3) & 31, func = devfn & 7;
	uint32_t addr, v;

	if (bus > 0xff || dev > 15 || func > 7)
		return -1;
	addr = (bus << 16) | (dev << 11) | (func << 8) | reg | 0x80000000;
	pcic_write((void *)PCIC_PCIPAR, (uintptr_t)h->regs, addr & ~3);
	v = pcic_read(h->regs, PCIC_PCIPDR);
	switch (size) {
	case 1:
		v >>= (addr & 3) << 3;
		*(uint8_t *)val = v;
		break;
	case 2:
		v >>= (addr & 3) << 3;
		*(uint16_t *)val = v;
		break;
	case 4:
		*(uint32_t *)val = v;
		break;
	}
	return 0;
}

int sh7785_write(void *hdl, unsigned bus, unsigned devfn, unsigned reg, unsigned size, uint32_t val)
{
	struct sh7785 *h = hdl;
	unsigned dev = (devfn >> 3) & 31, func = devfn & 7;
	uint32_t addr, old, mask, data, merged;
	uint32_t *pdr;

	if (bus > 0xff || dev > 15 || func > 7)
		return -1;
	addr = (bus << 16) | (dev << 11) | (func << 8) | reg | 0x80000000;
	pcic_write((void *)PCIC_PCIPAR, (uintptr_t)h->regs, addr & ~3);
	pdr = (uint32_t *)(h->regs + PCIC_PCIPDR);
	old = *pdr;
	switch (size) {
	case 1:
		mask = 0xff << ((addr & 3) << 3);
		break;
	case 2:
		mask = 0xffff << ((addr & 3) << 3);
		break;
	default:
		mask = 0xffffffff;
		break;
	}
	data = val;
	merged = old & ~mask;
	data <<= (addr & 3) << 3;
	data &= mask;
	merged |= data;
	*pdr = merged;
	return 0;
}

int sh7785_xlate(void *hdl, uint64_t addr, uint64_t *out, unsigned flags)
{
	if (flags & 0x80000000) {
		if (flags & 1)
			*out = addr - 0xfe200000ULL;
		if (flags & 2)
			*out = addr;
		else if (flags & 4)
			*out = addr;
		if (flags & 8)
			*out = addr - 0xfe200000ULL;
		if (flags & 16)
			*out = addr;
	}
	if (flags & 0x40000000) {
		if (flags & 1)
			*out = addr + 0xfe200000ULL;
		if (flags & 2)
			*out = addr;
		else if (flags & 4)
			*out = addr;
		if (flags & 8)
			*out = addr + 0xfe200000ULL;
		if (flags & 16)
			*out = addr;
	}
	return 0;
}

int sh7785_irq(void *hdl, unsigned bus, unsigned devfn, int *irq, int *nirq)
{
	int i = pci_irq[(devfn >> 3) & 15][devfn & 7];

	if (i >= 0) {
		*nirq = 1;
		*irq = i;
		return 0;
	}
	*nirq = 0;
	return -1;
}

int sh7785_hook_18(void *hdl)
{
	return 0;
}

int sh7785_fast_b2b(void *hdl, unsigned bus, unsigned devfn, const uint8_t *p)
{
	struct sh7785 *h = hdl;

	if (p[3])
		*(volatile uint32_t *)(h->regs + 4) |= 0x200;
	return 0;
}

int sh7785_hook_1c(void *hdl)
{
	return 0;
}
