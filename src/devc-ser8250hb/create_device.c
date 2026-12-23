#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "ser8250hb.h"

extern void *pci_dev __asm__("d_08053ba0");
extern struct pci_dev_info pci_info __asm__("d_08053ba4");

int pci_handle = -1;

#define ERR(fmt, ...) do { \
	fprintf(stderr, fmt "\n", progname, ## __VA_ARGS__); \
	LOG(2, fmt, progname, ## __VA_ARGS__); \
} while (0)
#define INFO(sev, fmt, ...) do { \
	printf(fmt "\n", progname, ## __VA_ARGS__); \
	LOG(sev, fmt, progname, ## __VA_ARGS__); \
} while (0)

static inline void clear_port(volatile uint8_t **port)
{
	uint8_t lsr;

	if (port == NULL)
		exit(1);
	*(volatile uint16_t *)port[REG_IE] = 0;
	*port[REG_LS] = *port[REG_LS];
	while ((lsr = in8(PORT(REG_LS))) & 1) {
		in8(PORT(REG_RX));
		*port[REG_LS] = lsr;
	}
	in8(PORT(REG_RX));
	in8(PORT(REG_RX));
	*port[REG_MS] = *port[REG_MS];
}

static inline struct intr_list *get_intr_list(DEV8250 *dev)
{
	struct intr_list **p = &intr_lists, *e;

	for (;;) {
		e = *p;
		if (e == NULL) {
			e = *p = _smalloc(sizeof(*e));
			e->next = NULL;
			e->device = NULL;
			break;
		}
		if (e->device->intr == dev->intr)
			break;
		p = &e->next;
	}
	return e;
}

static inline void ser_attach_intr(DEV8250 *dev)
{
	volatile uint8_t **port;
	struct intr_list *e;

	if (dev == NULL)
		exit(1);
	port = dev->port;
	while ((in8(PORT(REG_LS)) & 0x20) == 0)
		;
	set_port(port[REG_MC], 8, 8);
	clear_port(port);
	e = get_intr_list(dev);
	InterruptMask(dev->intr, -1);
	dev->next = e->device;
	e->device = dev;
	InterruptUnmask(dev->intr, -1);
	if (e->device->next == NULL)
		e->iid = InterruptAttach(dev->intr, ser_intr, e, 0, 0);
	*port[REG_LC] |= 0x80;
	*(volatile uint16_t *)port[REG_II] = (*(volatile uint16_t *)port[REG_II] & 0xff00) | dev->rx_timeout;
	*port[REG_LC] &= 0x7f;
	*(volatile uint16_t *)port[REG_IE] = 0x8019;
}

int create_device(TTYINIT *dip, unsigned unit, int rx_timeout, int dbg)
{
	DEV8250 *dev;
	const struct fpga_type *type;
	volatile uint8_t *port;
	unsigned i, v;
	uint16_t size;
	uint8_t msr;

	if (dip == NULL)
		return -1;
	dev = _smalloc(sizeof(*dev));
	if (dev == NULL) {
		ERR("%s: cannot allocate device entry");
		return -1;
	}
	memset(dev, 0, sizeof(*dev));
	dev->rx_timeout = rx_timeout;
	dev->dbg_enable = dbg;
	strcpy(dev->tty.name, dip->name);
	dev->tty.baud = dip->baud;
	if ((dev->tty.fifo = dip->fifo) & 0xf0)
		dev->r352 = 0x80;
	if (pci_handle == -1) {
		pci_handle = pci_attach(0);
		if (pci_handle == -1) {
			ERR("%s: Could not attach to PCI.");
			return -1;
		}
		memset(&pci_info, 0, 0xf0);
		pci_info.VendorId = pci_vendor;
		pci_info.DeviceId = pci_device;
		pci_dev = pci_attach_device(NULL, 0xfd0023, 0, &pci_info);
		if (pci_dev == NULL) {
			ERR("%s: Could not locate adapter %04X:%04X", pci_info.VendorId, pci_info.DeviceId);
			return -1;
		}
	}
	port = mmap_device_memory(NULL, REG_COUNT << dip->port_shift, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0,
		pci_info.CpuBaseAddress[pci_index] + dip->port);
	for (i = 0; i < REG_COUNT; i++) {
		dev->port[i] = port;
		port += 1 << dip->port_shift;
	}
	dev->intr = dip->intr;
	if (dev->intr == -1)
		dev->intr = pci_info.Irq;
	set_port(dev->port[REG_LC], 0x80, 0x80);
	printf("UART: %s\n", fpga_version(dev->port[REG_ID]));
	LOG(5, "UART version: %s", fpga_version(dev->port[REG_ID]));
	type = fpga_type(dev->port[REG_ID], 2, 0);
	if (type == NULL) {
		ERR("%s: Resource Manager is incompatible to FPGA module (1).");
		return -1;
	}
	set_port(dev->port[REG_LC], 0x80, 0);
	switch (type->status) {
	case 0:
		break;
	case 1:
		INFO(3, "%s: FPGA module is depreciated!");
		break;
	case 2:
		INFO(2, "%s: FPGA module is faulty!");
		return -1;
	default:
		ERR("%s: Resource Manager is incompatible to FPGA module. (2)");
		return -1;
	}
	if (type->flags & 4) {
		v = in16((uintptr_t)dev->port[REG_LS]);
		if ((v & 0xc000) == 0xc000)
			dev->fifo_counter = 1;
		if ((v >> 12) & 1)
			dev->access32 = 1;
	} else {
		dev->fifo_counter = type->flags & 1;
		dev->access32 = (type->flags >> 1) & 1;
	}
	if (dev->access32 && !dev->fifo_counter) {
		ERR("%s: 32bit access without FiFo counter is not supported.");
		return -1;
	}
	if (dev->fifo_counter)
		INFO(5, "%s: UART supports FiFo counter");
	if (dev->access32)
		INFO(5, "%s: UART supports 32bit access");
	if (dev->fifo_counter) {
		set_port(dev->port[REG_LC], 0x80, 0x80);
		size = in16((uintptr_t)dev->port[REG_MS]);
		dev->rx_fifo_size = 1 << ((size >> 8) & 0xf);
		dev->tx_fifo_size = 1 << ((size & 0xf000u) >> 12);
		INFO(5, "%s: RX_FIFO_SIZE:%d TX_FIFO_SIZE:%d", dev->rx_fifo_size, dev->tx_fifo_size);
		set_port(dev->port[REG_LC], 0x80, 0);
	}
	if (dip->isize < (unsigned)dev->rx_fifo_size * 8) {
		dip->isize = dev->rx_fifo_size * 8;
		printf("%s: set IBUF size to %d\n", progname, dip->isize);
		LOG(5, "%s: set IBUF size to %d\n", progname, dip->isize);
	}
	dev->tty.ibuf.head = dev->tty.ibuf.tail = dev->tty.ibuf.buff = _smalloc(dev->tty.ibuf.size = dip->isize);
	dev->tty.obuf.head = dev->tty.obuf.tail = dev->tty.obuf.buff = _smalloc(dev->tty.obuf.size = dip->osize);
	dev->tty.cbuf.head = dev->tty.cbuf.tail = dev->tty.cbuf.buff = _smalloc(dev->tty.cbuf.size = dip->csize);
	dev->tty.highwater = dev->tty.ibuf.size - dev->tty.ibuf.size / 4;
	*(volatile uint16_t *)dev->port[REG_II] |= 0xc0;
	dev->clk = dip->clk;
	dev->div = dip->div;
	dev->tty.flags = EDIT_INSERT | LOSES_TX_INTR;
	dev->tty.c_cflag = dip->c_cflag;
	dev->tty.c_iflag = dip->c_iflag;
	dev->tty.c_lflag = dip->c_lflag;
	dev->tty.c_oflag = dip->c_oflag;
	dev->tty.verbose = dip->verbose;
	ttc(TTC_INIT_CC, &dev->tty, 0);
	ttc(TTC_INIT_TTYNAME, &dev->tty, SET_NAME_NUMBER(unit) | NUMBER_DEV_FROM_USER);
	ttc(TTC_INIT_POWER, &dev->tty, 0);
	if (dip->port != 0 && dip->intr != 0x7fffffff) {
		ser_stty(dev);
		ser_attach_intr(dev);
	}
	if (dev->tty.c_cflag & 2)
		set_port(dev->port[REG_MC], 0x43, 0x43);
	else
		set_port(dev->port[REG_MC], 0x43, 3);
	msr = in8((uintptr_t)dev->port[REG_MS]);
	out8((uintptr_t)dev->port[REG_MS], msr);
	if (msr & 8)
		tti(&dev->tty, msr & 0x80 ? TTI_CARRIER : TTI_HANGUP);
	dev->clocal = CLOCAL;
	ttc(TTC_INIT_ATTACH, &dev->tty, 0);
	LOG(5, "%s: mountpoint %s created (%lld ms)", progname, dev->tty.name, uptime_ms());
	return 0;
}
