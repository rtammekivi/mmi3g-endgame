#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>

#include "avclock.h"
#include "nvts.h"

#define DSP_DEV 0x1000000a
#define POLL_US 5000
#define TASK_H264BP 16
#define TASK_STATE 0
#define TASK_IN_BUF 6
#define CHANNELS 32
#define CHAN_PUSH 4
#define SCAN_WORDS 0xfffff
#define REGS_FILE "/fs/tmpfs/aa_dspregs"
#define TRACE_FILE "/fs/tmpfs/aa_vtrace"
#define TRACE_MAX 3000
#define TIMER0_PRD 0x140004
#define TIMER0_CNT 0x140008

enum { ST_WAIT_DATA = 2, ST_GOT_DATA = 3, ST_WAIT_FRAME = 6, ST_GOT_FRAME = 7, ST_DECODE = 12, ST_DECODED = 13,
       ST_CORE = 14, ST_CORE_DONE = 15 };

struct codec_debug {
	uint32_t magic[2];
	uint32_t task[25][11];
	uint32_t pad[3];
	uint32_t heart_beat_period;
	uint32_t heart_beat;
	uint32_t pad2[3];
	uint32_t frames_dropped;
	uint32_t samples_played;
	uint32_t last_video_pts;
	uint32_t first_audio_pts;
	float clock_speed;
	uint32_t current_time;
};

struct sched_channel {
	uint8_t valid;
	uint8_t bits;
	uint16_t pad;
	uint32_t transfers;
	uint32_t errors;
	uint32_t avail_push;
	uint32_t avail_cache;
	uint32_t next_size;
	uint32_t push_put;
	uint32_t push_get;
	uint32_t cache_put;
	uint32_t cache_get;
	uint32_t extrn_put;
	uint32_t extrn_get;
};

struct sched_debug {
	uint32_t magic[2];
	uint32_t last_run;
	uint32_t transfers;
	uint32_t errors;
	uint32_t watchdogs;
	uint32_t pad[3];
	uint8_t active;
	uint8_t pad2[3];
	struct sched_channel ch[CHANNELS];
};

static struct codec_debug *dbg;
static struct sched_debug *sched;
static struct avclock *out;
static pthread_mutex_t meter_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t active_cond = PTHREAD_COND_INITIALIZER;
static int active;
static struct avmeter meter;
static int chan = -1;
static uint32_t prev_get[CHANNELS];
static uint32_t prev_in;
static int primed;
static int publish_total;
static volatile unsigned backlog;
static unsigned client;

void logmsg(const char *fmt, ...);

static uint32_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

static void invalidate(const volatile void *p, int n)
{
	const char *a = (const char *)p;
	int i;

	for (i = 0; i < n; i += 32)
		__asm__ __volatile__("ocbi @%0" : : "r"(a + i));
	__asm__ __volatile__("ocbi @%0" : : "r"(a + n - 1));
}

static int video_channel(uint32_t in_buf)
{
	uint32_t din = in_buf - prev_in, best = 0x200000;
	int i, n = 0, one = -1, moved = -1;

	for (i = 0; i < CHANNELS; i++) {
		const struct sched_channel *c = &sched->ch[i];
		uint32_t get = c->cache_get, d = get - prev_get[i];

		prev_get[i] = get;
		if (!c->valid || c->bits & CHAN_PUSH)
			continue;
		n++;
		one = i;
		if (primed && in_buf > prev_in && din >= 1024 && d >= din && d < best) {
			best = d;
			moved = i;
		}
	}
	prev_in = in_buf;
	primed = 1;
	if (n == 1)
		chan = one;
	else if (moved >= 0)
		chan = moved;
	else if (chan >= 0 && (!sched->ch[chan].valid || sched->ch[chan].bits & CHAN_PUSH))
		chan = -1;
	return chan;
}

static uint32_t reg(const volatile uint8_t *base, unsigned off)
{
	const volatile uint32_t *p = (const volatile uint32_t *)(base + off);

	invalidate(p, 4);
	return *p;
}

