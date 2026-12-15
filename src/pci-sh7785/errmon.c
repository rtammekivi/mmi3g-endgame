#include <errno.h>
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

extern void *errmon_thread(void *arg) __asm__("FUN_0804e680");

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
