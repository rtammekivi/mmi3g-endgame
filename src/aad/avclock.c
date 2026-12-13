#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>

#include "avclock.h"
#include "nvts.h"

#define DSP_DEV 0x1000000a
#define POLL_US 5000
#define TASK_H264BP 16
#define TASK_IN_BUF 6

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

static struct codec_debug *dbg;
static struct avclock *out;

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

static void *poll_thread(void *arg)
{
	(void)arg;
	for (;;) {
		invalidate(&dbg->frames_dropped, 6 * 4);
		invalidate(&dbg->task[TASK_H264BP][TASK_IN_BUF], 4);
		out->seq++;
		out->current = (int32_t)dbg->current_time;
		out->last_video_pts = (int32_t)dbg->last_video_pts;
		out->dropped = dbg->frames_dropped;
		out->ms = now_ms();
		out->updates++;
		out->in_buf = dbg->task[TASK_H264BP][TASK_IN_BUF];
		out->seq++;
		usleep(POLL_US);
	}
	return NULL;
}

int avclock_start(void)
{
	struct { unsigned x0, client; } ca;
	struct { unsigned client, dev; } da;
	struct nv_mem_param map;
	uint32_t *p;
	unsigned i;
	int fd;
	pthread_t t;

	memset(&ca, 0, sizeof(ca));
	if (NvTSAlloc(1, &ca, sizeof(ca)))
		return -1;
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
	p = (uint32_t *)map.addr;
	for (i = 0; i < 0xfffff; i++, p++)
		if (p[0] == 0x44535057 && p[1] == 0x41544348)
			break;
	if (i == 0xfffff)
		return -1;
	dbg = (struct codec_debug *)p;
	fd = shm_open(AVCLOCK_SHM, O_RDWR | O_CREAT, 0644);
	if (fd < 0 || ftruncate(fd, sizeof(*out)) < 0)
		return -1;
	out = mmap(NULL, sizeof(*out), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	close(fd);
	if (out == MAP_FAILED)
		return -1;
	memset(out, 0, sizeof(*out));
	pthread_create(&t, NULL, poll_thread, NULL);
	logmsg("avclock: DSP debug area at %p, publishing %s", (void *)dbg, AVCLOCK_SHM);
	return 0;
}
