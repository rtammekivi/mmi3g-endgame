#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/rsrcdbmgr.h>
#include <hw/inout.h>
#include "sh7785.h"

extern char *pci_cfg_file __asm__("d_08052438");
extern int sh7785_alt_map __asm__("d_080525b0");
extern int load_config(const char *file) __asm__("FUN_08042400");

int detect_cpu(void);
int seed_resources(void);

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
