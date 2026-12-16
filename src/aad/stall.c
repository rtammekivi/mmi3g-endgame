#include <ctype.h>
#include <devctl.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>

#include "stall.h"

void logmsg(const char *fmt, ...);

#define STALL_FILE "/HBpersistence/aa_stall.log"
#define STALL_MAX 65536
#define STALL_PRIO 40
#define BEAT_MS 500
#define WATCH_MS 1000
#define STALL_MS 4000
#define SAMPLE_MS 1000
#define AGAIN_MS 15000
#define RECORDS 6
#define THREADS 1536
#define TOP 10

struct seen {
	pid_t pid;
	int tid;
	uint64_t ns;
};

struct top {
	procfs_status st;
	uint64_t ns;
};

static volatile unsigned beat;
static struct seen before[THREADS];
static int nbefore;
static struct top top[TOP];
static int ntop;
static uint64_t busy_ns;
static char text[4096];

static uint64_t mono_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void *beat_thread(void *arg)
{
	(void)arg;
	for (;;) {
		beat++;
		delay(BEAT_MS);
	}
	return NULL;
}

static int as_open(pid_t pid)
{
	char path[32];

	snprintf(path, sizeof(path), "/proc/%d/as", (int)pid);
	return open(path, O_RDONLY);
}

static uint64_t ns_before(pid_t pid, int tid, int *hint)
{
	int i, k;

	for (i = 0; i < nbefore; i++) {
		k = (*hint + i) % nbefore;
		if (before[k].pid == pid && before[k].tid == tid) {
			*hint = k + 1;
			return before[k].ns;
		}
	}
	return UINT64_MAX;
}

static void rank(const procfs_status *st, uint64_t ns)
{
	int i, k;

	busy_ns += ns;
	for (i = 0; i < ntop && top[i].ns >= ns; i++)
		;
	if (i >= TOP)
		return;
	if (ntop < TOP)
		ntop++;
	for (k = ntop - 1; k > i; k--)
		top[k] = top[k - 1];
	top[i].st = *st;
	top[i].ns = ns;
}

static void walk(int second)
{
	DIR *d = opendir("/proc");
	struct dirent *e;
	procfs_status st;
	uint64_t was;
	int fd, hint = 0, turns;

	if (!second)
		nbefore = 0;
	if (!d)
		return;
	while ((e = readdir(d))) {
		if (!isdigit((unsigned char)e->d_name[0]))
			continue;
		fd = as_open(atoi(e->d_name));
		if (fd < 0)
			continue;
		memset(&st, 0, sizeof(st));
		st.tid = 1;
		for (turns = 0; turns < THREADS && devctl(fd, DCMD_PROC_TIDSTATUS, &st, sizeof(st), 0) == EOK; turns++) {
			if (!second && nbefore < THREADS) {
				before[nbefore].pid = st.pid;
				before[nbefore].tid = st.tid;
				before[nbefore].ns = st.sutime;
				nbefore++;
			} else if (second && nbefore) {
				was = ns_before(st.pid, st.tid, &hint);
				if (was != UINT64_MAX && st.sutime > was)
					rank(&st, st.sutime - was);
			}
			st.tid++;
		}
		close(fd);
	}
	closedir(d);
}

static const char *state_name(int state)
{
	static const char *const names[] = { "dead", "running", "ready", "stopped", "send", "receive", "reply",
					     "stack", "waitthread", "waitpage", "sigsuspend", "sigwaitinfo",
					     "nanosleep", "mutex", "condvar", "join", "intr", "sem" };

	return state >= 0 && state < (int)(sizeof(names) / sizeof(names[0])) ? names[state] : "?";
}

static void name_of(pid_t pid, char *out, size_t n)
{
	struct {
		procfs_debuginfo info;
		char buf[PATH_MAX];
	} map;
	int fd = as_open(pid);

	snprintf(out, n, "?");
	if (fd < 0)
		return;
	memset(&map, 0, sizeof(map));
	if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), 0) == EOK)
		snprintf(out, n, "%s", map.info.path);
	close(fd);
}

