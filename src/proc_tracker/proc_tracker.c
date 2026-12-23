/* cflags: -O3 -fno-strict-aliasing -fno-align-functions -fno-align-jumps -fno-regmove -fno-gcse -fno-rerun-cse-after-loop */
#include <errno.h>
#include <semaphore.h>
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/syspage.h>
#include <unistd.h>
#include "kdebug.h"
#include "kprintf.h"

struct thread_offsets {
	unsigned short th_tid_off;
	unsigned short th_process_off;
	unsigned short pr_pid_off;
	unsigned short th_pri_off;
};

static int num_ticks = 2000;
static int show_names = 1;
static int show_idle = 1;
static int clock_period;
static int secure;
static int tick_count;
static sem_t term_sem;
static struct _clockperiod old_period;

static void usage(void)
{
	puts("proc_tracker - keep track of the active thread by installing a timer IR");
	puts("               and using direct serial output.");
	puts("               use this to hunt system freezes by chance using serial output");
	puts("               that does not go through a driver but uses direct HW output");
	puts("\nproc_tracker [-n num_ticks] [-i useconds]");
	puts("\nOptions:");
	puts(" -n num_ticks - dump active thread every # timer ticks, default is 2000");
	puts(" -i useconds  - optional new value for clockperiod to use");
	puts(" -noidle      - be silent about IDLE thread");
	puts(" -nonames     - do not report process names");
	puts(" -x           - only dump thread sturcture field offsets");
	puts(" -z           - add secure data access for active thread to verify result");
	puts("Output:");
	puts("'[track(prc) <name> <pid> <tid> <piro> <ip>]'");
	puts("'[track(cli) <name> <pid> <tid> <piro> <ip>]'");
	puts("Output without names:");
	puts("'[track(prc) <pid> <tid> <piro> <ip>]'");
	puts("'[track(cli) <pid> <tid> <piro> <ip>]'");
	puts("where");
	puts("(prc) - is the current active process/thread on this timer IR");
	puts("(cli) - is the thread on behalf which (prc) is working (e.g. a MsgSend)");
	puts("NOTE:");
	puts("   -x and -z are for testing purpose only");
	puts("You'll see output only on the serial console");
	puts("Do not use a 'num_ticks' that is too small, direct HW output is expensive");
	puts("and doing too much of it may throw out interrupt timings.");
	puts("This is not for productive/delivery releases!");
	printf("\n");
}

static void sig_handler(int signo, siginfo_t *info, void *context)
{
	if (info->si_code > 0)
		return;
	if (sem_post(&term_sem) != 0) {
		printf("[proc_tracker] - can't signal the terminating semaphore, errno is %d - %s\n", errno, strerror(errno));
		exit(-1);
	}
	printf("[proc_tracker] - received user termination signal %d\n", signo);
}

static const struct sigevent *offsets_isr(void *area, int id)
{
	struct thread_offsets *offsets = area;
	const struct kdebug_private *kdbg;

	InterruptDisable();
	kdbg = SYSPAGE_ENTRY(system_private)->kdebug_info->kdbg_private;
	InterruptEnable();
	offsets->pr_pid_off = kdbg->pr_pid_off;
	offsets->th_pri_off = kdbg->th_pri_off;
	offsets->th_process_off = kdbg->th_process_off;
	offsets->th_tid_off = kdbg->th_tid_off;
	return NULL;
}

