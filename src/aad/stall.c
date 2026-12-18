#include <ctype.h>
#include <devctl.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#include <sys/stat.h>

#include "stall.h"

void logmsg(const char *fmt, ...);

#define SD_DIR "aalog"
#define SD_FILE "stall.log"
#define SD_OLD "stall.old"
#define STALL_MAX (2 * 1024 * 1024)
#define STALL_PRIO 40
#define BEAT_MS 500
#define WATCH_MS 1000
#define CPU_MS 4000
#define STEP_MS 5000
#define TRAIL_MS 3000
#define SAMPLE_MS 1000
#define AGAIN_MS 15000
#define AFTER_END_MS 3000
#define EPISODE_RECORDS 4
#define RECORDS 16
#define THREADS 1536
#define TOP 10
#define HEAD_MAX 16384
#define TEXT_MAX (256 * 1024)

struct seen {
	pid_t pid;
	int tid;
	uint64_t ns;
};

struct top {
	procfs_status st;
	uint64_t ns;
	char name[32];
	char blocked[56];
};

struct age {
	unsigned seq;
	uint64_t since_ms;
};

struct stall_mark stall_marks[STALL_SLOTS];
volatile int stall_trail_tid;
volatile unsigned stall_trail_seq;
volatile unsigned stall_ends;

static const char *const sd_mounts[] = { "/mnt/sdcard10t12", "/mnt/sdcard20t12", "/mnt/sdcard10t11",
					 "/mnt/sdcard20t11", "/mnt/sdcard10t6",	 "/mnt/sdcard20t6" };
static const char *const slot_names[STALL_SLOTS] = { "main", "hmi", "exit" };

static volatile unsigned beat;
static struct seen before[THREADS];
static int nbefore;
static struct top top[TOP];
static int ntop;
static uint64_t busy_ns;
static char head[HEAD_MAX];
static char quick[HEAD_MAX];
static char text[TEXT_MAX];
static size_t nhead, ntext, nquick;
static int nthreads, cut;
static pid_t self_pid;

static pthread_mutex_t sd_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t sd_cond = PTHREAD_COND_INITIALIZER;
static int sd_busy;
static uint64_t sd_since_ms;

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

static void put(char *buf, size_t cap, size_t *len, const char *fmt, ...)
{
	va_list ap;
	int n;

	if (*len + 1 >= cap)
		return;
	va_start(ap, fmt);
	n = vsnprintf(buf + *len, cap - *len, fmt, ap);
	va_end(ap);
	if (n < 0)
		return;
	*len = *len + n < cap ? *len + n : cap - 1;
}

static void note(const char *fmt, ...)
{
	char line[200];
	va_list ap;
	uint64_t t = mono_ms();
	int n;

	n = snprintf(line, sizeof(line), "%lu.%03lu ", (unsigned long)(t / 1000), (unsigned long)(t % 1000));
	va_start(ap, fmt);
	n += vsnprintf(line + n, sizeof(line) - n - 1, fmt, ap);
	va_end(ap);
	if (n > (int)sizeof(line) - 2)
		n = sizeof(line) - 2;
	line[n++] = '\n';
	write(1, line, n);
}

static int sd_open(void)
{
	char dir[64], file[96], old[96];
	unsigned i;
	int fd;

	for (i = 0; i < sizeof(sd_mounts) / sizeof(sd_mounts[0]); i++) {
		snprintf(dir, sizeof(dir), "%s/" SD_DIR, sd_mounts[i]);
		snprintf(file, sizeof(file), "%s/" SD_FILE, dir);
		fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0 && errno == ENOENT && mkdir(dir, 0777) == 0)
			fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
			continue;
		if (lseek(fd, 0, SEEK_END) + (off_t)(nhead + ntext) > STALL_MAX) {
			close(fd);
			snprintf(old, sizeof(old), "%s/" SD_OLD, dir);
			unlink(old);
			rename(file, old);
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		}
		return fd;
	}
	return -1;
}