static void record(unsigned idle_ms, int self_prio)
{
	char name[96];
	size_t len;
	off_t size;
	int i, fd;

	walk(0);
	delay(SAMPLE_MS);
	ntop = 0;
	busy_ns = 0;
	walk(1);
	len = snprintf(text, sizeof(text),
		       "stall at %lu s: threads at priority %d got no CPU for %u ms; all threads ran %lu ms of the last %d ms, "
		       "most of it:\n",
		       (unsigned long)(mono_ms() / 1000), self_prio, idle_ms + SAMPLE_MS, (unsigned long)(busy_ns / 1000000),
		       SAMPLE_MS);
	for (i = 0; i < ntop && len < sizeof(text) - 256; i++) {
		const procfs_status *st = &top[i].st;

		name_of(st->pid, name, sizeof(name));
		len += snprintf(text + len, sizeof(text) - len, "  %4lu ms pid %d tid %d priority %d%c %s",
				(unsigned long)(top[i].ns / 1000000), (int)st->pid, (int)st->tid, st->priority,
				st->policy == SCHED_FIFO ? 'f' : st->policy == SCHED_RR ? 'r' : 'o', state_name(st->state));
		if (st->state == STATE_SEND || st->state == STATE_REPLY)
			len += snprintf(text + len, sizeof(text) - len, " on pid %d", (int)st->blocked.connect.pid);
		len += snprintf(text + len, sizeof(text) - len, " ip 0x%08lx %s\n", (unsigned long)st->ip, name);
	}
	fd = open(STALL_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd >= 0) {
		size = lseek(fd, 0, SEEK_END);
		if (size > STALL_MAX) {
			close(fd);
			fd = open(STALL_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		}
	}
	if (fd >= 0) {
		write(fd, text, len);
		fsync(fd);
		close(fd);
	}
	fputs(text, stdout);
	fflush(stdout);
}

static void *watch_thread(void *arg)
{
	unsigned last = beat, idle_ms = 0, records = 0;
	uint64_t next_ms = 0, t;
	int self_prio = (int)(intptr_t)arg, stalled = 0;

	for (;;) {
		delay(WATCH_MS);
		if (beat != last) {
			if (stalled)
				logmsg("stall over: threads at priority %d run again after %u ms", self_prio, idle_ms);
			last = beat;
			idle_ms = 0;
			stalled = 0;
			continue;
		}
		idle_ms += WATCH_MS;
		t = mono_ms();
		if (idle_ms < STALL_MS || records >= RECORDS || t < next_ms)
			continue;
		records++;
		stalled = 1;
		next_ms = t + AGAIN_MS;
		record(idle_ms, self_prio);
		idle_ms += SAMPLE_MS;
	}
	return NULL;
}

void stall_start(void)
{
	pthread_attr_t attr;
	struct sched_param sp;
	pthread_t t;
	int policy = SCHED_RR, rc;

	memset(&sp, 0, sizeof(sp));
	pthread_getschedparam(pthread_self(), &policy, &sp);
	rc = pthread_create(&t, NULL, beat_thread, NULL);
	if (rc == EOK) {
		int self_prio = sp.sched_priority;

		pthread_attr_init(&attr);
		pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy(&attr, SCHED_RR);
		sp.sched_priority = STALL_PRIO;
		pthread_attr_setschedparam(&attr, &sp);
		rc = pthread_create(&t, &attr, watch_thread, (void *)(intptr_t)self_prio);
		pthread_attr_destroy(&attr);
		if (rc == EOK)
			logmsg("stall: watching at priority %d for threads at priority %d left without CPU for %d ms, records in %s",
			       STALL_PRIO, self_prio, STALL_MS, STALL_FILE);
	}
	if (rc != EOK)
		logmsg("stall: no watch thread: %s", strerror(rc));
}
