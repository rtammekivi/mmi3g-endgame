#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/syspage.h>
#include "server.h"
#include "sh7785.h"

extern int pci_default_board;
extern uint8_t dev_present[16][4] __asm__("d_080525b8");
extern int pci_irq_level[16][8] __asm__("d_080527fc");

struct kdbg_private {
	unsigned flags;
	void **actives;
	void *r08[3];
	unsigned short vector_ver;
	unsigned short th_tid_off;
	unsigned short th_reg_off;
	unsigned short th_process_off;
	unsigned short pr_pid_off;
};

struct kdbg_info {
	void *r00[5];
	const struct kdbg_private *kdbg_private;
};

char *bitmask_snprintf(unsigned long val, const char *p, char *buf, size_t buflen);
void *errmon_thread(void *arg);
void errmon_finish(struct sh7785 *h);
const struct sigevent *errmon_isr(void *area, int id);

const char pcic_ir_bits[] = "\020\017TTADI\012TMTOI\011MDEI\010APEDI\007SEDI\006DPEITW\005PEDITR"
	"\004TADIM\003MADIM\002MWPDI\001MRDPEI";
const char pcic_cir_bits[] = "\177\020b\037MTEM\0b\032RWTET\0f\000\004ECL\0";
const char pcic_aint_bits[] = "\020\016MBI\015TBTOI\014MBTOI\004TAI\003MAI\002RDPEI\001WDPEI";
const char pcic_bmir_bits[] = "\020\005REQ3BME\004REQ2BME\003REQ1BME\002REQ0BME\001PCICBME";
const char pcicr_bits[] = "\020\014PFCS\013FTO\012PFE\011TBS\007BMAM\003IOCS\002RSTCTL\001CFINIT";

uint32_t hw_cfg_read(struct sh7785 *h, uint32_t devfn, uint32_t reg, int size)
{
	uint32_t addr = devfn | reg | 0x80000000;
	uint32_t v, ret = 0;

	if (h == NULL)
		return ret;
	PCIC_REG32(h, PCIC_PCIPAR) = addr & ~3;
	v = in32((uintptr_t)h->regs + PCIC_PCIPDR);
	if (size == 1) {
		v >>= (addr & 3) << 3;
		v &= 0xff;
	} else if (size == 2) {
		v >>= (addr & 3) << 3;
		v &= 0xffff;
	}
	ret = v;
	return ret;
}

void hw_cfg_write(struct sh7785 *h, uint32_t devfn, uint32_t reg, uint32_t val, int size)
{
	uint32_t addr = devfn | reg | 0x80000000;
	uint32_t old, mask;

	if (h == NULL)
		return;
	PCIC_REG32(h, PCIC_PCIPAR) = addr & ~3;
	old = in32((uintptr_t)h->regs + PCIC_PCIPDR);
	switch (size) {
	case 1:
		mask = 0xff << ((addr & 3) << 3);
		val <<= (addr & 3) << 3;
		break;
	case 2:
		mask = 0xffff << ((addr & 3) << 3);
		val <<= (addr & 3) << 3;
		break;
	default:
		mask = 0xffffffff;
		break;
	}
	val = (old & ~mask) | (val & mask);
	out32((uintptr_t)h->regs + PCIC_PCIPDR, val);
}

void hw_set_bar(struct sh7785 *h, uint32_t devfn, uint32_t val, int bar, int mem)
{
	uint32_t cmd = hw_cfg_read(h, devfn, 4, 2);

	if (mem) {
		hw_cfg_write(h, devfn, bar * 4 + 0x10, val, 4);
		hw_cfg_write(h, devfn, 4, cmd | 2, 2);
	} else {
		hw_cfg_write(h, devfn, bar * 4 + 0x10, val, 4);
		hw_cfg_write(h, devfn, 4, cmd | 1, 2);
	}
}

int hw_probe_device(struct sh7785 *h, uint8_t dev, uint8_t func)
{
	uint32_t devfn, vid, did;
	uintptr_t status;

	if (h == NULL)
		return 0;
	status = (uintptr_t)h->regs + 6;
	out16(status, 0xfa60);
	devfn = (dev << 11) | (func << 8);
	vid = hw_cfg_read(h, devfn, 0, 2);
	if ((in16(status) >> 13) & 1)
		return 0;
	did = hw_cfg_read(h, devfn, 2, 2);
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d.%d vid:%04x did:%04x", dev, func, vid, did);
	return 1;
}

uint32_t hw_size_align(uint32_t size)
{
	uint32_t b = 16;

	if (size == 0)
		return 0;
	for (; !(size & b); b += b)
		;
	return b;
}

