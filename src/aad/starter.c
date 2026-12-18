#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/neutrino.h>

#include "starter.h"

#define STARTER_DEV "/dev/starter/start"
#define PACKAGE_RUN 2

struct package_info {
	unsigned requested;
	unsigned state;
	char name[256];
	unsigned entry_action;
	char entry_arg[256];
	unsigned exit_action;
	char exit_arg[256];
};

#define DCMD_STARTER_PACKAGE_COUNT __DIOF(_DCMD_MISC, 4, int)
#define DCMD_STARTER_PACKAGE_INFO __DIOTF(_DCMD_MISC, 7, struct package_info)
#define DCMD_STARTER_WAIT_CHANGE __DIOF(_DCMD_MISC, 9, unsigned)

static unsigned long mono_ms(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return (unsigned long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

static int package_find(int fd, const char *package, struct package_info *info)
{
	int count = 0;
	int n;

	if (devctl(fd, DCMD_STARTER_PACKAGE_COUNT, &count, sizeof(count), NULL) != EOK)
		return -1;
	for (n = 0; n < count; n++) {
		memset(info, 0, sizeof(*info));
		info->requested = n;
		if (devctl(fd, DCMD_STARTER_PACKAGE_INFO, info, sizeof(*info), NULL) != EOK)
			return -1;
		info->name[sizeof(info->name) - 1] = 0;
		if (!strcmp(info->name, package))
			return n;
	}
	return -1;
}

long starter_await(const char *package, unsigned limit_ms)
{
	struct package_info info;
	unsigned long t0 = mono_ms();
	long ms = 0;
	int fd = open(STARTER_DEV, O_RDWR);
	int package_no;
	int n;

	if (fd < 0)
		return STARTER_NONE;
	package_no = package_find(fd, package, &info);
	if (package_no < 0) {
		close(fd);
		return STARTER_NONE;
	}
	while (info.state != PACKAGE_RUN) {
		unsigned changed;
		uint64_t ns;

		ms = (long)(mono_ms() - t0);
		if ((unsigned long)ms >= limit_ms) {
			ms = STARTER_LIMIT;
			break;
		}
		ns = (uint64_t)(limit_ms - ms) * 1000000;
		if (TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY, NULL, &ns, NULL) == -1) {
			ms = STARTER_NONE;
			break;
		}
		n = devctl(fd, DCMD_STARTER_WAIT_CHANGE, &changed, sizeof(changed), NULL);
		if (n != EOK) {
			ms = n == ETIMEDOUT ? STARTER_LIMIT : STARTER_NONE;
			break;
		}
		memset(&info, 0, sizeof(info));
		info.requested = package_no;
		if (devctl(fd, DCMD_STARTER_PACKAGE_INFO, &info, sizeof(info), NULL) != EOK) {
			ms = STARTER_NONE;
			break;
		}
		ms = (long)(mono_ms() - t0);
	}
	close(fd);
	return ms;
}
