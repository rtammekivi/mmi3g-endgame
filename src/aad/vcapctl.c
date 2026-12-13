#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>

#define CMD_UNIT 0
#define CMD_UNIT_RELEASE 1
#define CMD_SOURCES 2
#define CMD_ENABLE 3
#define CMD_DISABLE 4
#define CMD_SELECT 5
#define CMD_LAYER 7
#define CMD_LAYER_RELEASE 8

struct msg {
	int32_t hdr[4];
	int32_t cmd;
	int32_t arg[11];
};

struct reply {
	int32_t hdr[5];
	int32_t result;
	int32_t value;
};

static struct {
	int coid;
	int dev;
	int display;
	int layer;
	int source;
	int fmt;
	int rect[4];
	int size[2];
} c = { -1, 0, 3, 6, 1, 2, { 0, 0, 720, 576 }, { 720, 576 } };

static int send_cmd(const char *name, int cmd, const int32_t *args, int n)
{
	struct msg m;
	struct reply r;
	int rc;

	memset(&m, 0, sizeof(m));
	memset(&r, 0, sizeof(r));
	m.cmd = cmd;
	if (n)
		memcpy(m.arg, args, n * sizeof(int32_t));
	rc = MsgSend(c.coid, &m, sizeof(m), &r, sizeof(r));
	printf("%-14s cmd %d: MsgSend %d%s%s result %d value %d\n", name, cmd, rc, rc < 0 ? " " : "",
	       rc < 0 ? strerror(errno) : "", r.result, r.value);
	return rc < 0 ? -1 : r.result;
}

static int unit(void)
{
	int32_t a[1] = { c.dev };

	return send_cmd("unit acquire", CMD_UNIT, a, 1);
}

static int sources(void)
{
	return send_cmd("source count", CMD_SOURCES, NULL, 0);
}

static int layer(void)
{
	int32_t a[3] = { c.dev, c.display, c.layer };

	return send_cmd("layer acquire", CMD_LAYER, a, 3);
}

static int select_src(void)
{
	int32_t a[11] = { c.dev, c.source, c.fmt, 0, c.rect[0], c.rect[1], c.rect[2], c.rect[3], 0, c.size[0],
			  c.size[1] };

	return send_cmd("select", CMD_SELECT, a, 11);
}

static int enable(int on)
{
	int32_t a[1] = { c.dev };

	return send_cmd(on ? "enable" : "disable", on ? CMD_ENABLE : CMD_DISABLE, a, 1);
}

static int release(void)
{
	int32_t a[3] = { c.dev, c.display, c.layer };

	send_cmd("layer release", CMD_LAYER_RELEASE, a, 3);
	return send_cmd("unit release", CMD_UNIT_RELEASE, a, 1);
}

static void usage(void)
{
	printf("usage: vcapctl [-s source] [-f fmt] [-r x0,y0,x1,y1] [-z w,h] [-d display] [-l layer] <step>...\n"
	       "steps: all (unit sources layer select enable), unit, sources, layer, select, enable, disable, release\n"
	       "source 1 = DM642 (DSP video), 0 = ADV7180 (camera); fmt 1 = NTSC, 2 = PAL\n"
	       "defaults: -s 1 -f 2 -r 0,0,720,576 -z 720,576 -d 3 -l 6\n");
	exit(2);
}

int main(int argc, char **argv)
{
	int i, rc = 0;

	for (i = 1; i < argc && argv[i][0] == '-'; i++) {
		if (i + 1 >= argc)
			usage();
		if (!strcmp(argv[i], "-s"))
			c.source = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-f"))
			c.fmt = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-d"))
			c.display = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-l"))
			c.layer = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-r"))
			sscanf(argv[++i], "%d,%d,%d,%d", &c.rect[0], &c.rect[1], &c.rect[2], &c.rect[3]);
		else if (!strcmp(argv[i], "-z"))
			sscanf(argv[++i], "%d,%d", &c.size[0], &c.size[1]);
		else
			usage();
	}
	if (i >= argc)
		usage();
	c.coid = name_open("nMSDKIPC", 0);
	if (c.coid < 0) {
		printf("name_open nMSDKIPC: %s\n", strerror(errno));
		return 1;
	}
	for (; i < argc; i++) {
		if (!strcmp(argv[i], "all")) {
			rc |= unit() < 0;
			sources();
			rc |= layer() < 0;
			rc |= select_src() < 0;
			rc |= enable(1) < 0;
		} else if (!strcmp(argv[i], "unit")) {
			rc |= unit() < 0;
		} else if (!strcmp(argv[i], "sources")) {
			sources();
		} else if (!strcmp(argv[i], "layer")) {
			rc |= layer() < 0;
		} else if (!strcmp(argv[i], "select")) {
			rc |= select_src() < 0;
		} else if (!strcmp(argv[i], "enable")) {
			rc |= enable(1) < 0;
		} else if (!strcmp(argv[i], "disable")) {
			rc |= enable(0) < 0;
		} else if (!strcmp(argv[i], "release")) {
			rc |= release() < 0;
		} else {
			usage();
		}
	}
	name_close(c.coid);
	return rc;
}
