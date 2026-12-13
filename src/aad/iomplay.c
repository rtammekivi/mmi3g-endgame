#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "iom.h"

static void usage(void)
{
	printf("usage: iomplay [-t type] [-n name] [-o output]... [-s seconds] [-f flags] [-w auto|sx,sy,sw,sh,dx,dy,dw,dh] "
	       "[-q] url\n");
	exit(2);
}

static void hexdump(const char *label, const void *p, int n)
{
	const uint8_t *b = p;
	int i;

	printf("%s:", label);
	for (i = 0; i < n; i++)
		printf("%s%02x", i % 4 ? "" : " ", b[i]);
	printf("\n");
}

static void print_events(int fd)
{
	static uint32_t buf[1024];
	int n, off;

	while ((n = iom_read_events_nb(fd, buf, sizeof(buf))) > 7) {
		for (off = 0; off + 8 <= n;) {
			uint32_t *ev = (uint32_t *)((char *)buf + off);
			uint32_t size = ev[0];
			int len = size < 8 ? 8 : size;
			char label[32];

			if (off + len > n)
				len = n - off;
			snprintf(label, sizeof(label), "  event type %u size %u", ev[1], size);
			hexdump(label, ev + 2, len - 8 > 64 ? 64 : len - 8);
			off += (len + 7) & ~7;
		}
	}
	if (n < 0 && errno != EAGAIN)
		printf("  events: %s\n", strerror(errno));
}

static int parse_window(const char *s, int32_t *w)
{
	memset(w, 0, IOM_VIDEO_PROPERTIES_SIZE);
	if (!strcmp(s, "auto")) {
		w[0] = 1;
		return 0;
	}
	return sscanf(s, "%d,%d,%d,%d,%d,%d,%d,%d", &w[1], &w[2], &w[3], &w[4], &w[5], &w[6], &w[7], &w[8]) == 8 ? 0
														  : -1;
}

int main(int argc, char **argv)
{
	const char *type = "trackplayer";
	const char *outputs[8];
	int noutputs = 0;
	char name[32];
	int seconds = 10;
	int flags = 0;
	int quiet = 0;
	const char *window = NULL;
	int32_t win[IOM_VIDEO_PROPERTIES_SIZE / 4];
	const char *url = NULL;
	int fd, i, rc;
	int32_t lastvs[3] = { -1, -1, -1 };
	int lastvserr = -1;

	snprintf(name, sizeof(name), "aa_%d", getpid());
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-t") && i + 1 < argc)
			type = argv[++i];
		else if (!strcmp(argv[i], "-n") && i + 1 < argc)
			snprintf(name, sizeof(name), "%s", argv[++i]);
		else if (!strcmp(argv[i], "-o") && i + 1 < argc && noutputs < 8)
			outputs[noutputs++] = argv[++i];
		else if (!strcmp(argv[i], "-s") && i + 1 < argc)
			seconds = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-f") && i + 1 < argc)
			flags = strtol(argv[++i], NULL, 0);
		else if (!strcmp(argv[i], "-w") && i + 1 < argc)
			window = argv[++i];
		else if (!strcmp(argv[i], "-q"))
			quiet = 1;
		else if (argv[i][0] == '-')
			usage();
		else
			url = argv[i];
	}
	if (!url || (window && parse_window(window, win) < 0))
		usage();

	fd = iom_create_graph(type, name, flags);
	printf("create_graph(%s, %s, %d) = %d (%s)\n", type, name, flags, fd, fd < 0 ? strerror(errno) : "ok");
	fflush(NULL);
	if (fd < 0)
		return 1;

	for (i = 0; i < noutputs; i++) {
		rc = iom_attach_output(fd, outputs[i]);
		printf("attach_output(%s) = %d (%s)\n", outputs[i], rc, rc < 0 ? strerror(errno) : "ok");
	}

	rc = iom_attach_input(fd, url, 1);
	printf("attach_input(%s) = %d (%s)\n", url, rc, rc < 0 ? strerror(errno) : "ok");
	print_events(fd);
	fflush(NULL);
	if (rc < 0)
		goto out;

	if (window) {
		rc = iom_set(fd, IOM_DCMD_SET_VIDEO_PROPERTIES, win, IOM_VIDEO_PROPERTIES_SIZE);
		printf("set_video_properties(%s) = %d (%s)\n", window, rc, rc < 0 ? strerror(errno) : "ok");
	}

	rc = iom_play(fd);
	printf("play = %d (%s)\n", rc, rc < 0 ? strerror(errno) : "ok");
	fflush(NULL);

	for (i = 0; i < seconds * 2; i++) {
		uint8_t st[IOM_STATUS_SIZE], tm[IOM_TIME_SIZE];
		int32_t vs[3];
		char label[32];

		memset(st, 0, sizeof(st));
		memset(tm, 0, sizeof(tm));
		if (iom_get_status(fd, st) == 0 && iom_get_time(fd, tm) == 0) {
			if (!quiet || i % 2 == 0)
				printf("t=%d.%d state %d speed %d time %lld/%lld ms\n", i / 2, (i % 2) * 5,
				       *(int32_t *)(st + 8), *(int32_t *)(st + 12), *(long long *)(tm + 8),
				       *(long long *)(tm + 16));
		} else {
			printf("t=%d.%d status/time: %s\n", i / 2, (i % 2) * 5, strerror(errno));
		}
		memset(vs, 0, sizeof(vs));
		if (iom_get(fd, IOM_DCMD_GET_VIDEO_STATUS, vs, IOM_VIDEO_STATUS_SIZE) == 0) {
			if (memcmp(vs, lastvs, sizeof(vs))) {
				printf("  video status %dx%d aspect %d:%d\n", vs[0], vs[1], (int)(vs[2] & 0xffff),
				       (int)((uint32_t)vs[2] >> 16));
				memcpy(lastvs, vs, sizeof(vs));
				lastvserr = 0;
			}
		} else if (lastvserr != errno) {
			printf("  video status: %s\n", strerror(errno));
			lastvserr = errno;
		}
		if (i % 2 == 0) {
			uint8_t vi[IOM_VIDEO_INFO_SIZE];

			memset(vi, 0, sizeof(vi));
			snprintf(label, sizeof(label), "  video info");
			if (iom_get(fd, IOM_DCMD_GET_VIDEO_INFO, vi, sizeof(vi)) == 0) {
				if (!quiet || i == 0)
					hexdump(label, vi, 40);
			} else if (i == 0) {
				printf("%s: %s\n", label, strerror(errno));
			}
		}
		print_events(fd);
		fflush(NULL);
		delay(500);
	}

	{
		uint8_t er[IOM_ERROR_SIZE];

		memset(er, 0, sizeof(er));
		if (iom_get(fd, IOM_DCMD_GET_ERROR, er, sizeof(er)) == 0)
			hexdump("error info", er, sizeof(er));
		else
			printf("error info: %s\n", strerror(errno));
	}
	rc = iom_stop(fd);
	printf("stop = %d (%s)\n", rc, rc < 0 ? strerror(errno) : "ok");
out:
	close(fd);
	printf("closed\n");
	return 0;
}
