#include <errno.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <sys/rsrcdbmgr.h>
#include <unistd.h>
#include <hw/pci.h>
#include "server.h"

extern int pci_multi __asm__("d_0805209c");
extern int pci_opt_h __asm__("d_08052448");
extern int pci_mech __asm__("d_08052460");
extern int pci_r70 __asm__("d_08052470");
extern int pci_version __asm__("d_0805247c");
extern int pci_hardware __asm__("d_08052480");
extern struct pci_devinfo *pci_cur_dev __asm__("d_0805245c");
extern uint8_t pci_cur_bus __asm__("d_0805246b");
extern uint8_t pci_cur_devfn __asm__("d_0805246c");
extern struct pci_devinfo *pci_devices_tail __asm__("d_080524cc");

extern struct pci_devinfo *find_class(uint32_t class, int index) __asm__("FUN_08046e40");
extern struct pci_devinfo *find_device_masked(unsigned vendor, unsigned device, unsigned vmask, unsigned dmask, unsigned index) __asm__("FUN_08046e80");
extern struct pci_devinfo *find_busdev(uint8_t bus, uint8_t devfn) __asm__("FUN_08046f00");
extern int irq_line_writable(uint8_t bus, uint8_t devfn) __asm__("FUN_08046f60");
extern int same_irq_pin(uint8_t bus, uint8_t devfn) __asm__("FUN_08047040");
extern int not_bridge(uint8_t bus, uint8_t devfn) __asm__("FUN_080470c0");
extern int get_translations(void *hdl, void *info) __asm__("FUN_08047120");
extern void get_dev_info(void *info, struct pci_devinfo *d) __asm__("FUN_080473e0");
extern int detach_device(struct pci_devinfo *dev, struct pci_ocb *ocb, int force) __asm__("FUN_080474c0");
extern void pci_enable_command(uint8_t bus, uint8_t devfn, uint16_t bits) __asm__("FUN_080432a0");
extern uint16_t pci_disable_decode(uint8_t bus, uint8_t devfn) __asm__("FUN_08043340");
extern int pci_alloc_resource(struct pci_res *res, unsigned align, uint8_t bus) __asm__("FUN_08043ba0");
extern int pci_free_resource(struct pci_res *res, uint8_t bus) __asm__("FUN_08044020");
extern int pci_free_irq(unsigned irq) __asm__("FUN_08044300");
extern int scan_device(uint8_t pri, uint8_t bus, uint8_t devfn) __asm__("FUN_080459a0");

struct hw_msg_funcs {
	void *r00[7];
	int (*map_irq)(void *hdl, unsigned bus, unsigned devfn, unsigned line, unsigned pin, unsigned set);
	int (*avail_irq)(void *hdl, unsigned bus, unsigned devfn, uint32_t *list, uint32_t *n);
	int (*xlate)(void *hdl, uint64_t addr, uint64_t *out, unsigned flags);
	int (*route)(void *buf, void *irqs);
};
#define HW ((const struct hw_msg_funcs *)pci_hw->funcs)

struct attach_info {
	uint16_t DeviceId, VendorId, SubsystemId, SubsystemVendorId;
	uint8_t BusNumber, DevFunc, Revision, Rsvd[5];
	uint32_t Class, Irq;
	uint64_t CpuIoTranslation, CpuMemTranslation, CpuIsaTranslation, CpuBmstrTranslation;
	uint64_t PciBaseAddress[6];
	uint64_t CpuBaseAddress[6];
	uint32_t BaseAddressSize[6];
	uint64_t PciRom, CpuRom;
	uint32_t RomSize;
	uint32_t Rsvd1;
	uint64_t IoBase, IoLimit, MemBase, MemLimit;
	uint32_t Rsvd2[2];
} __attribute__((packed));

typedef struct {
	uint16_t type, combine_len, mgrid, subtype;
} msg_hdr_t;

typedef union {
	struct { uint32_t class, index; } cls;
	struct { uint16_t bus, devfn, offset, count; uint8_t data[1]; } cfg;
	struct { struct pci_devinfo *handle; uint16_t offset, count; uint32_t size; } dev;
	struct { uint16_t device, vendor; uint32_t index; } find;
	struct { uint32_t flags; struct pci_devinfo *handle; uint16_t index; } attach;
	struct { uint32_t addr_lo, addr_hi, flags; } xl;
	struct { struct pci_devinfo *handle; } detach;
	struct { uint16_t bus, devfn, line, pin; } irq;
} pci_data_t;