static void proc_tracker_get_offsets(struct thread_offsets *kdebug, struct thread_offsets *intern)
{
	int id;

	kdebug->pr_pid_off = 0;
	kdebug->th_pri_off = 0;
	kdebug->th_process_off = 0;
	kdebug->th_tid_off = 0;
	if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
		printf("[proc_tracker_get_offsets] - can't get I/O privileges, errno is %d - %s\n", errno, strerror(errno));
		exit(-1);
	}
	id = InterruptAttach(SYSPAGE_ENTRY(qtime)->intr, offsets_isr, kdebug, sizeof(*kdebug), _NTO_INTR_FLAGS_PROCESS | _NTO_INTR_FLAGS_TRK_MSK);
	if (id == -1)
		printf("proc_tracker_get_offsets] - can't attach interrupt handler, errno is %d - %s\n", errno, strerror(errno));
	delay(10);
	InterruptDetach(id);
	intern->th_tid_off = offsetof(struct thread_entry, tid);
	intern->th_process_off = offsetof(struct thread_entry, process);
	intern->th_pri_off = offsetof(struct thread_entry, priority);
	intern->pr_pid_off = offsetof(struct process_entry, pid);
}

static const struct sigevent *timer_isr(void *area, int id)
{
	const struct kdebug_private *kdbg;
	struct thread_entry *thread;
	unsigned ip;
	char *name;
	char buffer[32];

	if (++tick_count >= num_ticks) {
		InterruptDisable();
		kdbg = SYSPAGE_ENTRY(system_private)->kdebug_info->kdbg_private;
		thread = *(struct thread_entry **)kdbg->actives;
		InterruptEnable();
		if (thread->process->pid != 1 || thread->tid != 0 || show_idle) {
			ip = ((SH_CPU_REGISTERS *)((char *)thread + kdbg->th_reg_off))->pc;
			if (show_names) {
				name = *(char **)((char *)thread->process + kdbg->pr_debug_name_off);
				strncpy(buffer, name ? name : "n/a", sizeof(buffer) - 1);
				kprintf("[track(prc) %s %d %d %d %x]\n", buffer, thread->process->pid, thread->tid + 1, thread->priority, ip);
			} else {
				kprintf("[track(prc) %d %d %d %x]\n", thread->process->pid, thread->tid + 1, thread->priority, ip);
			}
			if (secure) {
				char *process = *(char **)((char *)thread + kdbg->th_process_off);
				int pid = *(int *)(process + kdbg->pr_pid_off);
				int tid = *(int *)((char *)thread + kdbg->th_tid_off) + 1;
				unsigned char priority = *(int *)((char *)thread + kdbg->th_pri_off);
				kprintf("[track(old) %d %d %d %x]\n", pid, tid, priority, ip);
			}
			if (thread->client) {
				ip = ((SH_CPU_REGISTERS *)((char *)thread->client + kdbg->th_reg_off))->pc;
				if (show_names) {
					name = *(char **)((char *)thread->client->process + kdbg->pr_debug_name_off);
					name = name ? name : "n/a";
					strncpy(buffer, name, sizeof(buffer) - 1);
					kprintf("[track(cli) %s %d %d %d %x]\n", buffer, thread->client->process->pid, thread->client->tid + 1, thread->client->priority, ip);
				} else {
					kprintf("[track(cli) %d %d %d %x]\n", thread->client->process->pid, thread->client->tid + 1, thread->client->priority, ip);
				}
			}
		}
		tick_count = 0;
	}
	return NULL;
}

static void proc_tracker_run_test(void)
{
	struct thread_offsets kdebug;
	struct thread_offsets intern;

	proc_tracker_get_offsets(&kdebug, &intern);
	puts("------------------------------------------");
	puts("[proc_tracker_run_test] - struct offset comparision");
	printf("                   %8s - %8s\n", "intern", "kdebug");
	printf("   th_tid_off      %8d - %8d\n", intern.th_tid_off, kdebug.th_tid_off);
	printf("   th_process_off  %8d - %8d\n", intern.th_process_off, kdebug.th_process_off);
	printf("   th_pri_off      %8d - %8d\n", intern.th_pri_off, kdebug.th_pri_off);
	printf("   pr_pid_off      %8d - %8d\n", intern.pr_pid_off, kdebug.pr_pid_off);
	puts("------------------------------------------");
}