int sh7785_scan(struct sh7785 *h)
{
	uint32_t dev, top, best, best_devfn, best_bar, base;
	uint32_t func, bar, v, size, sz;
	uint32_t i, j, k, n;

	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: scan for devices");
	i = 0;
	do {
		if (hw_probe_device(h, i, 0)) {
			dev_present[i][0] = 1;
			if ((uint8_t)(hw_cfg_read(h, i << 11, 12, 4) >> 16)) {
				for (j = 1; j <= 3; j++) {
					if (hw_probe_device(h, i, j))
						dev_present[i][j] = 1;
					else
						dev_present[i][j] = 0;
				}
			}
		} else {
			for (j = 0; j <= 3; j++)
				dev_present[i][j] = 0;
		}
	} while (++i <= 15);

	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: allocate memory and I/O");
	best_devfn = 0;
	best_bar = 0;
	for (dev = (pci_default_board == 0); dev <= 15; dev++) {
		for (func = 0; func <= 3; func++) {
			if (!dev_present[dev][func])
				break;
			for (bar = 0; bar <= 5; bar++)
				hw_cfg_write(h, dev << 11 | func << 8, 16 + bar * 4, 0xffffffff, 4);
		}
	}
	top = 0x200000;
	for (;;) {
		best = 0;
		if (pci_default_board == 0)
			dev = 1;
		else
			dev = 0;
		for (; dev <= 15; dev++) {
			for (func = 0; func <= 3; func++) {
				if (!dev_present[dev][func])
					break;
				for (bar = 0; bar <= 5; bar++) {
					v = hw_cfg_read(h, dev << 11 | func << 8, 16 + bar * 4, 4);
					if (v && (v & 0xf0000001) == 0xf0000001) {
						sz = hw_size_align(v);
						if (sz > best) {
							best = sz;
							best_devfn = dev << 11 | func << 8;
							best_bar = bar;
						}
					}
				}
			}
		}
		if (best == 0)
			break;
		size = best;
		if (size <= 0xfff)
			best = 0x1000;
		top -= best;
		hw_set_bar(h, best_devfn, top, best_bar, 0);
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d:%d addr:%08x size:%08x I/O",
		    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar, top, size);
	}
	if (pci_default_board) {
		size = 0;
	} else {
		InterruptDisable();
		hw_cfg_write(h, 0, 16, 0xffffffff, 4);
		size = hw_size_align(hw_cfg_read(h, 0, 16, 4));
		hw_set_bar(h, 0, 0xc0000000, 0, 1);
		InterruptEnable();
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: 0:0:0 addr:%08x size:%08x MEM", 0xc0000000, size);
	}
	top = 0xe0000000;
	base = 0xc0000000 + size;
	for (;;) {
		best = 0;
		if (pci_default_board == 0)
			dev = 1;
		else
			dev = 0;
		for (; dev <= 15; dev++) {
			for (func = 0; func <= 3; func++) {
				if (!dev_present[dev][func])
					break;
				for (bar = 0; bar <= 5; bar++) {
					v = hw_cfg_read(h, dev << 11 | func << 8, 16 + bar * 4, 4);
					if (v && (v & 0xf0000000) == 0xf0000000 && (v & 1) == 0) {
						sz = hw_size_align(v);
						if (sz > best) {
							best = sz;
							best_devfn = dev << 11 | func << 8;
							best_bar = bar;
						}
					}
				}
			}
		}
		if (best == 0)
			break;
		size = best;
		if (size <= 0xfff)
			best = 0x1000;
		if (top - best < base) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "ERROR: PCI MEM space %d:%d:%d cannot be mapped\n",
			    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar);
			break;
		}
		top -= best;
		hw_set_bar(h, best_devfn, top, best_bar, 1);
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d:%d addr:%08x size:%08x MEM",
		    (best_devfn >> 11) & 15, (best_devfn >> 8) & 7, best_bar, top, size);
	}
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: configure latency timers");
	for (k = 0; k <= 15; k++) {
		for (n = 0; n <= 3; n++) {
			if (!dev_present[k][n])
				break;
			if (pci_irq_level[k][n]) {
				hw_cfg_write(h, k << 11 | n << 8, 13, pci_irq_level[k][n], 1);
				pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI: %d:%d lat:%d", k, n, (uint8_t)pci_irq_level[k][n]);
			}
		}
	}
	return 0;
}

int detect_cpu(void)
{
	uint32_t pvr, prr;

	if ((sh_cpu = sh_cpu_identify(&pvr, &prr)) != NULL) {
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "CPU detected: %s", sh_cpu->name);
		return 1;
	}
	pci_slogf(SLOGC_PCI, 10, "could not determine CPU type [PVR=%x, PRR=%x]", pvr, prr);
	return 0;
}

int check_pcicr(uint32_t pcicr)
{
	int fto = !(pcicr & 0x400);

	if (fto) {
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "PCICR=0x%x violates SH778x limitation (FTO=0)", pcicr);
		return 0;
	}
	if ((pcicr & 0xe00) == 0xe00) {
		int lim = !(sh_cpu->flags & 0x800);

		if (lim) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "PCICR=0x%x violates SH778x limitation (PFCS,FTO,PFE=1,1,1)",
			    pcicr);
			return 0;
		}
	}
	return 1;
}