typedef struct {
	union { msg_hdr_t hdr; uint16_t type; } u;
	long status;
	uint32_t size;
	union {
		struct { uint32_t r[2]; uint8_t data[256]; } cfg;
		struct { uint32_t r[3]; uint8_t data[256]; } dev;
		struct { uint32_t r[2], bus, devfn; } find;
		struct { uint32_t last, version, hardware; } present;
		struct { uint32_t r; uint32_t addr; uint32_t r8; } xl;
		struct { uint16_t version, mech; } ver;
		struct { uint32_t r; struct pci_devinfo *handle; uint32_t r8; struct attach_info info; } attach;
		struct { uint16_t irqs, size; uint8_t buf[0x204]; } route;
	} d;
} pci_reply_t;

typedef union {
	struct {
		msg_hdr_t hdr;
		uint32_t pad[2];
	} i;
	pci_reply_t o;
} pci_msg_t;

struct bar_ent {
	uint64_t size;
	int reg;
	int pad;
};

static inline int find_dev(unsigned device, unsigned vendor, unsigned index, uint8_t *bus, uint8_t *devfn)
{
	struct pci_devinfo *d = find_device_masked(vendor, device, 0xffff, 0xffff, index);

	if (d == NULL)
		return PCI_DEVICE_NOT_FOUND;
	*bus = d->bus;
	*devfn = d->devfn;
	return 0;
}

static inline int find_cls(uint32_t class, uint32_t index, uint8_t *bus, uint8_t *devfn)
{
	struct pci_devinfo *d = find_class(class, index);

	if (d == NULL)
		return PCI_DEVICE_NOT_FOUND;
	*bus = d->bus;
	*devfn = d->devfn;
	return 0;
}

static inline int present(uint32_t *last, uint32_t *version, uint32_t *hardware)
{
	if (pci_last_bus == 0)
		return PCI_UNSUPPORTED_FUNCT;
	*last = pci_last_bus;
	*version = pci_version;
	*hardware = pci_hardware;
	return 0;
}

static inline int power_up(struct pci_devinfo *d, uint8_t bus, uint8_t devfn)
{
	uint16_t cmd2, cmd, ctl;
	uint32_t regs[20];
	uint8_t cap;
	cap = d->pm_cap;
	ctl = d->pm_ctl;

	if (PCI_read_config16(bus, devfn, 4, 1, &cmd))
		return -1;
	cmd2 = cmd & ~7;
	if (PCI_write_config16(bus, devfn, 4, 1, &cmd2))
		return -1;
	if (PCI_read_config32(bus, devfn, 0, 20, regs))
		return -1;
	ctl &= ~3;
	if (PCI_write_config16(bus, devfn, cap + 4, 1, &ctl))
		return -1;
	delay(20);
	if (PCI_write_config32(bus, devfn, 0, 20, regs))
		return -1;
	if (PCI_write_config16(bus, devfn, 4, 1, &cmd))
		return -1;
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "Powered up bus %x - devfunc %x", bus, devfn);
	return 0;
}