static void parse_options(int argc, char *argv[])
{
	const char *options = "hi:n:sxz";
	char c;

	while ((c = getopt(argc, argv, options)) != -1) {
		switch (c) {
		case 'h':
			usage();
			exit(0);
		case 'i':
			clock_period = atol(optarg);
			if (clock_period < 100 || clock_period > 10000) {
				printf("[proc_tracker] - usecond value '%s', is out of range\n", optarg);
				usage();
				exit(-1);
			}
			break;
		case 'n':
			if (strcmp("oidle", optarg) == 0) {
				show_idle = 0;
			} else if (strcmp("onames", optarg) == 0) {
				show_names = 0;
			} else {
				num_ticks = atol(optarg);
				if (num_ticks < 100) {
					printf("[proc_tracker] - num_ticks value '%s', is not valid\n", optarg);
					usage();
					exit(-1);
				}
			}
			break;
		case 'x':
			proc_tracker_run_test();
			exit(-1);
		case 'z':
			secure = 1;
			break;
		default:
			usage();
			exit(-1);
		}
	}
}

int main(int argc, char *argv[])
{
	struct thread_offsets kdebug;
	struct thread_offsets intern;
	int compatible = 1;
	int id;

	proc_tracker_get_offsets(&kdebug, &intern);
	if (kdebug.pr_pid_off != intern.pr_pid_off || kdebug.th_pri_off != intern.th_pri_off
			|| kdebug.th_process_off != intern.th_process_off || kdebug.th_tid_off != intern.th_tid_off)
		compatible = 0;
	if (!compatible) {
		puts("[proc_tracker] - incompatible thread structures, can't run");
		exit(-1);
	}
	parse_options(argc, argv);
	if (sem_init(&term_sem, 0, 0) != 0) {
		printf("[proc_tracker] - can't initialize semaphore, errno is %d - %s\n", errno, strerror(errno));
		exit(-1);
	}
	if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
		printf("[proc_tracker] - can't get I/O privileges, errno is %d - %s\n", errno, strerror(errno));
		exit(-1);
	}

	struct sigaction action;
	struct _clockperiod period;
	struct qtime_entry *qtime;

	action.sa_flags = SA_SIGINFO;
	sigemptyset(&action.sa_mask);
	action.sa_sigaction = sig_handler;
	sigaction(SIGTERM, &action, NULL);
	sigemptyset(&action.sa_mask);
	action.sa_sigaction = sig_handler;
	sigaction(SIGINT, &action, NULL);
	kprintf_init();
	qtime = SYSPAGE_ENTRY(qtime);
	if (clock_period) {
		period.fract = 0;
		period.nsec = clock_period * 1000;
		if (ClockPeriod(CLOCK_REALTIME, &period, &old_period, 0) == -1) {
			printf("[proc_tracker] - could not set given clock period '%d', errno is %d - '%s'", clock_period, errno, strerror(errno));
			exit(-1);
		}
	}
	if (procmgr_daemon(0, 0) == -1)
		puts("proc_tracker] - procmgr_daemon failed");
	id = InterruptAttach(qtime->intr, timer_isr, NULL, 0, _NTO_INTR_FLAGS_PROCESS | _NTO_INTR_FLAGS_TRK_MSK);
	if (id == -1) {
		printf("proc_tracker] - can't attach interrupt handler, errno is %d - %s\n", errno, strerror(errno));
	} else if (sem_wait(&term_sem) == -1) {
		printf("[proc_tracker] - failed to wait on semaphore, errno is %d - %s\n", errno, strerror(errno));
	} else {
		puts("proc_tracker] - terminating");
		if (InterruptDetach(id) == -1)
			printf("proc_tracker] - can't detach interrupt handler, errno is %d - %s\n", errno, strerror(errno));
	}
	if (clock_period) {
		if (ClockPeriod(CLOCK_REALTIME, &old_period, NULL, 0) == -1)
			printf("proc_tracker] - can't rest clockperiod to original value, errno is %d - %s\n", errno, strerror(errno));
	}
	return 0;
}
