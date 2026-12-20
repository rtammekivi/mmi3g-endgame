#include "pcm.h"
#include "mixroute.h"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

static int conns[8], nconn, hmi = -1, hmi_all;
static pthread_mutex_t hmi_lock = PTHREAD_MUTEX_INITIALIZER;

static void hmi_line(const char *fmt, int n)
{
	char b[32];

	snprintf(b, sizeof(b), fmt, n);
	printf("> %s", b);
	pthread_mutex_lock(&hmi_lock);
	if (hmi >= 0)
		send(hmi, b, strlen(b), 0);
	pthread_mutex_unlock(&hmi_lock);
}

static int ours(int n)
{
	int i;

	for (i = 0; i < nconn; i++)
		if (conns[i] == n)
			return 1;
	return 0;
}

static void *hmi_reader(void *arg)
{
	char line[96];
	int len = 0;
	char ch;

	(void)arg;
	while (recv(hmi, &ch, 1, 0) == 1) {
		int n = 0;

		if (ch != '\n') {
			if (len < (int)sizeof(line) - 1)
				line[len++] = ch;
			continue;
		}
		line[len] = 0;
		len = 0;
		if (strncmp(line, "AM ", 3)) {
			if (hmi_all)
				printf("< %s\n", line);
			continue;
		}
		printf("< %s\n", line);
		if (sscanf(line, "AM START %d", &n) == 1 && ours(n))
			hmi_line("AM F %d\n", n);
		else if ((sscanf(line, "AM STOP %d", &n) == 1 || sscanf(line, "AM PAUSE %d", &n) == 1 ||
			  sscanf(line, "AM ERROR %d", &n) == 1) &&
			 ours(n))
			hmi_line("AM D %d\n", n);
	}
	printf("HMI closed\n");
	return NULL;
}

static int hmi_open(void)
{
	struct sockaddr_in a;
	pthread_t t;

	hmi = socket(AF_INET, SOCK_STREAM, 0);
	memset(&a, 0, sizeof(a));
	a.sin_len = sizeof(a);
	a.sin_family = AF_INET;
	a.sin_port = htons(37001);
	a.sin_addr.s_addr = inet_addr("127.0.0.1");
	if (hmi < 0 || connect(hmi, (struct sockaddr *)&a, sizeof(a)) < 0) {
		printf("HMI connect failed (is aad still connected? touch /tmp/aad.hold; slay aad)\n");
		return -1;
	}
	pthread_create(&t, NULL, hmi_reader, NULL);
	return 0;
}

static snd_pcm_t *open_dev(const char *dev, int capture, int rate, int voices, int *frag)
{
	snd_pcm_channel_info_t info;
	snd_pcm_channel_params_t p;
	snd_pcm_channel_setup_t setup;
	snd_pcm_t *h;
	int card, device, rc, ch = capture ? SND_PCM_CHANNEL_CAPTURE : SND_PCM_CHANNEL_PLAYBACK;
	int mode = capture ? SND_PCM_OPEN_CAPTURE : SND_PCM_OPEN_PLAYBACK;

	if (sscanf(dev, "%d,%d", &card, &device) == 2)
		rc = snd_pcm_open(&h, card, device, mode);
	else
		rc = snd_pcm_open_name(&h, dev, mode);
	if (rc < 0) {
		printf("open %s: %s\n", dev, snd_strerror(rc));
		return NULL;
	}
	memset(&info, 0, sizeof(info));
	info.channel = ch;
	if (snd_pcm_plugin_info(h, &info) == 0)
		printf("%s: rates %d-%d voices %d-%d formats 0x%x frag %d-%d\n", dev, info.min_rate, info.max_rate,
		       info.min_voices, info.max_voices, info.formats, info.min_fragment_size, info.max_fragment_size);
	if (!capture)
		snd_pcm_plugin_set_disable(h, PLUGIN_DISABLE_MMAP);
	memset(&p, 0, sizeof(p));
	p.channel = ch;
	p.mode = SND_PCM_MODE_BLOCK;
	p.start_mode = capture ? SND_PCM_START_DATA : SND_PCM_START_FULL;
	p.stop_mode = SND_PCM_STOP_STOP;
	p.format.interleave = 1;
	p.format.format = SND_PCM_SFMT_S16_LE;
	p.format.rate = rate;
	p.format.voices = voices;
	p.buf.block.frag_size = *frag;
	p.buf.block.frags_min = 1;
	p.buf.block.frags_max = getenv("AA_FRAGS") ? atoi(getenv("AA_FRAGS")) : 1;
	p.format.special = getenv("AA_SPECIAL") ? strtol(getenv("AA_SPECIAL"), NULL, 0) : 0x201;
	rc = snd_pcm_plugin_params(h, &p);
	if (rc < 0) {
		printf("params %d Hz %d ch frag %d: %s (why %u)\n", rate, voices, *frag, snd_strerror(rc), p.why_failed);
		snd_pcm_close(h);
		return NULL;
	}
	memset(&setup, 0, sizeof(setup));
	setup.channel = ch;
	if (snd_pcm_plugin_setup(h, &setup) == 0 && setup.buf.block.frag_size > 0)
		*frag = setup.buf.block.frag_size;
	printf("setup rate %d voices %d frag %d\n", setup.format.rate, setup.format.voices, *frag);
	snd_pcm_plugin_prepare(h, ch);
	if (capture)
		snd_pcm_capture_go(h);
	return h;
}

