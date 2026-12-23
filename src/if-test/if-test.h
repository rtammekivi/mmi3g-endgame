#ifndef IF_TEST_H
#define IF_TEST_H

#include <stddef.h>

struct options {
	const char *config;
	const char *ifname;
	int verbose;
	int invert;
	int dump;
	const char *board;
	const char *pci_class;
	const char *pci_device;
	unsigned flash_size;
	const char *file;
	unsigned dip_value;
	unsigned dip_mask;
};

extern struct options options;

const char *get_build_info(const char *name);
char *get_version(char *buffer, size_t size);

int test_file(const char *name);
int test_board(const char *spec);
int test_pci_class(const char *spec);
int test_pci_device(const char *spec);
int test_dip(unsigned value, unsigned mask, unsigned dip);
int test_flash_size(unsigned size);

void init_vars(void);
char **substitute_args(int argc, char **argv);
void dump_vars(void);
unsigned get_board(void);
unsigned get_dip(void);
unsigned get_flash_size(void);

#endif
