#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "iom.h"

static void usage(void)
{
	printf("usage: iomplay [-t type] [-n name] [-o output]... [-s seconds] [-f flags] url\n");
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

int main(int argc, char **argv)
{
	const char *type = "nv_trackplayer";
	const char *outputs[8];
	int noutputs = 0;
	char name[32];
	int seconds = 10;
	int flags = 0;
	const char *url = NULL;
	int fd, i, rc;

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
		else if (argv[i][0] == '-')
			usage();
		else
			url = argv[i];
	}
	if (!url)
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
	fflush(NULL);
	if (rc < 0)
		goto out;

	rc = iom_play(fd);
	printf("play = %d (%s)\n", rc, rc < 0 ? strerror(errno) : "ok");
	fflush(NULL);

	for (i = 0; i < seconds * 2; i++) {
		uint8_t st[IOM_STATUS_SIZE], tm[IOM_TIME_SIZE];
		char label[32];

		memset(st, 0, sizeof(st));
		memset(tm, 0, sizeof(tm));
		snprintf(label, sizeof(label), "t=%d.%d status", i / 2, (i % 2) * 5);
		if (iom_get_status(fd, st) == 0)
			hexdump(label, st, sizeof(st));
		else
			printf("%s: error %s\n", label, strerror(errno));
		if (iom_get_time(fd, tm) == 0)
			hexdump("        time", tm, sizeof(tm));
		fflush(NULL);
		delay(500);
	}

	rc = iom_stop(fd);
	printf("stop = %d (%s)\n", rc, rc < 0 ? strerror(errno) : "ok");
out:
	close(fd);
	printf("closed\n");
	return 0;
}