static void dump_regs(void)
{
	static const unsigned last[] = { 0x33ffff, 0x1fffff, 0x4ffff };
	static const struct { const char *name; unsigned off; } r[] = {
		{ "GBLCTL", 0x0 }, { "CECTL0", 0x8 }, { "SDCTL", 0x18 }, { "SDTIM", 0x1c }, { "SDEXT", 0x20 },
		{ "CCFG", 0x40000 }, { "MAR128", 0x48200 }, { "MAR129", 0x48204 }, { "T0CTL", 0x140000 },
		{ "T0PRD", TIMER0_PRD }, { "T1CTL", 0x180000 }, { "T1PRD", 0x180004 }, { "PERCFG", 0x33f000 },
		{ "DEVSTAT", 0x33f004 }, { "JTAGID", 0x33f008 },
	};
	static const volatile uint8_t *base;
	static unsigned size, beat0, ms0;
	struct nv_mem_param map;
	char line[200];
	unsigned i, prd, best = ~0u;
	int n = 0;

	for (i = 0; !base && i < sizeof(last) / sizeof(last[0]); i++) {
		memset(&map, 0, sizeof(map));
		map.handle = client;
		map.x = DSP_DEV;
		map.kind = 1;
		map.id = 49 + i;
		map.last = last[i];
		if (!NvTSAlloc(7, &map, sizeof(map)) && map.addr) {
			base = (const volatile uint8_t *)map.addr;
			size = last[i];
		}
	}
	if (!base) {
		logmsg("dspregs: the DSP register window is not mapped");
		return;
	}
	for (i = 0; i < sizeof(r) / sizeof(r[0]); i++) {
		if (r[i].off < size)
			n += snprintf(line + n, sizeof(line) - n, " %s %08x", r[i].name, (unsigned)reg(base, r[i].off));
		if (n > 120 || (n && i + 1 == sizeof(r) / sizeof(r[0]))) {
			logmsg("dspregs:%s", line);
			n = 0;
		}
	}
	prd = reg(base, TIMER0_PRD);
	for (i = 0; i < 16; i++) {
		uint32_t a = reg(base, TIMER0_CNT), b;

		nanospin_ns(200000);
		b = reg(base, TIMER0_CNT);
		b = b >= a ? b - a : b + prd - a;
		if (b < best)
			best = b;
	}
	logmsg("dspregs: timer 0 counts %u in 200 us, CPU clock about %u kHz", best, best * 40);
	invalidate(&dbg->heart_beat_period, 8);
	i = now_ms();
	if (ms0 && i != ms0)
		logmsg("dspregs: %u heart beats of %u ms in %u ms, DSP time runs at %u per mille of ours",
		       (unsigned)dbg->heart_beat - beat0, (unsigned)dbg->heart_beat_period, i - ms0,
		       (unsigned)((uint64_t)(dbg->heart_beat - beat0) * dbg->heart_beat_period * 1000 / (i - ms0)));
	beat0 = dbg->heart_beat;
	ms0 = i;
}

static void *poll_thread(void *arg)
{
	unsigned turns = 0, run_ms = 0, last_ms = 0, trace = 0, t_state = ~0u, t_dropped = 0, t_cache = 0, t_push = 0;
	int run = 0, armed = 0;

	(void)arg;
	pthread_mutex_lock(&meter_lock);
	for (;;) {
		uint32_t state, in_buf, cache = 0, push = 0, total;
		int c = -1;
		struct timespec ts;

		while (!active) {
			last_ms = 0;
			run = 0;
			primed = 0;
			pthread_cond_wait(&active_cond, &meter_lock);
		}
		pthread_mutex_unlock(&meter_lock);
		if (!(++turns % 200) && !access(REGS_FILE, F_OK)) {
			unlink(REGS_FILE);
			dump_regs();
		}
		if (!(turns % 200)) {
			int on = !access(TRACE_FILE, F_OK);

			if (on && !armed) {
				trace = TRACE_MAX;
				t_state = t_dropped = t_cache = t_push = ~0u;
			}
			armed = on;
		}
		invalidate(&dbg->frames_dropped, 6 * 4);
		invalidate(&dbg->task[TASK_H264BP][0], 11 * 4);
		state = dbg->task[TASK_H264BP][TASK_STATE];
		in_buf = dbg->task[TASK_H264BP][TASK_IN_BUF];
		if (sched) {
			invalidate(sched, sizeof(*sched));
			c = video_channel(in_buf);
			if (c >= 0) {
				cache = sched->ch[c].avail_cache;
				push = sched->ch[c].avail_push;
			}
		}
		total = in_buf + cache + push;
		out->seq++;
		out->current = (int32_t)dbg->current_time;
		out->last_video_pts = (int32_t)dbg->last_video_pts;
		out->dropped = dbg->frames_dropped;
		out->ms = now_ms();
		out->updates++;
		out->in_buf = publish_total ? total : in_buf;
		out->cache = cache;
		out->push = push;
		out->state = state;
		out->seq++;
		backlog = total;
		if (trace && armed && (state != t_state || out->dropped != t_dropped ||
				       ((state == ST_WAIT_DATA || state == ST_GOT_DATA) &&
					(!cache != !t_cache || !push != !t_push)))) {
			trace--;
			t_state = state;
			t_dropped = out->dropped;
			t_cache = cache;
			t_push = push;
			logmsg("dspt %u state %u in %u cache %u push %u dropped %u ch %d", out->ms, state, in_buf, cache, push,
			       out->dropped, c);
		}
		pthread_mutex_lock(&meter_lock);
		meter.samples++;
		if (last_ms && out->ms - last_ms > meter.gap)
			meter.gap = out->ms - last_ms;
		last_ms = out->ms;
		if (state == ST_WAIT_DATA || state == ST_GOT_DATA)
			meter.idle++;
		else if (state == ST_WAIT_FRAME)
			meter.blocked++;
		else if (state == ST_GOT_FRAME || (state >= ST_DECODE && state <= ST_CORE_DONE)) {
			meter.decode++;
			meter.core += state == ST_CORE;
			if (!run)
				run_ms = out->ms;
			run = 1;
			if (out->ms - run_ms > meter.longest)
				meter.longest = out->ms - run_ms;
		}
		if (state == ST_WAIT_DATA || state == ST_GOT_DATA || state == ST_WAIT_FRAME)
			run = 0;
		if (total > meter.max)
			meter.max = total;
		meter.sum_kb += total >> 10;
		meter.in_buf = in_buf;
		meter.cache = cache;
		meter.push = push;
		meter.state = state;
		meter.chan = c;
		meter.dropped = out->dropped;
		meter.last_video_pts = out->last_video_pts;
		if (!active)
			continue;
		clock_gettime(CLOCK_MONOTONIC, &ts);
		ts.tv_nsec += POLL_US * 1000L;
		if (ts.tv_nsec >= 1000000000L) {
			ts.tv_sec++;
			ts.tv_nsec -= 1000000000L;
		}
		pthread_cond_timedwait(&active_cond, &meter_lock, &ts);
	}
	return NULL;
}