static void *sd_thread(void *arg)
{
	int fd;

	(void)arg;
	pthread_mutex_lock(&sd_lock);
	for (;;) {
		while (!sd_busy)
			pthread_cond_wait(&sd_cond, &sd_lock);
		pthread_mutex_unlock(&sd_lock);
		fd = sd_open();
		if (fd >= 0) {
			write(fd, head, nhead);
			write(fd, text, ntext);
			fsync(fd);
			close(fd);
		}
		pthread_mutex_lock(&sd_lock);
		sd_busy = 0;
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

static const char *state_name(int state)
{
	static const char *const names[] = { "DEAD",	   "RUNNING",	"READY",       "STOPPED",   "SEND",    "RECEIVE",
					     "REPLY",	   "STACK",	"WAITTHREAD",  "WAITPAGE",  "SIGSUSPEND",
					     "SIGWAITINFO", "NANOSLEEP", "MUTEX",       "CONDVAR",   "JOIN",    "INTR",
					     "SEM",	   "WAITCTX",	"NET_SEND",    "NET_REPLY" };

	return state >= 0 && state < (int)(sizeof(names) / sizeof(names[0])) ? names[state] : "?";
}

static void blocked_on(int fd, const procfs_status *st, char *out, size_t n)
{
	struct {
		int count;
		unsigned owner;
	} mu;

	switch (st->state) {
	case STATE_SEND:
	case STATE_REPLY:
	case STATE_NET_SEND:
	case STATE_NET_REPLY:
		snprintf(out, n, "pid %d chid %d coid %d", (int)st->blocked.connect.pid, (int)st->blocked.connect.chid,
			 (int)st->blocked.connect.coid);
		break;
	case STATE_RECEIVE:
		snprintf(out, n, "chid %d", (int)st->blocked.channel.chid);
		break;
	case STATE_JOIN:
	case STATE_WAITTHREAD:
		snprintf(out, n, "tid %d", (int)st->blocked.join.tid);
		break;
	case STATE_MUTEX:
		if (lseek(fd, (off_t)st->blocked.sync.sync, SEEK_SET) != -1 && read(fd, &mu, sizeof(mu)) == sizeof(mu)) {
			if ((mu.owner & _NTO_SYNC_OWNER_MASK) == 0)
				snprintf(out, n, "mutex 0x%lx with no owner", (unsigned long)st->blocked.sync.sync);
			else if (((mu.owner >> 16) & 0xfff) == ((unsigned)st->pid & 0xfff))
				snprintf(out, n, "mutex 0x%lx of tid %u", (unsigned long)st->blocked.sync.sync,
					 mu.owner & 0xffff);
			else
				snprintf(out, n, "mutex 0x%lx of tid %u pid index %u", (unsigned long)st->blocked.sync.sync,
					 mu.owner & 0xffff, (mu.owner >> 16) & 0xfff);
		} else
			snprintf(out, n, "mutex 0x%lx", (unsigned long)st->blocked.sync.sync);
		break;
	case STATE_CONDVAR:
		snprintf(out, n, "condvar 0x%x of mutex 0x%lx", (unsigned)st->blocked.sync.id,
			 (unsigned long)st->blocked.sync.sync);
		break;
	case STATE_SEM:
		snprintf(out, n, "sem 0x%x", (unsigned)st->blocked.sync.id);
		break;
	case STATE_WAITPAGE:
		snprintf(out, n, "page 0x%lx of pid %d", (unsigned long)st->blocked.waitpage.vaddr,
			 (int)st->blocked.waitpage.pid);
		break;
	case STATE_STACK:
		snprintf(out, n, "stack %u", (unsigned)st->blocked.stack.size);
		break;
	default:
		snprintf(out, n, "-");
	}
}

static void name_of(int fd, char *out, size_t n)
{
	struct {
		procfs_debuginfo info;
		char buf[PATH_MAX];
	} map;
	const char *p;

	snprintf(out, n, "?");
	memset(&map, 0, sizeof(map));
	if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), 0) != EOK)
		return;
	p = strrchr(map.info.path, '/');
	snprintf(out, n, "%s", p ? p + 1 : map.info.path);
}

static void thread_line(char *buf, size_t cap, size_t *len, const procfs_status *st, const char *blocked,
			 uint64_t ns, const char *name)
{
	put(buf, cap, len, "%8d %3d %3d%c %-11s %-36s %5lu %08lx %s\n", (int)st->pid, (int)st->tid, st->priority,
	    st->policy == SCHED_FIFO ? 'f' : st->policy == SCHED_RR ? 'r' : 'o', state_name(st->state), blocked,
	    (unsigned long)(ns / 1000000), (unsigned long)st->ip, name);
}

static void rank(const procfs_status *st, uint64_t ns, const char *name, const char *blocked)
{
	int i, k;

	busy_ns += ns;
	if (!ns)
		return;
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
	snprintf(top[i].name, sizeof(top[i].name), "%s", name);
	snprintf(top[i].blocked, sizeof(top[i].blocked), "%s", blocked);
}

