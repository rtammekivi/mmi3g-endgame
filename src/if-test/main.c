/* cflags: -O2 -fno-delayed-branch -fomit-frame-pointer -fno-regmove */
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "if-test.h"

struct options options = { "/proc/boot/server.cfg" };

static inline int parse_options(int argc, char *argv[])
{
	int c;
	char *p;

	while ((c = getopt(argc, argv, "c:i:vndB:C:D:F:f:s:")) != -1) {
		switch (c) {
		case 'B':
			options.board = optarg;
			break;
		case 'C':
			options.pci_class = optarg;
			break;
		case 'D':
			options.pci_device = optarg;
			break;
		case 'F':
			options.flash_size = strtoul(optarg, NULL, 0);
			break;
		case 'c':
			options.config = optarg;
			break;
		case 'd':
			options.dump = 1;
			break;
		case 'f':
			options.file = optarg;
			break;
		case 'i':
			options.ifname = optarg;
			break;
		case 'n':
			options.invert = 1;
			break;
		case 's':
			options.dip_value = strtoul(optarg, NULL, 0);
			options.dip_mask = (p = strchr(optarg, ',')) ? strtoul(p + 1, NULL, 0) : 0xfff;
			break;
		case 'v':
			options.verbose++;
			break;
		default:
			fprintf(stderr, "Usage: %s [options] [test] command [arg...]\n", argv[0]);
			fprintf(stderr, "       %s [options] -d\n", argv[0]);
			return -1;
		}
	}
	if ((!options.dump || (!options.pci_class && !options.pci_device && !options.file))
			&& (optind < argc || (optind == argc && options.dump)))
		return optind;
	{
		fprintf(stderr, "Usage: %s [options] [test] command [arg...]\n", argv[0]);
		fprintf(stderr, "       %s [options] -d\n", argv[0]);
		return -1;
	}
}

static inline int run_tests(void)
{
	int result;

	if ((!options.board || (result = test_board(options.board)) > 0)
			&& (!options.pci_class || (result = test_pci_class(options.pci_class)) > 0)
			&& (!options.pci_device || (result = test_pci_device(options.pci_device)) > 0)
			&& (!options.flash_size || (result = test_flash_size(options.flash_size)) > 0)
			&& (!options.file || (result = test_file(options.file)) > 0))
		result = test_dip(options.dip_value, options.dip_mask, get_dip());
	result ^= options.invert;
	return result;
}

int main(int argc, char *argv[])
{
	int first;
	int i;
	char **args;

	if (argv == NULL) {
#line 234 "d:/JFelleisen/p4/qnx/hb/Util/if-test/Trunk/src/main.c"
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return 1;
	}
	first = parse_options(argc, argv);
	if (first < 0)
		return 1;
	init_vars();
	if (options.dump) {
		dump_vars();
	} else if (run_tests() == 1) {
		argc -= first;
		args = substitute_args(argc, argv + first);
		if (options.verbose) {
			printf("==> Executing ");
			for (i = 0; argc > i; i++)
				printf("%c%s", i ? ' ' : '\'', args[i]);
			printf("' ...\n");
		}
		spawnvpe(P_OVERLAY, args[0], args, environ);
		return 1;
	}
	return 0;
}
