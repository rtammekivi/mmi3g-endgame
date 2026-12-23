#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "ser8250hb.h"


TTYINIT devinit = {
	.baud = 57600,
	.isize = 2048,
	.osize = 2048,
	.csize = 256,
	.name = "/dev/serfpga"
};

#define OPTS "veEfFsSC:I:O:o:b:c:t:T:r:u:V:D:B:x:"
#define WARN(fmt) do { \
	fprintf(stderr, fmt "\n", progname); \
	LOG(2, fmt, progname); \
} while (0)

int options(int argc, char *argv[])
{
	int numports = 0;
	unsigned tx_fifo = 0;
	unsigned rx_trigger = 0;
	unsigned rx_timeout = 4;
	int dbg = 0;
	unsigned unit = 1;
	int opt;
	char *p;
	void *link;

	ttc(TTC_INIT_RAW, &devinit, 0);
	devinit.c_cflag |= CLOCAL;
	set_defaults(&devinit);
	pci_index = pci_vendor = pci_device = -1;
	devinit.intr = -1;
	while (optind < argc) {
		rx_timeout = 4;
		dbg = 0;
		while ((opt = getopt(argc, argv, OPTS)) != -1) {
			switch (ttc(TTC_SET_OPTION, &devinit, opt)) {
			case 'x':
				dbg = strtoul(optarg, NULL, 0);
				break;
			case 'u':
				unit = strtoul(optarg, NULL, 0);
				break;
			case 't':
				rx_trigger = strtoul(optarg, NULL, 0);
				if (rx_trigger > 15) {
					WARN("%s: Illegal rx fifo trigger.");
					WARN("%s: Trigger number must be 0..15.");
					fprintf(stderr, "%s: Rx trigger will not be enabled.\n\n", progname);
					LOG(2, "%s: Rx trigger will not be enabled.", progname);
					rx_trigger = 0;
				}
				break;
			case 'T':
				tx_fifo = strtoul(optarg, NULL, 0);
				if (tx_fifo > 15) {
					WARN("%s: Illegal tx fifo size.");
					WARN("%s: Tx fifo size must be 0..15.");
					fprintf(stderr, "%s: Tx fifo will not be enabled.\n\n", progname);
					LOG(2, "%s: Tx fifo will not be enabled.", progname);
					tx_fifo = 0;
				}
				break;
			case 'r':
				rx_timeout = strtoul(optarg, NULL, 0);
				if (rx_timeout > 255) {
					WARN("%s: Illegal rx timeout value.");
					WARN("%s: Rx timeout value must be in the range 0..255.");
					fprintf(stderr, "%s: Rx timeout will be set to 4.\n\n", progname);
					LOG(2, "%s: Rx timeout will be set to 4.", progname);
					rx_timeout = 4;
				}
				break;
			case 'c':
				devinit.clk = strtoul(optarg, &optarg, 0);
				if ((p = strchr(optarg, '/')) != NULL)
					devinit.div = strtoul(p + 1, NULL, 0);
				break;
			case 'B':
				pci_index = strtoul(optarg, NULL, 10);
				break;
			case 'D':
				pci_device = atoh(optarg);
				break;
			case 'V':
				pci_vendor = atoh(optarg);
				break;
			}
		}
		devinit.fifo = (tx_fifo << 4) | rx_trigger;
		while (optind < argc && *(optarg = argv[optind]) != '-') {
			devinit.port = strtoull(optarg, &optarg, 16);
			if (*optarg == '^')
				devinit.port_shift = strtoul(optarg + 1, &optarg, 0);
			if (*optarg == ',')
				devinit.intr = strtoul(optarg + 1, NULL, 0);
			if (pci_vendor == 0xffff || pci_device == 0xffff) {
				WARN("%s: Vendor and device ID must be defined!");
				return 0;
			}
			if (create_device(&devinit, unit++, rx_timeout, dbg) == -1)
				return 0;
			numports++;
			optind++;
		}
	}
	if (numports == 0) {
		link = NULL;
		for (;;) {
			link = query_default_device(&devinit, link);
			if (link == NULL)
				break;
			create_device(&devinit, unit++, rx_timeout, dbg);
			numports++;
		}
	}
	return numports;
}