static inline int addup_resources(struct pci_devinfo *dev, unsigned flags, int noinit, int shared, int cardbus)
{
	struct pci_res io, mem;
	struct bar_ent ent[7];
	uint8_t bus;
	int prefetch;
	int n;
	int i;
	int rc;
	unsigned mask;
	struct pci_res *r;
	int swapped;
	struct pci_bus *b;
	uint32_t io_size, mem_size, mem_max, pmem_max, pmem_size;
	uint64_t pmem_addr, mem_addr, io_addr;
	prefetch = 0;
	n = 0;
	bus = dev->bus;

	if (bus && (b = find_bus(bus)) != NULL) {
		if (b->dev->hdr_type & 2)
			bus = b->pri;
		if (pci_verbose)
			pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, s_header_type, __FUNCTION__, b->dev->hdr_type);
	}
	mem_size = pmem_size = mem_max = 0;
	io_size = mem_size;
	mem_addr = io_addr = pmem_addr = 0;
	pmem_max = 0;
	for (i = 0, mask = PCI_INIT_BASE0; i < (cardbus ? 1 : 6); i++, mask <<= 1) {
		if (!(flags & mask))
			continue;
		r = &dev->res[i];
		if (!r->flags)
			continue;
		ent[n].size = r->size;
		ent[n].reg = i;
		n++;
		prefetch |= r->flags & 0x80;
		if (r->addr <= ((r->flags & 1) ? 3 : 0xf))
			prefetch = 0;
		if (!noinit && !prefetch && !shared) {
			if (r->flags & 1)
				io_size += r->size < 0x100 ? 0x100 : r->size;
			else if (r->flags & 0x20) {
				pmem_size += r->size;
				if (r->size > pmem_max)
					pmem_max = r->size;
			} else {
				if (r->size > mem_max)
					mem_max = r->size;
				mem_size += r->size;
			}
		}
	}
	if (flags & PCI_INIT_ROM) {
		r = &dev->rom;
		if ((r->flags & 4) && !cardbus) {
			int pre = r->flags & 0x80;

			if (r->addr <= 1)
				pre = 0;
			if (!pre && !noinit && !shared) {
				if (r->size > mem_max)
					mem_max = r->size;
				mem_size += r->size;
				ent[n].size = r->size;
				ent[n].reg = 6;
				n++;
			}
		}
	}
	if (io_size) {
		memset(&io, 0, sizeof io);
		io.flags = 1;
		io.size = io_size;
		if ((rc = pci_alloc_resource(&io, 0, bus)) != 0) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc I/O failed", __FUNCTION__);
			return rc;
		}
		io_addr = io.addr;
		dev->io_window.addr = io_addr;
		dev->io_window.size = io_size;
		dev->io_window.flags = 1;
	}
	if (mem_size) {
		memset(&mem, 0, sizeof mem);
		mem.flags = 2;
		mem.size = mem_size;
		if ((rc = pci_alloc_resource(&mem, mem_max, bus)) != 0) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc mem failed", __FUNCTION__);
			return rc;
		}
		mem_addr = mem.addr;
		dev->mem_window.addr = mem_addr;
		dev->mem_window.size = mem_size;
		dev->mem_window.flags = 2;
	}
	if (pmem_size) {
		memset(&mem, 0, sizeof mem);
		mem.flags = 0x20;
		mem.size = pmem_size;
		if ((rc = pci_alloc_resource(&mem, pmem_max, bus)) != 0) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc pref failed", __FUNCTION__);
			return rc;
		}
		pmem_addr = mem.addr;
		dev->pmem_window.addr = pmem_addr;
		dev->pmem_window.size = pmem_size;
		dev->pmem_window.flags = 0x20;
	}
	do {
		swapped = 0;
		for (i = 0; i < n - 1; i++) {
			if (ent[i].size < ent[i + 1].size) {
				uint64_t s = ent[i].size;
				int reg = ent[i].reg;

				ent[i].reg = ent[i + 1].reg;
				ent[i].size = ent[i + 1].size;
				ent[i + 1].size = s;
				ent[i + 1].reg = reg;
				swapped = 1;
			}
		}
	} while (swapped);
	if ((mem_size || io_size || pmem_size) && !noinit) {
		for (i = 0; i < n; i++) {
			int reg = ent[i].reg;

			r = reg == 6 ? &dev->rom : &dev->res[reg];
			if (pci_verbose)
				pci_slogf(SLOGC_PCI, _SLOG_INFO, "Reg %d - Size %x", reg, r->size);
			if (r->addr > ((r->flags & 1) ? 3 : 0xf) || r->size == 0)
				continue;
			if (r->flags & 1) {
				r->addr |= io_addr;
				if (cardbus)
					r->flags |= 0x80;
				io_addr += r->size < 0x100 ? 0x100 : r->size;
			} else if (r->flags & 0x20) {
				r->addr |= pmem_addr;
				if (cardbus)
					r->flags |= 0x80;
				pmem_addr += r->size;
			} else {
				r->addr |= mem_addr;
				if (cardbus)
					r->flags |= 0x80;
				mem_addr += r->size;
			}
		}
	}
	return 0;
}

