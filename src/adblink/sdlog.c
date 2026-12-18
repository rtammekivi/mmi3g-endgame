#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "adb.h"

#define SD_DIR "aalog"
#define SD_FILE "adblink.log"
#define SD_OLD "adblink.old"
#define SD_MAX (1024 * 1024)
#define PEND 16384
#define TICK_MS 1000

static const char *const sd_mounts[] = { "/mnt/sdcard10t12", "/mnt/sdcard20t12", "/mnt/sdcard10t11",
					 "/mnt/sdcard20t11", "/mnt/sdcard10t6",	 "/mnt/sdcard20t6" };
static pthread_mutex_t pend_lock = PTHREAD_MUTEX_INITIALIZER;
static char pend[PEND], out[PEND + 64];
static unsigned npend, lost;
static void (*tick)(void);

void sdlog_add(const char *line, int n)
{
	pthread_mutex_lock(&pend_lock);
	if (n > 0 && npend + n <= PEND) {
		memcpy(pend + npend, line, n);
		npend += n;
	} else
		lost++;
	pthread_mutex_unlock(&pend_lock);
}

static void append(const char *p, unsigned n)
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
		if (lseek(fd, 0, SEEK_END) + (off_t)n > SD_MAX) {
			close(fd);
			snprintf(old, sizeof(old), "%s/" SD_OLD, dir);
			unlink(old);
			rename(file, old);
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
				return;
		}
		write(fd, p, n);
		fsync(fd);
		close(fd);
		return;
	}
}

static void *tick_thread(void *arg)
{
	(void)arg;
	for (;;) {
		delay(TICK_MS);
		tick();
	}
	return NULL;
}

static void *sdlog_thread(void *arg)
{
	unsigned n, gone;

	(void)arg;
	for (;;) {
		delay(TICK_MS);
		pthread_mutex_lock(&pend_lock);
		n = npend;
		gone = lost;
		memcpy(out, pend, n);
		npend = 0;
		lost = 0;
		pthread_mutex_unlock(&pend_lock);
		if (gone)
			n += snprintf(out + n, sizeof(out) - n, "%u lines not copied to the SD card\n", gone);
		if (n)
			append(out, n);
	}
	return NULL;
}

void sdlog_start(void (*fn)(void))
{
	pthread_t t;

	tick = fn;
	if (tick)
		pthread_create(&t, NULL, tick_thread, NULL);
	pthread_create(&t, NULL, sdlog_thread, NULL);
}
