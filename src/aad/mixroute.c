#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "iom.h"
#include "mixroute.h"

#define MIXER_DIR "/dev/io-media/graphs/mixer"

static const char *const inputs[] = { "TDM1_20", "TDM1_20_SAD", "TDM2_20", "TDM2_20_SAD", "TDM3_20" };

static struct {
	int fd;
	int handle;
	char graph[64];
	char out[48];
} m = { -1, -1, "", "" };

static int input_index(const char *in)
{
	unsigned i;

	if (!strncmp(in, "mixer:", 6))
		in += 6;
	if (!strncmp(in, "DSPIN_", 6))
		in += 6;
	if (isdigit((unsigned char)in[0]) && !in[1])
		return in[0] - '0' < 5 ? in[0] - '0' : -1;
	for (i = 0; i < sizeof(inputs) / sizeof(inputs[0]); i++)
		if (!strcmp(in, inputs[i]))
			return (int)i;
	return -1;
}

static void output_url(const char *out, char *buf, size_t n)
{
	if (!out || !*out)
		out = MIX_OUT_DEFAULT;
	if (!strncmp(out, "mixer:", 6))
		snprintf(buf, n, "%s", out);
	else if (!strncmp(out, "DSP", 3))
		snprintf(buf, n, "mixer:%s", out);
	else
		snprintf(buf, n, "mixer:DSPOUT_%s", out);
}

static int find_stock_graph(int idx, char *name, size_t n)
{
	DIR *d = opendir(MIXER_DIR);
	struct dirent *e;
	int found = 0;

	if (!d)
		return 0;
	while (!found && (e = readdir(d))) {
		const char *p = e->d_name;
		const char *us = strrchr(p, '_');

		if (!us || us == p || us[1] != '0' + idx || us[2])
			continue;
		while (p < us && isdigit((unsigned char)*p))
			p++;
		if (p != us)
			continue;
		snprintf(name, n, "%s", e->d_name);
		found = 1;
	}
	closedir(d);
	return found;
}

static int attach_play(mix_log_fn log)
{
	int rc;

	m.handle = iom_attach_output(m.fd, m.out);
	if (m.handle < 0) {
		log("mix: attach %s to %s: %s", m.out, m.graph, strerror(errno));
		return -1;
	}
	rc = iom_play(m.fd);
	log("mix: %s -> %s (handle %d), play: %s", m.graph, m.out, m.handle, rc < 0 ? strerror(errno) : "ok");
	return 0;
}

int mix_route(const char *in, const char *out, int own, mix_log_fn log)
{
	char path[128], url[48], name[48];
	int idx;

	if (m.fd >= 0)
		mix_unroute(log);
	idx = input_index(in);
	if (idx < 0) {
		log("mix: unknown input %s (0-4 or TDM1_20, TDM1_20_SAD, TDM2_20, TDM2_20_SAD, TDM3_20)", in);
		return -1;
	}
	output_url(out, m.out, sizeof(m.out));
	if (!own && find_stock_graph(idx, name, sizeof(name))) {
		snprintf(path, sizeof(path), "%s/%s", MIXER_DIR, name);
		m.fd = iom_create_graph("mixer", name, 3);
		if (m.fd >= 0) {
			snprintf(m.graph, sizeof(m.graph), "mixer/%s (DSPIN_%s)", name, inputs[idx]);
			if (attach_play(log) == 0)
				return 0;
			close(m.fd);
			m.fd = -1;
		} else {
			log("mix: open %s: %s", path, strerror(errno));
		}
	}
	snprintf(name, sizeof(name), "aad_%d", getpid());
	m.fd = iom_create_graph("mixer", name, 0);
	if (m.fd < 0) {
		log("mix: create mixer/%s: %s", name, strerror(errno));
		return -1;
	}
	snprintf(url, sizeof(url), "mixer:DSPIN_%s", inputs[idx]);
	snprintf(m.graph, sizeof(m.graph), "mixer/%s (%s)", name, url);
	if (iom_set(m.fd, IOM_DCMD_SET_URL, url, strlen(url) + 1) < 0) {
		log("mix: set url %s: %s", url, strerror(errno));
		close(m.fd);
		m.fd = -1;
		return -1;
	}
	if (attach_play(log) < 0) {
		close(m.fd);
		m.fd = -1;
		return -1;
	}
	return 0;
}

void mix_unroute(mix_log_fn log)
{
	int rc;

	if (m.fd < 0)
		return;
	iom_stop(m.fd);
	rc = iom_set(m.fd, IOM_DCMD_DETACH_OUTPUT, &m.handle, sizeof(m.handle));
	log("mix: detach %s from %s: %s", m.out, m.graph, rc < 0 ? strerror(errno) : "ok");
	close(m.fd);
	m.fd = -1;
}
