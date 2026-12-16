#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#ifdef __QNXNTO__
#include <devctl.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#endif

#include "adb.h"

#define TICKS 512
#define THREADS 1536

void pool_mix(struct pool *p, const void *data, size_t n)
{
	struct sha256 s;

	sha256_init(&s);
	sha256_update(&s, p->state, sizeof(p->state));
	sha256_update(&s, data, n);
	sha256_final(&s, p->state);
}

static void stamp(struct pool *p)
{
	struct timespec ts;

	clock_gettime(CLOCK_REALTIME, &ts);
	pool_mix(p, &ts, sizeof(ts));
#ifdef __QNXNTO__
	{
		uint64_t cycles = ClockCycles();

		pool_mix(p, &cycles, sizeof(cycles));
	}
#endif
}

static unsigned device(struct pool *p, const char *path)
{
	uint8_t b[32];
	int fd = open(path, O_RDONLY | O_NONBLOCK);
	ssize_t n;

	if (fd < 0)
		return 0;
	n = read(fd, b, sizeof(b));
	close(fd);
	if (n <= 0)
		return 0;
	pool_mix(p, b, n);
	memset(b, 0, sizeof(b));
	return n;
}

static unsigned threads(struct pool *p)
{
	unsigned n = 0;
#ifdef __QNXNTO__
	DIR *d = opendir("/proc");
	struct dirent *e;
	procfs_status st;
	char path[32];
	int fd, turns;

	if (!d)
		return 0;
	while ((e = readdir(d))) {
		if (!isdigit((unsigned char)e->d_name[0]))
			continue;
		snprintf(path, sizeof(path), "/proc/%d/as", atoi(e->d_name));
		fd = open(path, O_RDONLY);
		if (fd < 0)
			continue;
		memset(&st, 0, sizeof(st));
		st.tid = 1;
		for (turns = 0; turns < THREADS && devctl(fd, DCMD_PROC_TIDSTATUS, &st, sizeof(st), 0) == EOK; turns++) {
			pool_mix(p, &st, sizeof(st));
			st.tid++;
			n++;
		}
		close(fd);
	}
	closedir(d);
#else
	(void)p;
#endif
	return n;
}

void pool_seed(struct pool *p, char *sources, size_t cap)
{
	struct timespec tick = { 0, 1000000 };
	unsigned urandom, random, seen;
	pid_t pid[2];
	int i;

	pid[0] = getpid();
	pid[1] = getppid();
	pool_mix(p, pid, sizeof(pid));
	stamp(p);
	urandom = device(p, "/dev/urandom");
	random = device(p, "/dev/random");
	seen = threads(p);
	for (i = 0; i < TICKS; i++) {
		nanosleep(&tick, NULL);
		stamp(p);
	}
	snprintf(sources, cap,
		 "%u bytes of /dev/urandom, %u of /dev/random, the states of %u threads, the clocks at %d wake-ups",
		 urandom, random, seen, TICKS);
}

void pool_random(void *pool, uint8_t *out, size_t n)
{
	struct pool *p = pool;
	struct sha256 s;
	uint8_t b[32], tag;

	stamp(p);
	while (n) {
		size_t k = n < sizeof(b) ? n : sizeof(b);

		tag = 1;
		sha256_init(&s);
		sha256_update(&s, p->state, sizeof(p->state));
		sha256_update(&s, &p->count, sizeof(p->count));
		sha256_update(&s, &tag, 1);
		sha256_final(&s, b);
		p->count++;
		memcpy(out, b, k);
		out += k;
		n -= k;
	}
	tag = 2;
	pool_mix(p, &tag, 1);
	memset(b, 0, sizeof(b));
}