static void walk(int second)
{
	DIR *d = opendir("/proc");
	struct dirent *e;
	procfs_status st;
	char name[64], blocked[56];
	uint64_t was, ns;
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
		if (second)
			name_of(fd, name, sizeof(name));
		memset(&st, 0, sizeof(st));
		st.tid = 1;
		for (turns = 0; turns < THREADS && devctl(fd, DCMD_PROC_TIDSTATUS, &st, sizeof(st), 0) == EOK; turns++) {
			if (!second) {
				if (nbefore < THREADS) {
					before[nbefore].pid = st.pid;
					before[nbefore].tid = st.tid;
					before[nbefore].ns = st.sutime;
					nbefore++;
				}
			} else {
				was = nbefore ? ns_before(st.pid, st.tid, &hint) : UINT64_MAX;
				ns = was != UINT64_MAX && st.sutime > was ? st.sutime - was : 0;
				blocked_on(fd, &st, blocked, sizeof(blocked));
				rank(&st, ns, name, blocked);
				nthreads++;
				if (ntext + 160 < TEXT_MAX)
					thread_line(text, TEXT_MAX, &ntext, &st, blocked, ns, name);
				else
					cut++;
				if (st.pid == self_pid && nhead + 2048 < HEAD_MAX)
					thread_line(head, HEAD_MAX, &nhead, &st, blocked, ns, name);
			}
			st.tid++;
		}
		close(fd);
	}
	closedir(d);
}

static void marks(char *buf, size_t *len, const struct age *ages, const struct age *trail, unsigned cpu_ms,
		  int self_prio, uint64_t now)
{
	int i, tid = stall_trail_tid;

	put(buf, HEAD_MAX, len, "  cpu: threads at priority %d last ran %u ms ago\n", self_prio, cpu_ms);
	for (i = 0; i < STALL_SLOTS; i++) {
		const char *step = stall_marks[i].step;

		put(buf, HEAD_MAX, len, "  %s: %s, %s for %lu ms\n", slot_names[i], step ? step : "not started",
		    stall_marks[i].busy ? "working" : "waiting", (unsigned long)(now - ages[i].since_ms));
	}
	if (tid)
		put(buf, HEAD_MAX, len, "  trail: write %u in flight in tid %d for %lu ms\n", stall_trail_seq / 2 + 1, tid,
		    (unsigned long)(now - trail->since_ms));
	else
		put(buf, HEAD_MAX, len, "  trail: no write in flight, %u done, the last %lu ms ago\n",
		    stall_trail_seq / 2, (unsigned long)(now - trail->since_ms));
}

static void record(const char *why, unsigned nrecord, const struct age *ages, const struct age *trail,
		   unsigned cpu_ms, int self_prio)
{
	static const char columns[] = "     pid tid prio state       blocked on                              ms       ip name\n";
	uint64_t now = mono_ms();
	int i;

	nquick = 0;
	put(quick, HEAD_MAX, &nquick, "stall record %u at %lu.%03lu s: %s\n", nrecord, (unsigned long)(now / 1000),
	    (unsigned long)(now % 1000), why);
	marks(quick, &nquick, ages, trail, cpu_ms, self_prio, now);
	write(1, quick, nquick);
	pthread_mutex_lock(&sd_lock);
	if (sd_busy) {
		now -= sd_since_ms;
		pthread_mutex_unlock(&sd_lock);
		note("stall: no thread list, the SD write of the record before has not ended after %lu ms",
		     (unsigned long)now);
		return;
	}
	pthread_mutex_unlock(&sd_lock);
	memcpy(head, quick, nquick);
	nhead = nquick;
	ntext = 0;
	nthreads = cut = 0;
	walk(0);
	delay(SAMPLE_MS);
	ntop = 0;
	busy_ns = 0;
	put(head, HEAD_MAX, &nhead, " aad's threads, ms of CPU in the %d ms after:\n%s", SAMPLE_MS, columns);
	walk(1);
	put(head, HEAD_MAX, &nhead, " %d threads ran %lu ms of these %d ms, most of it:\n%s", nthreads,
	    (unsigned long)(busy_ns / 1000000), SAMPLE_MS, columns);
	for (i = 0; i < ntop; i++)
		thread_line(head, HEAD_MAX, &nhead, &top[i].st, top[i].blocked, top[i].ns, top[i].name);
	write(1, head + nquick, nhead - nquick);
	put(head, HEAD_MAX, &nhead, " all threads:\n%s", columns);
	if (cut)
		put(text, TEXT_MAX, &ntext, " %d more threads left out\n", cut);
	put(text, TEXT_MAX, &ntext, "\n");
	pthread_mutex_lock(&sd_lock);
	sd_busy = 1;
	sd_since_ms = mono_ms();
	pthread_cond_signal(&sd_cond);
	pthread_mutex_unlock(&sd_lock);
}