static inline int pci_alloc_irq(uint32_t *list, unsigned n)
{
	rsrc_request_t *req, *q;
	int i, irq;

	req = calloc(n, sizeof *req);
	if (req == NULL)
		return 0;
	for (i = 0, q = req; i < (uint8_t)n; i++, q++) {
		q->length = 1;
		q->start = *list;
		q->end = *list++;
		q->flags = RSRCDBMGR_IRQ | (n == 1 ? 0xc00 : 0x400);
		if (n && i < (uint8_t)n - 1)
			q->flags |= 0x4000;
	}
	if (rsrcdbmgr_attach(req, n) == -1) {
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_INFO, "%s: IRQ Failed 0x%llx - Flags %x", __FUNCTION__, req->start, req->flags);
		free(req);
		return 0;
	}
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "Alloc IRQ %lld - Flags %x", req->start, req->flags);
	irq = req->start;
	free(req);
	return irq;
}

static inline int check_flags(struct pci_devinfo *d, unsigned flags)
{
	if (pci_verbose > 2)
		pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "AttachFlags %x - flags %x", d->r110, flags);
	if ((d->r110 & PCI_HW_INIT) == 0)
		return (flags & PCI_HW_INIT) != 0;
	if ((d->r110 ^ flags) & PCI_HW_INIT)
		return pci_opt_h ? -1 : 1;
	return 0;
}

static inline struct pci_devinfo *find_vendor(unsigned vendor, unsigned vmask, unsigned index)
{
	struct pci_devinfo *d;

	for (d = pci_devices; d; d = d->next)
		if ((d->vendor & vmask) == vendor && d->r115 == index)
			return d;
	return NULL;
}

static inline struct pci_devinfo *find_handle(struct pci_devinfo *handle)
{
	struct pci_devinfo *d;

	for (d = pci_devices; d; d = d->next)
		if (d == handle)
			return d;
	return NULL;
}

