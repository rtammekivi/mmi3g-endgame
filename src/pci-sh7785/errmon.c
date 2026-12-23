#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/syspage.h>
#include "server.h"
#include "sh7785.h"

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

extern const char pcic_ir_bits[] __asm__("d_08050bf0");
extern const char pcic_cir_bits[] __asm__("d_08050bd4");
extern const char pcic_aint_bits[] __asm__("d_08050bac");
extern const char pcic_bmir_bits[] __asm__("d_08050b80");

char *bitmask_snprintf(unsigned long val, const char *p, char *buf, size_t buflen);
void *errmon_thread(void *arg);
void errmon_finish(struct sh7785 *h);
const struct sigevent *errmon_isr(void *area, int id);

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