static void age_of(struct age *a, unsigned seq, uint64_t now)
{
	if (a->seq != seq) {
		a->seq = seq;
		a->since_ms = now;
	}
}

static void *watch_thread(void *arg)
{
	struct age ages[STALL_SLOTS], trail, cpu;
	char why[160];
	unsigned records = 0, episode = 0, cpu_ms;
	uint64_t next_ms = 0, began_ms = 0, end_ms = 0, t;
	int self_prio = (int)(intptr_t)arg, stalled = 0, i;
	unsigned ends = stall_ends;

	t = mono_ms();
	cpu.seq = beat;
	cpu.since_ms = t;
	trail.seq = stall_trail_seq;
	trail.since_ms = t;
	for (i = 0; i < STALL_SLOTS; i++) {
		ages[i].seq = stall_marks[i].seq;
		ages[i].since_ms = t;
	}
	for (;;) {
		delay(WATCH_MS);
		t = mono_ms();
		age_of(&cpu, beat, t);
		age_of(&trail, stall_trail_seq, t);
		for (i = 0; i < STALL_SLOTS; i++)
			age_of(&ages[i], stall_marks[i].seq, t);
		cpu_ms = (unsigned)(t - cpu.since_ms);
		why[0] = 0;
		if (cpu_ms >= CPU_MS)
			snprintf(why, sizeof(why), "threads at priority %d got no CPU for %u ms", self_prio, cpu_ms);
		else if (stall_trail_tid && t - trail.since_ms >= TRAIL_MS)
			snprintf(why, sizeof(why), "a trail write in tid %d has not ended after %lu ms", stall_trail_tid,
				 (unsigned long)(t - trail.since_ms));
		else
			for (i = 0; i < STALL_SLOTS; i++)
				if (stall_marks[i].busy && t - ages[i].since_ms >= STEP_MS) {
					const char *step = stall_marks[i].step;

					snprintf(why, sizeof(why), "%s thread stands in \"%s\" for %lu ms", slot_names[i],
						 step ? step : "?", (unsigned long)(t - ages[i].since_ms));
					break;
				}
		if (ends != stall_ends) {
			ends = stall_ends;
			end_ms = t;
		}
		if (!why[0] && end_ms && t - end_ms >= AFTER_END_MS) {
			end_ms = 0;
			if (records < RECORDS) {
				records++;
				record("3 s after a session end", records, ages, &trail, cpu_ms, self_prio);
			}
			continue;
		}
		if (!why[0]) {
			if (stalled)
				note("stall over after %lu ms", (unsigned long)(t - began_ms));
			stalled = 0;
			continue;
		}
		if (!stalled) {
			stalled = 1;
			began_ms = t;
			episode = 0;
			next_ms = 0;
		}
		if (episode >= EPISODE_RECORDS || records >= RECORDS || t < next_ms)
			continue;
		episode++;
		records++;
		next_ms = t + AGAIN_MS;
		record(why, records, ages, &trail, cpu_ms, self_prio);
	}
	return NULL;
}

void stall_start(void)
{
	pthread_attr_t attr;
	struct sched_param sp;
	pthread_t t;
	int policy = SCHED_RR, rc, self_prio;

	self_pid = getpid();
	memset(&sp, 0, sizeof(sp));
	pthread_getschedparam(pthread_self(), &policy, &sp);
	self_prio = sp.sched_priority;
	rc = pthread_create(&t, NULL, beat_thread, NULL);
	if (rc == EOK) {
		pthread_attr_init(&attr);
		pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
		pthread_attr_setschedpolicy(&attr, SCHED_RR);
		sp.sched_priority = STALL_PRIO;
		pthread_attr_setschedparam(&attr, &sp);
		rc = pthread_create(&t, &attr, sd_thread, NULL);
		if (rc == EOK)
			rc = pthread_create(&t, &attr, watch_thread, (void *)(intptr_t)self_prio);
		pthread_attr_destroy(&attr);
		if (rc == EOK)
			logmsg("stall: watching at priority %d: no CPU at priority %d for %d ms, a step standing %d ms, a "
			       "trail write %d ms; records in %s/" SD_DIR "/" SD_FILE,
			       STALL_PRIO, self_prio, CPU_MS, STEP_MS, TRAIL_MS, sd_mounts[0]);
	}
	if (rc != EOK)
		logmsg("stall: no watch thread: %s", strerror(rc));
}
