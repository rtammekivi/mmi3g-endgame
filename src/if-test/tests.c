/* cflags: -O2 -fno-delayed-branch -fomit-frame-pointer -fno-regmove */
#include <stdio.h>
#include <unistd.h>
#include <hw/pci.h>
#include "if-test.h"

int test_file(const char *name)
{
	int found = access(name, F_OK) == 0;

	if (options.verbose)
		printf("File%s found: '%s'\n", found ? "" : " NOT", name);
	return found;
}

int test_board(const char *spec)
{
	unsigned type;
	unsigned revision = 0;
	unsigned wanted;
	unsigned board;
	unsigned mask;

	if (spec == NULL) {
#line 50 "d:/JFelleisen/p4/qnx/hb/Util/if-test/Trunk/src/tests.c"
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return -1;
	}
	if (sscanf(spec, "%x.%x", &type, &revision) < 1 || type == 0) {
		fprintf(stderr, "invalid board type/revision\n");
		return -1;
	}
	if (revision < 16)
		revision <<= 4;
	wanted = type << 8 | revision;
	board = get_board();
	mask = 0;
	if ((wanted & 0xffff00) && (board & 0xffff00))
		mask |= 0xffff00;
	if ((wanted & 0xf0) && (board & 0xf0))
		mask |= 0xf0;
	if ((wanted & 0x0f) && (board & 0x0f))
		mask |= 0x0f;
	return (wanted & mask) == (board & mask);
}

int test_pci_class(const char *spec)
{
	unsigned long class;
	unsigned bus;
	unsigned devfunc;
	int handle;
	int found;

	if (spec == NULL) {
#line 91
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return -1;
	}
	if (sscanf(spec, "%lx", &class) != 1) {
		fprintf(stderr, "invalid class ID\n");
		return -1;
	}
	handle = pci_attach(0);
	if (handle < 0) {
		perror("pci_attach");
		return -1;
	}
	found = pci_find_class(class, 0, &bus, &devfunc) == PCI_SUCCESS;
	if (options.verbose)
		printf("PCI device class %lX%s found\n", class, found ? "" : " NOT");
	pci_detach(handle);
	return found;
}

int test_pci_device(const char *spec)
{
	unsigned vendor;
	unsigned device;
	unsigned bus;
	unsigned devfunc;
	int handle;
	int found;

	if (spec == NULL) {
#line 132
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return -1;
	}
	if (sscanf(spec, "%x:%x", &vendor, &device) != 2) {
		fprintf(stderr, "invalid vendor/device ID\n");
		return -1;
	}
	handle = pci_attach(0);
	if (handle < 0) {
		perror("pci_attach");
		return -1;
	}
	found = pci_find_device(device, vendor, 0, &bus, &devfunc) == PCI_SUCCESS;
	if (options.verbose)
		printf("PCI device %04X:%04X%s found\n", vendor, device, found ? "" : " NOT");
	pci_detach(handle);
	return found;
}

int test_dip(unsigned value, unsigned mask, unsigned dip)
{
	return (dip & mask) == (value & mask);
}

int test_flash_size(unsigned size)
{
	return get_flash_size() == size;
}