void avclock_active(int on)
{
	pthread_mutex_lock(&meter_lock);
	active = on != 0;
	pthread_cond_signal(&active_cond);
	pthread_mutex_unlock(&meter_lock);
}

void avclock_meter(struct avmeter *m)
{
	pthread_mutex_lock(&meter_lock);
	*m = meter;
	meter.samples = meter.idle = meter.blocked = meter.decode = meter.max = meter.sum_kb = 0;
	meter.core = meter.longest = meter.gap = 0;
	pthread_mutex_unlock(&meter_lock);
}

unsigned avclock_backlog(void)
{
	return backlog;
}

void avclock_total(int on)
{
	publish_total = on;
}

static uint32_t *find(uint32_t *p, uint32_t a, uint32_t b)
{
	unsigned i;

	for (i = 0; i < SCAN_WORDS; i++, p++)
		if (p[0] == a && p[1] == b)
			return p;
	return NULL;
}

int avclock_start(void)
{
	struct { unsigned x0, client; } ca;
	struct { unsigned client, dev; } da;
	struct nv_mem_param map;
	int fd;
	pthread_condattr_t cattr;
	pthread_t t;

	memset(&ca, 0, sizeof(ca));
	if (NvTSAlloc(1, &ca, sizeof(ca)))
		return -1;
	client = ca.client;
	da.client = ca.client;
	da.dev = DSP_DEV;
	if (NvTSAlloc(2, &da, sizeof(da)))
		return -1;
	memset(&map, 0, sizeof(map));
	map.handle = ca.client;
	map.x = DSP_DEV;
	map.id = 48;
	map.last = 0x3fffff;
	if (NvTSAlloc(7, &map, sizeof(map)))
		return -1;
	dbg = (struct codec_debug *)find((uint32_t *)map.addr, 0x44535057, 0x41544348);
	if (!dbg)
		return -1;
	sched = (struct sched_debug *)find((uint32_t *)map.addr, 0x53434844, 0x4c524454);
	fd = shm_open(AVCLOCK_SHM, O_RDWR | O_CREAT, 0644);
	if (fd < 0 || ftruncate(fd, sizeof(*out)) < 0)
		return -1;
	out = mmap(NULL, sizeof(*out), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	close(fd);
	if (out == MAP_FAILED) {
		out = NULL;
		return -1;
	}
	memset(out, 0, sizeof(*out));
	pthread_condattr_init(&cattr);
	pthread_condattr_setclock(&cattr, CLOCK_MONOTONIC);
	pthread_cond_init(&active_cond, &cattr);
	pthread_condattr_destroy(&cattr);
	pthread_create(&t, NULL, poll_thread, NULL);
	logmsg("avclock: DSP debug area at %p, scheduler at %p, publishing %s", (void *)dbg, (void *)sched, AVCLOCK_SHM);
	return 0;
}