static inline struct pci_devinfo *PCI_attach_device(struct pci_devinfo *handle, uint32_t flags, uint16_t index, struct attach_info *info, struct pci_ocb *ocb, int *err)
{
	uint64_t addr;
	uint16_t cmd;
	int noinit = 0, shared = 0, cardbus = 0, again = 0;
	struct pci_devinfo *d;
	struct pci_bus *b;
	struct pci_devinfo *p;
	uint32_t irqs[16], n, val;
	unsigned vmask;
	int mask;
	int i;
	unsigned dmask;
	struct pci_res *r;
	uint8_t bus, ibus, devfn, idevfn;
	int mgr;
	int rc;
	*err = 0;
	mgr = (flags >> 26) & 1;

	if ((flags & 0xff0000) == 0)
		noinit = 1;
	if (handle) {
		d = find_handle(handle);
		if (d == NULL) {
			if (pci_verbose)
				pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Invalid handle", __FUNCTION__);
			*err = EINVAL;
			return NULL;
		}
		rc = check_flags(d, flags);
		if (rc == -1) {
			if (pci_verbose > 2)
				pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "Path1");
			*err = EINVAL;
			return NULL;
		}
		if (rc) {
			if (pci_verbose > 2)
				pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "Path2");
			pci_disable_decode(d->bus, d->devfn);
			again = 1;
		} else {
			uint64_t addr;
			struct pci_res *r;

			if (pci_verbose > 2)
				pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "Path3");
			get_dev_info(info, d);
			for (i = 0; i < 6; i++) {
				r = &d->res[i];
				if (r->size) {
					HW->xlate(pci_hw_handle, r->addr, &addr, 0x80000000 | r->flags);
					info->PciBaseAddress[i] = addr;
					info->CpuBaseAddress[i] = r->addr;
					info->BaseAddressSize[i] = r->size;
				}
			}
			r = &d->rom;
			if (r->flags & 4) {
				HW->xlate(pci_hw_handle, r->addr, &addr, 0x80000000 | r->flags);
				info->PciRom = addr;
				info->CpuRom = r->addr;
				info->RomSize = r->size;
			}
			get_translations(pci_hw_handle, info);
			d->attach++;
			ocb->nattach++;
			for (i = 0; i < 20; i++) {
				if (d == ocb->devs[i])
					break;
				if (ocb->devs[i] == NULL) {
					ocb->ndevs++;
					ocb->devs[i] = d;
					break;
				}
			}
			return d;
		}
	} else {
		uint16_t device;
		uint16_t vendor;
		device = info->DeviceId;
		vendor = info->VendorId;

		switch (flags & PCI_SEARCH_MASK) {
		case PCI_SEARCH_VEND:
			vmask = 0xffff;
			if (flags & PCI_MASK_VENDDEV)
				vmask = info->SubsystemVendorId;
			d = find_vendor(vendor, vmask, index);
			break;
		case PCI_SEARCH_VENDEV:
			dmask = vmask = 0xffff;
			if (flags & PCI_MASK_VENDDEV) {
				vmask = info->SubsystemVendorId;
				dmask = info->SubsystemId;
			}
			d = find_device_masked(vendor, device, vmask, dmask, index);
			break;
		case PCI_SEARCH_BUSDEV:
			d = find_busdev(info->BusNumber, info->DevFunc);
			break;
		case PCI_SEARCH_CLASS:
			d = find_class(info->Class, index);
			break;
		default:
			if (device || vendor) {
				dmask = 0xffff;
				vmask = dmask;
				if (flags & PCI_MASK_VENDDEV) {
					vmask = info->SubsystemVendorId;
					dmask = info->SubsystemId;
				}
				d = find_device_masked(vendor, device, vmask, dmask, index);
			} else if (info->Class)
				d = find_class(info->Class, index);
			else
				d = find_busdev(info->BusNumber, info->DevFunc);
			break;
		}
		if (d == NULL) {
			*err = ENODEV;
			if (pci_verbose > 2)
				pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: No device", __FUNCTION__);
			return NULL;
		}
		if (d->attach) {
			if (!mgr && !noinit) {
				if (d->r110 & PCI_SHARE) {
					if (!(flags & PCI_SHARE))
						*err = EBUSY;
					else
						shared = 1;
				} else
					*err = EBUSY;
			} else
				shared = 1;
		}
	}
	if (*err) {
		if (pci_verbose > 2)
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Busy", __FUNCTION__);
		return NULL;
	}
	if (d->r11b == 0)
		d->r11b = mgr;
	else
		shared = 1;
	bus = d->bus;
	devfn = d->devfn;
	get_dev_info(info, d);
	pci_cur_dev = d;
	pci_cur_bus = bus;
	pci_cur_devfn = devfn;
	if (d->class == 0x60700)
		cardbus = 1;
	if (noinit)
		flags = 0xff0000;
	else if (d->pm_ctl & 3) {
		if (power_up(d, bus, devfn)) {
			*err = EIO;
			return NULL;
		}
	}
	*err = addup_resources(d, flags, noinit, shared, cardbus);
	if (*err)
		return NULL;
	for (i = 0, cmd = 0, mask = PCI_INIT_BASE0; i < (cardbus ? 1 : 6); i++, mask <<= 1) {
		if (!(flags & mask))
			continue;
		r = &d->res[i];
		if (r->size) {
			HW->xlate(pci_hw_handle, r->addr, &addr, 0x80000000 | r->flags);
			if (r->flags & 1) {
				info->PciBaseAddress[i] = addr;
				info->CpuBaseAddress[i] = r->addr;
				info->BaseAddressSize[i] = r->size;
				cmd |= 1;
			} else if ((r->flags & 2) || (r->flags & 0x20)) {
				info->PciBaseAddress[i] = addr;
				info->CpuBaseAddress[i] = r->addr;
				info->BaseAddressSize[i] = r->size;
				cmd |= 2;
			}
			if (!noinit) {
				val = addr;
				if (PCI_write_config32(bus, devfn, 0x10 + i * 4, 1, &val)) {
					*err = ENXIO;
					if (pci_verbose > 2)
						pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Write failed %d", __FUNCTION__, i);
					return NULL;
				}
			}
		}
	}
	r = &d->rom;
	if ((r->flags & 4) && (flags & PCI_INIT_ROM) && !cardbus) {
		HW->xlate(pci_hw_handle, r->addr, &addr, r->flags | 0x80000000);
		info->PciRom = addr;
		info->CpuRom = r->addr;
		info->RomSize = r->size;
		if (!noinit) {
			val = addr | 1;
			if (PCI_write_config32(bus, devfn, 0x30, 1, &val)) {
				*err = ENXIO;
				if (pci_verbose > 2)
					pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Write failed ROM", __FUNCTION__);
				return NULL;
			}
		}
		cmd |= 2;
	}
	if (noinit || shared)
		info->Irq = d->irq;
	else {
		n = 0;
		info->Irq = 0xff;
		if (d->r11a && (flags & PCI_INIT_IRQ) && irq_line_writable(bus, devfn)) {
			uint8_t line;

			ibus = bus;
			idevfn = devfn;
			if ((devfn & 7) && d->r11a == 1 && not_bridge(bus, devfn) && same_irq_pin(bus, devfn)) {
				n = 16;
				if (HW->avail_irq(pci_hw_handle, bus, devfn & 0xf8, irqs, &n)) {
					*err = ENXIO;
					if (pci_verbose > 2)
						pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: No irq", __FUNCTION__);
					return NULL;
				}
				d->irq = irqs[0];
			} else {
				if (d->parent && !cardbus) {
					p = d->parent->dev;
					if (p->class == 0x60700) {
						ibus = p->bus;
						idevfn = p->devfn;
						cardbus = 2;
					}
				}
				n = 16;
				if (HW->avail_irq(pci_hw_handle, ibus, idevfn, irqs, &n)) {
					*err = ENXIO;
					if (pci_verbose > 2)
						pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: No irq2", __FUNCTION__);
					return NULL;
				}
				if (cardbus == 2 && d->parent->dev->irq)
					d->irq = d->parent->dev->irq;
				else if (!shared && n) {
					d->irq = pci_alloc_irq(irqs, n);
					if (d->irq == 0) {
						if (n != 1) {
							*err = ENXIO;
							if (pci_verbose > 2)
								pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Alloc IRQ failed", __FUNCTION__);
							return NULL;
						}
						d->irq = irqs[0];
					} else if (cardbus == 2)
						d->parent->dev->irq = d->irq;
				}
			}
			info->Irq = d->irq;
			if (pci_multi && d->irq != -1) {
				rc = HW->map_irq(pci_hw_handle, ibus, idevfn, d->irq, d->r11a + 9, 1);
				if (rc && pci_verbose > 2)
					pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Map IRQ %x failed %x!", __FUNCTION__, d->irq, rc);
			}
			line = d->irq;
			if (PCI_write_config8(ibus, idevfn, 0x3c, 1, &line)) {
				*err = ENXIO;
				if (pci_verbose > 2)
					pci_slogf(SLOGC_PCI, _SLOG_ERROR, "%s: Write IRQ failed", __FUNCTION__);
				return NULL;
			}
		}
	}
	get_translations(pci_hw_handle, info);
	if (flags & PCI_MASTER_ENABLE)
		cmd |= 4;
	if ((d->class & 0xff0000) == 0x30000) {
		uint16_t cmd2;

		PCI_read_config16(bus, devfn, 4, 1, &cmd2);
		cmd |= cmd2;
		cmd |= 1;
	}
	if (!noinit) {
		pci_enable_command(bus, devfn, cmd);
		if (d->r110 == 0) {
			d->r110 = flags;
			if (!mgr && !again) {
				d->attach++;
				ocb->nattach++;
			}
			if (!d->r119 && (flags & PCI_PERSIST)) {
				d->r119 = 1;
				for (i = 0; i < 6; i++) {
					r = &d->res[i];
					if (r->flags)
						r->flags |= 0x80;
				}
				r = &d->rom;
				if (r->flags)
					r->flags |= 0x80;
			}
		} else {
			d->r110 |= flags;
			d->attach++;
			ocb->nattach++;
		}
		if (ocb->ndevs == 0)
			ocb->devs[0] = d;
		else {
			for (i = 0; i < 20; i++) {
				if (ocb->devs[i] == d)
					break;
				if (ocb->devs[i] == NULL) {
					ocb->devs[i] = d;
					break;
				}
			}
		}
		ocb->ndevs++;
	} else {
		if (!again) {
			d->attach++;
			ocb->nattach++;
		}
		if (handle)
			pci_enable_command(bus, devfn, cmd);
	}
	flags >>= 28;
	if (flags & 1) {
		b = find_bus(bus);
		if (b) {
			info->IoBase = b->io_base;
			info->IoLimit = b->io_limit;
			info->MemBase = b->mem_base;
			info->MemLimit = b->mem_limit;
			if (pci_verbose > 2)
				pci_slogf(SLOGC_PCI, _SLOG_DEBUG1, "I/O Start %llx - Mem Start %llx", b->io_base, b->mem_base);
		}
	}
	return d;
}