static void plog(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	printf("\n");
	fflush(stdout);
}

static double now(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

static void usage(void)
{
	printf("aaudio [-c conn]... [-w ms] [-f frag] play <dev> <rate> <voices> <seconds> [file.raw]\n"
	       "aaudio [-c conn]... [-w ms] [-f frag] rec <dev> <rate> <voices> <seconds> <file.raw>\n"
	       "<dev> is card,device (0,0 ent3, 0,1 navi, 0,5 tones1, 1,0 mic) or a name; play without a file\n"
	       "is a 440 Hz tone. -c requests the audio management connection through the HMI (aad must not be\n"
	       "connected: touch /tmp/aad.hold; slay aad), -w waits after the request (default 1000 ms).\n"
	       "-m <in> routes the DSP mixer input (0-4: TDM1_20 TDM1_20_SAD TDM2_20 TDM2_20_SAD TDM3_20) to -M <out>\n"
	       "(default TDM1_51_SAD) while playing, through the HMI's mixer graph for that input (-O: a new graph).\n"
	       "play none 0 0 <seconds> plays nothing: holds the connections and the route for <seconds>.\n"
	       "aaudio hmi <seconds> <line>... sends control lines to the HMI (e.g. 'AM R 117') and prints the lines it sends\n");
}

int main(int argc, char **argv)
{
	int i = 1, wait_ms = 1000, frag = 0, capture, rate, voices, fd = -1, n;
	double secs, end, t0;
	unsigned long bytes = 0;
	unsigned long peak[8];
	snd_pcm_t *h;
	short *buf;
	const char *dev, *mix_in = NULL, *mix_out = NULL;
	int mix_own = 0;

	while (i < argc && argv[i][0] == '-') {
		if (!strcmp(argv[i], "-c") && i + 1 < argc && nconn < 8)
			conns[nconn++] = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-w") && i + 1 < argc)
			wait_ms = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-f") && i + 1 < argc)
			frag = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-m") && i + 1 < argc)
			mix_in = argv[++i];
		else if (!strcmp(argv[i], "-M") && i + 1 < argc)
			mix_out = argv[++i];
		else if (!strcmp(argv[i], "-O"))
			mix_own = 1;
		i++;
	}
	if (argc - i >= 3 && !strcmp(argv[i], "hmi")) {
		hmi_all = 1;
		setvbuf(stdout, NULL, _IOLBF, 0);
		if (hmi_open() < 0)
			return 1;
		for (n = i + 2; n < argc; n++) {
			printf("> %s\n", argv[n]);
			pthread_mutex_lock(&hmi_lock);
			send(hmi, argv[n], strlen(argv[n]), 0);
			send(hmi, "\n", 1, 0);
			pthread_mutex_unlock(&hmi_lock);
		}
		delay(atoi(argv[i + 1]) * 1000);
		return 0;
	}
	if (argc - i < 5) {
		usage();
		return 1;
	}
	capture = !strcmp(argv[i], "rec");
	dev = argv[i + 1];
	rate = atoi(argv[i + 2]);
	voices = atoi(argv[i + 3]);
	secs = atof(argv[i + 4]);
	if (argc - i > 5) {
		fd = capture ? open(argv[i + 5], O_WRONLY | O_CREAT | O_TRUNC, 0644) : open(argv[i + 5], O_RDONLY);
		if (fd < 0) {
			printf("cannot open %s\n", argv[i + 5]);
			return 1;
		}
	} else if (capture) {
		usage();
		return 1;
	}
	if (nconn) {
		if (hmi_open() < 0)
			return 1;
		for (n = 0; n < nconn; n++)
			hmi_line("AM R %d\n", conns[n]);
		delay(wait_ms);
	}
	if (!frag)
		frag = capture ? 128 * voices * 2 : voices > 1 ? 4096 : 2048;
	if (!strcmp(dev, "none")) {
		if (mix_in)
			mix_route(mix_in, mix_out, mix_own, plog);
		delay((unsigned)(secs * 1000));
		if (mix_in)
			mix_unroute(plog);
		goto out;
	}
	h = open_dev(dev, capture, rate, voices, &frag);
	if (!h)
		goto out;
	if (mix_in)
		mix_route(mix_in, mix_out, mix_own, plog);
	buf = malloc(frag);
	memset(peak, 0, sizeof(peak));
	t0 = now();
	end = t0 + secs;
	{
		double w = 2 * 3.14159265358979 * 440 / rate, c;
		double s1 = 0, s2 = 0, k2;
		int first = 1;

		c = 1 - w * w / 2 + w * w * w * w / 24 - w * w * w * w * w * w / 720;
		k2 = 2 * c;
		while (now() < end) {
			int frames = frag / (2 * voices), f, v;

			if (capture) {
				n = snd_pcm_plugin_read(h, buf, frag);
				if (n <= 0) {
					snd_pcm_channel_status_t st;

					memset(&st, 0, sizeof(st));
					st.channel = SND_PCM_CHANNEL_CAPTURE;
					snd_pcm_plugin_status(h, &st);
					printf("read %d status %d\n", n, st.status);
					snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_CAPTURE);
					snd_pcm_capture_go(h);
					delay(20);
					continue;
				}
				for (f = 0; f < n / (2 * voices); f++)
					for (v = 0; v < voices && v < 8; v++) {
						long x = buf[f * voices + v];

						if (x < 0)
							x = -x;
						if ((unsigned long)x > peak[v])
							peak[v] = x;
					}
				write(fd, buf, n);
				bytes += n;
				continue;
			}
			if (fd >= 0) {
				n = read(fd, buf, frag);
				if (n <= 0)
					break;
				if (n < frag)
					memset((char *)buf + n, 0, frag - n);
			} else {
				for (f = 0; f < frames; f++) {
					double y;

					if (first) {
						s2 = 0;
						s1 = w - w * w * w / 6;
						first = 0;
						y = s1;
					} else {
						y = k2 * s1 - s2;
						s2 = s1;
						s1 = y;
					}
					for (v = 0; v < voices; v++)
						buf[f * voices + v] = (short)(y * 6000);
				}
			}
			n = snd_pcm_plugin_write(h, buf, frag);
			if (n < frag) {
				snd_pcm_channel_status_t st;

				memset(&st, 0, sizeof(st));
				st.channel = SND_PCM_CHANNEL_PLAYBACK;
				snd_pcm_plugin_status(h, &st);
				printf("write %d status %d at %.2f s\n", n, st.status, now() - t0);
				snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_PLAYBACK);
			}
			bytes += frag;
		}
	}
	if (!capture)
		snd_pcm_plugin_playback_drain(h);
	snd_pcm_close(h);
	if (mix_in)
		mix_unroute(plog);
	printf("%s %lu bytes in %.2f s (%.0f bytes/s)\n", capture ? "recorded" : "played", bytes, now() - t0,
	       bytes / (now() - t0));
	if (capture)
		for (n = 0; n < voices && n < 8; n++)
			printf("channel %d (index %d) peak %lu\n", n + 1, n, peak[n]);
out:
	for (n = 0; n < nconn; n++)
		hmi_line("AM X %d\n", conns[n]);
	delay(500);
	return 0;
}