int errmon_start(struct sh7785 *h)
{
	struct sched_param param;
	pthread_attr_t attr;
	struct errmon *em;
	int ret;

	if ((em = calloc(1, sizeof *em)) != NULL) {
		h->errmon = em;
		param.sched_priority = 21;
		pthread_attr_init(&attr);
		pthread_attr_setschedpolicy(&attr, SCHED_RR);
		pthread_attr_setschedparam(&attr, &param);
		pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
		pthread_attr_setstacksize(&attr, 0x2000);
		if ((ret = pthread_create(&em->tid, &attr, errmon_thread, h)) != 0) {
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "could not create PCI error monitor thread: %s", strerror(errno));
			free(em);
			h->errmon = NULL;
		}
		return ret;
	}
	pci_slogf(SLOGC_PCI, _SLOG_ERROR, "could not allocate PCI error monitor data: %s", strerror(errno));
	return errno;
}

void errmon_stop(struct sh7785 *h)
{
	struct errmon *em = h->errmon;

	if (em != NULL) {
		pci_slogf(SLOGC_PCI, _SLOG_INFO, "stopping PCI error monitor thread ...");
		pthread_cancel(em->tid);
		pthread_join(em->tid, NULL);
		free(em);
		h->errmon = NULL;
	}
}

void errmon_finish(struct sh7785 *h)
{
	struct errmon *em = h->errmon;

	*(volatile uint32_t *)(h->regs + 0x118) = 0;
	*(volatile uint32_t *)(h->regs + 0x134) = 0;
	InterruptDetach(em->id);
	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI error monitor thread finished.");
}

const struct sigevent *errmon_isr(void *area, int id)
{
	struct sh7785 *h = area;
	struct errmon *em = h->errmon;
	const struct kdbg_private *kp = ((struct kdbg_info *)SYSPAGE_ENTRY(system_private)->kdebug_info)->kdbg_private;
	char *active = *(char **)kp->actives;

	char *process = *(char **)&active[kp->th_process_off];

	em->pid = *(int *)&process[kp->pr_pid_off];
	em->tid1 = *(int *)&active[kp->th_tid_off] + 1;
	InterruptMask(em->irq, em->id);
	return &em->event;
}

static inline int attach_isr(struct sh7785 *h, struct errmon *em)
{
	return InterruptAttach(em->irq, errmon_isr, h, sizeof *h, _NTO_INTR_FLAGS_TRK_MSK);
}

void *errmon_thread(void *arg)
{
	struct sh7785 *h = arg;
	struct errmon *em = h->errmon;
	uint32_t ir, aint, air, cir, bmir;
	int pid, tid, ret;

	pci_slogf(SLOGC_PCI, _SLOG_INFO, "PCI error monitor thread starting ...");
	em->event.sigev_notify = SIGEV_INTR;
	em->irq = 0x2035;
	if ((em->id = attach_isr(h, em)) < 0) {
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "could not attach to IRQ #0x%x, terminating: %s", em->irq,
		    strerror(errno));
		if (errno)
			return (void *)-1;
	}
	pthread_cleanup_push((void (*)(void *))errmon_finish, h);
	*(volatile uint32_t *)(h->regs + 0x118) = 0x43ff;
	*(volatile uint32_t *)(h->regs + 0x134) = 0x380f;
	for (;;) {
		char bits1[256], bits2[256];
		char msg[512];
		char *p, *end;

		bmir = cir = air = 0;
		if ((ret = InterruptWait(0, NULL)) != 0)
			pci_slogf(SLOGC_PCI, _SLOG_ERROR, "InterruptWait: %s", strerror(ret));
		pid = em->pid;
		tid = em->tid1;
		ir = *(volatile uint32_t *)(h->regs + 0x114);
		if (ir) {
			air = *(volatile uint32_t *)(h->regs + 0x11c);
			cir = *(volatile uint32_t *)(h->regs + 0x120);
			*(volatile uint32_t *)(h->regs + 0x114) = ir;
		}
		aint = *(volatile uint32_t *)(h->regs + 0x130);
		if (aint) {
			bmir = *(volatile uint32_t *)(h->regs + 0x138);
			*(volatile uint32_t *)(h->regs + 0x130) = aint;
		}
		InterruptUnmask(em->irq, em->id);
		end = msg + sizeof msg;
		p = msg + snprintf(msg, end - msg, "pid=%d.%d", pid, tid);
		if (ir)
			p += snprintf(p, end - p, "; IR=%s CIR=%s AIR=%x",
			    bitmask_snprintf(ir, pcic_ir_bits, bits1, sizeof bits1),
			    bitmask_snprintf(cir, pcic_cir_bits, bits2, sizeof bits2), air);
		if (aint)
			p += snprintf(p, end - p, "; AINT=%s BMIR=%s",
			    bitmask_snprintf(aint, pcic_aint_bits, bits1, sizeof bits1),
			    bitmask_snprintf(bmir, pcic_bmir_bits, bits2, sizeof bits2));
		*p = 0;
		pci_slogf(SLOGC_PCI, _SLOG_ERROR, "PCI errmon: %s", msg);
	}
	pthread_cleanup_pop(0);
}