static inline void release(struct pci_devinfo *d)
{
	int i;
	struct pci_res *r;

	for (i = 0; i < 6; i++)
		if (d->res[i].addr)
			d->res[i].addr &= (d->res[i].addr & ~3) ? 3 : 0xf;
	r = &d->rom;
	if (r->addr)
		r->addr &= 0x7fe;
	if (d->parent->dev->class != 0x60700) {
		if (d->irq != 0 && d->irq != 0xffffffff)
			pci_free_irq(d->irq);
	}
	if (d->io_window.addr)
		pci_free_resource(&d->io_window, d->bus);
	if (d->mem_window.addr)
		pci_free_resource(&d->mem_window, d->bus);
	if (d->pmem_window.addr)
		pci_free_resource(&d->pmem_window, d->bus);
}

static inline int rescan(void)
{
	int i;
	uint32_t id;
	uint8_t dev, fn;
	uint8_t devfn;
	uint8_t bus;
	int nfn;
	int old;
	struct pci_devinfo *d;
	int nseen;
	struct pci_devinfo *prev = NULL;
	int8_t hdr;
	uint32_t found;
	uint8_t *seen, *p;
	nseen = 0;
	i = 0;
	old = pci_mech;

	seen = calloc(100, 2);
	if (seen == NULL)
		return -1;
	p = seen;
	for (bus = 0; bus <= pci_r70; bus++) {
		for (dev = 0; dev < 32; dev++) {
			nfn = 1;
			for (fn = 0; fn < nfn; fn++) {
				devfn = PCI_DEVFUNC(dev, fn);
				if (PCI_read_config32(bus, devfn, 0, 1, &id))
					break;
				if (id == 0 || id == 0xffffffff)
					continue;
				if (fn == 0) {
					if (PCI_read_config8(bus, devfn, 0xe, 1, &hdr))
						break;
					if (hdr < 0)
						nfn = 8;
				}
				found = 0;
				d = pci_devices;
				do {
					if (bus == d->bus && d->devfn == devfn) {
						p[0] = bus;
						p[1] = devfn;
						p += 2;
						nseen++;
						found = 1;
						break;
					}
					d = d->next;
				} while (d);
				i++;
				if (found)
					continue;
				if (PCI_read_config32(bus, devfn, 8, 1, &id))
					break;
				if (id == 0 || id == 0xffffffff)
					break;
				id = (id >> 8) & 0xffff00;
				if (id == 0x60000 || id == 0x60400)
					continue;
				if (scan_device(bus, bus, devfn)) {
					free(seen);
					return -1;
				}
			}
		}
	}
	if (i < old) {
		pci_mech = i;
		d = pci_devices;
		do {
			found = 0;
			for (i = 0, p = seen; i < nseen; i++, p += 2)
				if (d->bus == p[0] && d->devfn == p[1]) {
					found = 1;
					break;
				}
			if (!found) {
				if (!prev)
					pci_devices = d->next;
				else
					prev->next = d->next;
				release(d);
				if (d->next == NULL) {
					pci_devices_tail = prev;
					free(d);
					break;
				}
				free(d);
				d = prev;
				continue;
			}
			prev = d;
		} while ((d = d->next) != NULL);
	}
	free(seen);
	return 0;
}

