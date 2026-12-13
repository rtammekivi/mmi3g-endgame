#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define VC_SET_SOURCE 0x80080501
#define VC_GET_STATUS 0xc0080506
#define VC_UPDATE 0x80040507
#define VC_ENABLE 0x8008050b
#define LM_SHOW 0x800c0505
#define LM_GET_VERSION 0xc00c0506
#define LM_GET_DIMENSION 0xc00c050c

static void usage(void)
{
	printf("usage: vidctl vc status <vp>\n"
	       "       vidctl vc source <vp> <input>\n"
	       "       vidctl vc enable <vp> <0|1>\n"
	       "       vidctl vc update\n"
	       "       vidctl lm version\n"
	       "       vidctl lm dim <cid>\n"
	       "       vidctl lm show <display> [cid]...\n");
	exit(2);
}

static int call(const char *dev, int dcmd, void *data, int n)
{
	int fd = open(dev, O_RDWR);
	int rc;

	if (fd < 0) {
		printf("open %s: %s\n", dev, strerror(errno));
		return -1;
	}
	rc = devctl(fd, dcmd, data, n, NULL);
	close(fd);
	printf("devctl(%s, 0x%08x) = %d (%s)\n", dev, dcmd, rc, rc == EOK ? "ok" : strerror(rc));
	return rc == EOK ? 0 : -1;
}

int main(int argc, char **argv)
{
	const char *vc = "/dev/videoctrl";
	const char *lm = "/dev/layermanager";
	int32_t d[34];
	int i;

	if (argc < 3)
		usage();
	memset(d, 0, sizeof(d));
	if (!strcmp(argv[1], "vc")) {
		if (!strcmp(argv[2], "status") && argc == 4) {
			d[0] = atoi(argv[3]);
			if (call(vc, VC_GET_STATUS, d, 8) == 0)
				printf("vp %d status 0x%08x\n", d[0], d[1]);
		} else if (!strcmp(argv[2], "source") && argc == 5) {
			d[0] = atoi(argv[3]);
			d[1] = strtol(argv[4], NULL, 0);
			call(vc, VC_SET_SOURCE, d, 8);
		} else if (!strcmp(argv[2], "enable") && argc == 5) {
			d[0] = atoi(argv[3]);
			d[1] = atoi(argv[4]);
			call(vc, VC_ENABLE, d, 8);
		} else if (!strcmp(argv[2], "update") && argc == 3) {
			call(vc, VC_UPDATE, d, 4);
		} else {
			usage();
		}
	} else if (!strcmp(argv[1], "lm")) {
		if (!strcmp(argv[2], "version") && argc == 3) {
			if (call(lm, LM_GET_VERSION, d, 12) == 0)
				printf("version %d.%d.%d\n", d[0], d[1], d[2]);
		} else if (!strcmp(argv[2], "dim") && argc == 4) {
			d[0] = atoi(argv[3]);
			if (call(lm, LM_GET_DIMENSION, d, 12) == 0)
				printf("cid %d %dx%d\n", d[0], d[1], d[2]);
		} else if (!strcmp(argv[2], "show") && argc >= 4 && argc <= 35) {
			d[0] = atoi(argv[3]);
			d[1] = argc - 4;
			for (i = 4; i < argc; i++)
				d[i - 2] = atoi(argv[i]);
			call(lm, LM_SHOW, d, (d[1] ? d[1] + 2 : 3) * 4);
		} else {
			usage();
		}
	} else {
		usage();
	}
	return 0;
}