typedef int (*cfg_fn)(uint8_t, uint8_t, unsigned, unsigned, void *);
int PCI_IoMsg(resmgr_context_t *ctp, pci_msg_t *msg, struct pci_ocb *ocb) __asm__("FUN_08047a80");
int PCI_IoMsg(resmgr_context_t *ctp, pci_msg_t *msg, struct pci_ocb *ocb)
{
	int last;
	uint8_t bus;
	uint8_t devfn;
	unsigned wr;
	int ret;
	uint32_t version, hardware;
	unsigned size = 0;
	struct pci_devinfo *d = pci_devices;
	pci_reply_t reply;
	uint64_t addr;
	pci_data_t *data = (pci_data_t *)((char *)msg + 16);
	uint32_t err;

	if (msg->i.hdr.mgrid != _IOMGR_PCI)
		return ENOSYS;
	err = 0;
	memcpy(&reply, msg, msg->i.hdr.combine_len);
	switch (msg->i.hdr.subtype) {
	case 0:
		ret = PCI_read_config8(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, reply.d.cfg.data);
		size = 0x108;
		break;
	case 1:
		ret = PCI_read_config16(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, reply.d.cfg.data);
		size = 0x108;
		break;
	case 2:
		ret = PCI_read_config32(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, reply.d.cfg.data);
		size = 0x108;
		break;
	case 3:
		ret = PCI_write_config8(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, data->cfg.data);
		break;
	case 4:
		ret = PCI_write_config16(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, data->cfg.data);
		break;
	case 5:
		ret = PCI_write_config32(data->cfg.bus, data->cfg.devfn, data->cfg.offset, data->cfg.count, data->cfg.data);
		break;
	case 6:
	case 7: {
		cfg_fn fn;
		struct pci_devinfo *dev;

		ret = PCI_DEVICE_NOT_FOUND;
		wr = msg->i.hdr.subtype != 6;
		dev = data->dev.handle;
		for (; d; d = d->next)
			if (d == dev) {
				bus = d->bus;
				devfn = d->devfn;
				switch (data->dev.size) {
				case 1:
					fn = wr ? (cfg_fn)PCI_write_config8 : PCI_read_config8;
					break;
				case 2:
					fn = wr ? (cfg_fn)PCI_write_config16 : PCI_read_config16;
					break;
				case 4:
					fn = wr ? (cfg_fn)PCI_write_config32 : PCI_read_config32;
					break;
				default:
					goto out;
				}
				ret = fn(bus, devfn, data->dev.offset, data->dev.count, reply.d.dev.data);
				size = 0x10c;
				break;
			}
		break;
	}
	case 8:
		ret = find_dev(data->find.device, data->find.vendor, data->find.index, &bus, &devfn);
		reply.d.find.bus = bus;
		reply.d.find.devfn = devfn;
		size = 0x10;
		break;
	case 9:
		ret = find_cls(data->cls.class, data->cls.index, &bus, &devfn);
		reply.d.find.bus = bus;
		reply.d.find.devfn = devfn;
		size = 0x10;
		break;
	case 10:
		ret = present(&last, &version, &hardware);
		reply.d.present.last = last;
		reply.d.present.version = version;
		reply.d.present.hardware = hardware;
		size = 0xc;
		break;
	case 11:
		ret = HW->xlate(pci_hw_handle, data->xl.addr_lo, &addr, data->xl.flags);
		reply.d.xl.addr = addr;
		size = 0xc;
		break;
	case 12:
		reply.d.ver.version = pci_version;
		size = 4;
		ret = 0;
		reply.d.ver.mech = pci_mech;
		break;
	default:
		err = ENOSYS;
		ret = 0;
		break;
	case 13:
		reply.d.attach.handle = PCI_attach_device(data->attach.handle, data->attach.flags, data->attach.index, &reply.d.attach.info, ocb, &err);
		if (reply.d.attach.handle) {
			size = 0xfc;
			ret = 0;
		} else
			ret = PCI_DEVICE_NOT_FOUND;
		break;
	case 14:
		ret = detach_device(data->detach.handle, ocb, 0);
		break;
	case 15:
		ret = HW->map_irq(pci_hw_handle, data->irq.bus, data->irq.devfn, data->irq.line, data->irq.pin, 1);
		break;
	case 16:
		ret = rescan();
		break;
	case 17:
		ret = HW->route(&reply.d.route.size, &reply.d.route.irqs);
		if (ret == 0)
			size = 0x208;
		break;
	}
out:
	if (err)
		return err;
	reply.status = ret;
	ctp->status = 0;
	reply.size = size + 8;
	reply.u.hdr.combine_len = size + 16;
	ctp->iov[0].iov_len = size + 16;
	ctp->iov[0].iov_base = &reply;
	MsgReplyv(ctp->rcvid, ret, ctp->iov, 1);
	return _RESMGR_NOREPLY;
}
