#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "aa.h"
#include "gps.h"
#include "iom.h"
#include "usb.h"

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

#define TCP_NODELAY 0x01
#define HMI_PORT 37001
#define HTTP_PORT 37002
#define XFER_SIZE 16384
#define RECONNECT_MS 5000
#define RING_SIZE (512 * 1024)
#define GPS_RETRY_MS 10000
#define GPS_STALE_US 5000000

enum { CAR_POS = 1 << 0, CAR_SPEED = 1 << 1, CAR_RPM = 1 << 2, CAR_LIGHT = 1 << 3 };

static struct {
	pthread_mutex_t aa_lock;
	struct aa_session *aa;

	const char *tcp;
	int sock;

	pthread_mutex_t ring_lock;
	pthread_cond_t ring_cond;
	uint8_t *ring;
	uint32_t ring_head;
	uint8_t *config;
	uint32_t config_len;
	int http_clients;

	int hmi_fd;
	pthread_mutex_t hmi_lock;
	int shown;
	int autoshow;

	const char *gps_dev;
	int gps_open;
	uint64_t gps_fix_us;
	unsigned car_have;
	int driving;
	int speed_mms;
	int rpm;
	int light;

	const char *graph_type;
	const char *output;
	const char *url;
	int graph_fd;
	int dump_fd;
	int level;
	unsigned long video_bytes;
} g;

static uint64_t now_us(void *ctx)
{
	struct timespec ts;

	(void)ctx;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

void logmsg(const char *fmt, ...)
{
	char msg[300];
	va_list ap;
	uint64_t t = now_us(NULL);

	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	printf("%lu.%03lu %s\n", (unsigned long)(t / 1000000), (unsigned long)(t / 1000 % 1000), msg);
	fflush(NULL);
}

static void log_cb(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("aa: %s", msg);
}

static int entropy(void *ctx, uint8_t *buf, size_t len)
{
	static uint32_t x;
	struct timespec ts;
	int fd = open("/dev/random", O_RDONLY | O_NONBLOCK);
	size_t i;

	(void)ctx;
	if (fd >= 0) {
		ssize_t n = read(fd, buf, len);

		close(fd);
		if (n == (ssize_t)len)
			return 0;
	}
	for (i = 0; i < len; i++) {
		clock_gettime(CLOCK_MONOTONIC, &ts);
		x ^= (uint32_t)ts.tv_nsec + (uint32_t)(uintptr_t)&ts + i * 2654435761u;
		x = x * 1103515245u + 12345u;
		x ^= x >> 13;
		buf[i] ^= (uint8_t)(x >> 7);
	}
	return 0;
}

static int send_cb(void *ctx, const uint8_t *data, size_t len)
{
	size_t done = 0;

	(void)ctx;
	if (g.sock < 0)
		return usb_send(data, len);
	while (done < len) {
		ssize_t n = send(g.sock, data + done, len - done, 0);

		if (n <= 0) {
			logmsg("send failed: %s", strerror(errno));
			return -1;
		}
		done += n;
	}
	return (int)len;
}

static int recv_cb(uint8_t *buf, size_t len)
{
	ssize_t n;

	if (g.sock < 0)
		return usb_recv(buf, len);
	n = recv(g.sock, buf, len, 0);
	if (n <= 0)
		logmsg("connection %s", n ? strerror(errno) : "closed");
	return n > 0 ? (int)n : -1;
}

static int tcp_open(const char *hostport)
{
	struct sockaddr_in a;
	char host[64], *port;
	int one = 1;

	snprintf(host, sizeof(host), "%s", hostport);
	port = strrchr(host, ':');
	if (!port)
		return -1;
	*port++ = 0;
	g.sock = socket(AF_INET, SOCK_STREAM, 0);
	if (g.sock < 0)
		return -1;
	memset(&a, 0, sizeof(a));
	a.sin_len = sizeof(a);
	a.sin_family = AF_INET;
	a.sin_port = htons(atoi(port));
	a.sin_addr.s_addr = inet_addr(host);
	if (connect(g.sock, (struct sockaddr *)&a, sizeof(a)) < 0) {
		logmsg("connect %s: %s", hostport, strerror(errno));
		close(g.sock);
		g.sock = -1;
		return -1;
	}
	setsockopt(g.sock, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
	logmsg("connected to %s", hostport);
	return 0;
}

static void video_cb(void *ctx, const uint8_t *p, size_t n, uint64_t ts)
{
	(void)ctx;
	(void)ts;
	if (g.level && n > 7 && p[0] == 0 && p[1] == 0 && p[2] == 0 && p[3] == 1 && (p[4] & 0x1f) == 7 &&
	    p[7] > g.level)
		((uint8_t *)p)[7] = (uint8_t)g.level;
	if (!g.config && n < 1024 && n > 4 && p[0] == 0 && p[1] == 0 && p[2] == 0 && p[3] == 1 &&
	    (p[4] & 0x1f) == 7) {
		g.config = malloc(n);
		if (g.config) {
			memcpy(g.config, p, n);
			g.config_len = n;
			logmsg("video codec config, %u bytes", (unsigned)n);
		}
	}
	g.video_bytes += n;
	if (g.dump_fd >= 0)
		write(g.dump_fd, p, n);
	pthread_mutex_lock(&g.ring_lock);
	while (n) {
		uint32_t pos = g.ring_head % RING_SIZE, chunk = RING_SIZE - pos;

		if (chunk > n)
			chunk = n;
		memcpy(g.ring + pos, p, chunk);
		g.ring_head += chunk;
		p += chunk;
		n -= chunk;
	}
	pthread_cond_broadcast(&g.ring_cond);
	pthread_mutex_unlock(&g.ring_lock);
}

static void hmi_send(const char *line)
{
	pthread_mutex_lock(&g.hmi_lock);
	if (g.hmi_fd >= 0)
		send(g.hmi_fd, line, strlen(line), 0);
	pthread_mutex_unlock(&g.hmi_lock);
}

static void shown(int on)
{
	if (on == g.shown)
		return;
	g.shown = on;
	logmsg("display %s", on ? "android auto" : "stock");
	pthread_mutex_lock(&g.aa_lock);
	if (g.aa)
		aa_video_focus(g.aa, on);
	pthread_mutex_unlock(&g.aa_lock);
}

static void start_graph(void)
{
	int rc;

	if (g.graph_fd >= 0 || !g.graph_type)
		return;
	g.graph_fd = iom_create_graph(g.graph_type, "mmi3gaa", 0);
	logmsg("iom create %s: %d %s", g.graph_type, g.graph_fd, g.graph_fd < 0 ? strerror(errno) : "");
	if (g.graph_fd < 0)
		return;
	if (g.output) {
		rc = iom_attach_output(g.graph_fd, g.output);
		logmsg("iom output %s: %d %s", g.output, rc, rc < 0 ? strerror(errno) : "");
	}
	rc = iom_attach_input(g.graph_fd, g.url, 1);
	logmsg("iom attach %s: %d %s", g.url, rc, rc < 0 ? strerror(errno) : "");
	rc = iom_play(g.graph_fd);
	logmsg("iom play: %d %s", rc, rc < 0 ? strerror(errno) : "");
}

static void event_cb(void *ctx, const char *what, int value)
{
	(void)ctx;
	logmsg("event %s %d", what, value);
	if (!strcmp(what, "video_start"))
		start_graph();
}

static void *http_client(void *arg)
{
	static const char hdr[] = "HTTP/1.0 200 OK\r\nContent-Type: video/h264\r\nConnection: close\r\n\r\n";
	int fd = (int)(intptr_t)arg;
	char req[512];
	uint32_t tail;
	ssize_t n;

	n = recv(fd, req, sizeof(req) - 1, 0);
	if (n > 0) {
		req[n] = 0;
		logmsg("http request: %.60s", req);
	}
	if (send(fd, hdr, sizeof(hdr) - 1, 0) < 0)
		goto out;
	if (g.config && send(fd, g.config, g.config_len, 0) < 0)
		goto out;
	pthread_mutex_lock(&g.ring_lock);
	tail = g.ring_head;
	for (;;) {
		uint32_t pos, chunk;

		while (tail == g.ring_head)
			pthread_cond_wait(&g.ring_cond, &g.ring_lock);
		if (g.ring_head - tail > RING_SIZE) {
			logmsg("http client fell behind, skipping");
			tail = g.ring_head;
			continue;
		}
		pos = tail % RING_SIZE;
		chunk = (g.ring_head - tail < RING_SIZE - pos) ? g.ring_head - tail : RING_SIZE - pos;
		pthread_mutex_unlock(&g.ring_lock);
		n = send(fd, g.ring + pos, chunk, 0);
		pthread_mutex_lock(&g.ring_lock);
		if (n <= 0)
			break;
		tail += n;
	}
	pthread_mutex_unlock(&g.ring_lock);
out:
	logmsg("http client gone");
	close(fd);
	return NULL;
}

static void *http_server(void *arg)
{
	struct sockaddr_in a;
	int s, one = 1;

	(void)arg;
	s = socket(AF_INET, SOCK_STREAM, 0);
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&a, 0, sizeof(a));
	a.sin_len = sizeof(a);
	a.sin_family = AF_INET;
	a.sin_port = htons(HTTP_PORT);
	a.sin_addr.s_addr = inet_addr("127.0.0.1");
	if (s < 0 || bind(s, (struct sockaddr *)&a, sizeof(a)) < 0 || listen(s, 2) < 0) {
		logmsg("http server failed: %s", strerror(errno));
		return NULL;
	}
	logmsg("http server on 127.0.0.1:%d", HTTP_PORT);
	for (;;) {
		pthread_t t;
		int c = accept(s, NULL, NULL);

		if (c < 0) {
			delay(100);
			continue;
		}
		setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
		pthread_create(&t, NULL, http_client, (void *)(intptr_t)c);
	}
	return NULL;
}

static uint64_t wall_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_REALTIME, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static void set_location(struct aa_location *loc)
{
	if (!loc->time_ms)
		loc->time_ms = wall_ms();
	if (g.aa)
		aa_set_location(g.aa, loc);
}

static void *gps_thread(void *arg)
{
	static uint8_t rec[4096];
	struct gps gps;
	unsigned long fixes = 0;
	int fd, err = 0;

	(void)arg;
	for (;;) {
		fd = open(g.gps_dev, O_RDONLY);
		if (fd < 0) {
			if (errno != err)
				logmsg("gps: open %s: %s", g.gps_dev, strerror(errno));
			if (errno == EAGAIN)
				return NULL;
			err = errno;
			delay(GPS_RETRY_MS);
			continue;
		}
		logmsg("gps: reading %s", g.gps_dev);
		err = 0;
		memset(&gps, 0, sizeof(gps));
		g.gps_open = 1;
		for (;;) {
			ssize_t n = read(fd, rec, sizeof(rec));

			if (n < 0) {
				logmsg("gps: read: %s", strerror(errno));
				break;
			}
			if (gps_record(&gps, rec, n) != 1)
				continue;
			if (!fixes++ || !(fixes % 600))
				logmsg("gps: fix %ld %ld (1e-7 deg) acc %lu mm, %d sv, %lu fixes", (long)gps.loc.lat_e7,
				       (long)gps.loc.lon_e7, (unsigned long)gps.loc.accuracy_mm, gps.num_sv, fixes);
			pthread_mutex_lock(&g.aa_lock);
			g.gps_fix_us = now_us(NULL);
			g.car_have |= CAR_POS;
			set_location(&gps.loc);
			pthread_mutex_unlock(&g.aa_lock);
		}
		g.gps_open = 0;
		close(fd);
		delay(GPS_RETRY_MS);
	}
	return NULL;
}

static void hmi_pos(int lat, int lon)
{
	struct aa_location loc;

	if (!lat && !lon)
		return;
	if (g.gps_fix_us && now_us(NULL) - g.gps_fix_us < GPS_STALE_US)
		return;
	memset(&loc, 0, sizeof(loc));
	loc.lat_e7 = (int32_t)((int64_t)lat * 3600000000LL / 4294967296LL);
	loc.lon_e7 = (int32_t)((int64_t)lon * 3600000000LL / 4294967296LL);
	g.car_have |= CAR_POS;
	set_location(&loc);
}

static void car_line(const char *line)
{
	char key[8];
	long v[2] = { 0, 0 };
	const char *p = line;
	char *e;
	int i, n = 0;

	while (*p && *p != ' ' && n < (int)sizeof(key) - 1)
		key[n++] = *p++;
	key[n] = 0;
	for (i = 0; i < 2 && *p; i++) {
		v[i] = strtol(p, &e, 10);
		if (e == p)
			break;
		p = e;
	}
	pthread_mutex_lock(&g.aa_lock);
	if (!strcmp(key, "POS")) {
		hmi_pos((int)v[0], (int)v[1]);
	} else if (!strcmp(key, "DRIVE")) {
		g.driving = v[0] != 0;
		if (g.aa)
			aa_set_driving(g.aa, g.driving);
	} else if (!strcmp(key, "SPEED")) {
		g.speed_mms = (int)(v[0] * 2500 / 9);
		g.car_have |= CAR_SPEED;
		if (g.aa)
			aa_set_speed(g.aa, g.speed_mms);
	} else if (!strcmp(key, "RPM")) {
		g.rpm = (int)v[0];
		g.car_have |= CAR_RPM;
		if (g.aa)
			aa_set_rpm(g.aa, g.rpm);
	} else if (!strcmp(key, "LIGHT")) {
		g.light = v[0] != 0;
		g.car_have |= CAR_LIGHT;
		if (g.aa) {
			aa_set_headlight(g.aa, g.light ? 2 : 1);
			aa_set_night(g.aa, g.light);
		}
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void car_state(struct aa_session *aa)
{
	aa_set_night(aa, g.light);
	aa_set_driving(aa, g.driving);
	if (g.car_have & CAR_SPEED)
		aa_set_speed(aa, g.speed_mms);
	if (g.car_have & CAR_RPM)
		aa_set_rpm(aa, g.rpm);
	if (g.car_have & CAR_LIGHT)
		aa_set_headlight(aa, g.light ? 2 : 1);
}

static unsigned car_sensors(void)
{
	unsigned m = 0;

	if (g.gps_open || g.car_have & CAR_POS)
		m |= 1u << AA_SENSOR_LOCATION;
	if (g.car_have & CAR_SPEED)
		m |= 1u << AA_SENSOR_SPEED;
	if (g.car_have & CAR_RPM)
		m |= 1u << AA_SENSOR_RPM;
	if (g.car_have & CAR_LIGHT)
		m |= 1u << AA_SENSOR_LIGHT;
	return m;
}

static void hmi_key(char type, int code, int a, int b)
{
	pthread_mutex_lock(&g.aa_lock);
	if (!g.aa) {
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	if (type == 'T') {
		aa_send_rotary(g.aa, a == 0 ? (b ? b : 1) : -(b ? b : 1));
	} else if (type == 'P' || type == 'R') {
		int down = type == 'P', k = 0;

		switch (code) {
		case 17: k = AA_KEY_ENTER; break;
		case 15: k = AA_KEY_BACK; break;
		case 9: k = AA_KEY_HOME; break;
		case 10: k = AA_KEY_PHONE; break;
		case 11: k = AA_KEY_TOGGLE_PLAY; break;
		case 12: k = AA_KEY_MIC; break;
		case 13: k = AA_KEY_PREV; break;
		case 14: k = AA_KEY_NEXT; break;
		}
		if (k)
			aa_send_key(g.aa, k, down);
	}
	pthread_mutex_unlock(&g.aa_lock);
}

static void *hmi_thread(void *arg)
{
	(void)arg;
	for (;;) {
		struct sockaddr_in a;
		char line[64];
		int s, len = 0;

		s = socket(AF_INET, SOCK_STREAM, 0);
		memset(&a, 0, sizeof(a));
		a.sin_len = sizeof(a);
		a.sin_family = AF_INET;
		a.sin_port = htons(HMI_PORT);
		a.sin_addr.s_addr = inet_addr("127.0.0.1");
		if (s < 0 || connect(s, (struct sockaddr *)&a, sizeof(a)) < 0) {
			if (s >= 0)
				close(s);
			delay(2000);
			continue;
		}
		logmsg("connected to the HMI");
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = s;
		pthread_mutex_unlock(&g.hmi_lock);
		shown(0);
		pthread_mutex_lock(&g.aa_lock);
		if (g.aa)
			hmi_send("SESSION 1\n");
		pthread_mutex_unlock(&g.aa_lock);
		for (;;) {
			char ch;

			if (recv(s, &ch, 1, 0) != 1)
				break;
			if (ch != '\n') {
				if (len < (int)sizeof(line) - 1)
					line[len++] = ch;
				continue;
			}
			line[len] = 0;
			len = 0;
			if (line[0] == 'K' && line[1] == ' ') {
				char *p = line + 4, *e;
				int code = strtol(p, &e, 10), x = 0, y = 0;

				if (*e)
					x = strtol(e, &e, 10);
				if (*e)
					y = strtol(e, &e, 10);
				hmi_key(line[2], code, x, y);
			} else if (!strncmp(line, "SHOWN ", 6)) {
				shown(atoi(line + 6) != 0);
			} else {
				car_line(line);
			}
		}
		logmsg("HMI disconnected");
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = -1;
		pthread_mutex_unlock(&g.hmi_lock);
		close(s);
	}
	return NULL;
}

static void run_session(void)
{
	struct aa_config cfg = { "MMI 3G", "Audi MMI 3G High", 0, 140, 0, 0,
				   AA_FEAT_MEDIA_AUDIO | AA_FEAT_SPEECH_AUDIO | AA_FEAT_SYSTEM_AUDIO | AA_FEAT_MIC, 800, 480, 1 };
	struct aa_io io;

	memset(&io, 0, sizeof(io));
	io.send = send_cb;
	io.video = video_cb;
	io.event = event_cb;
	io.log = log_cb;
	io.now_us = now_us;
	io.entropy = entropy;

	pthread_mutex_lock(&g.aa_lock);
	cfg.sensors = car_sensors();
	logmsg("sensors 0x%x", cfg.sensors);
	g.aa = aa_new(&cfg, &io, aa_hu_cert, aa_hu_key);
	if (g.aa)
		car_state(g.aa);
	if (!g.aa || aa_start(g.aa) < 0) {
		logmsg("session init failed");
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	pthread_mutex_unlock(&g.aa_lock);

	for (;;) {
		uint8_t buf[XFER_SIZE];
		int n = recv_cb(buf, sizeof(buf));

		if (n < 0)
			break;
		pthread_mutex_lock(&g.aa_lock);
		if (n && aa_feed(g.aa, buf, n) < 0) {
			pthread_mutex_unlock(&g.aa_lock);
			logmsg("protocol error");
			break;
		}
		aa_tick(g.aa);
		if (!aa_running(g.aa)) {
			pthread_mutex_unlock(&g.aa_lock);
			break;
		}
		pthread_mutex_unlock(&g.aa_lock);
	}
	pthread_mutex_lock(&g.aa_lock);
	aa_free(g.aa);
	g.aa = NULL;
	pthread_mutex_unlock(&g.aa_lock);
	logmsg("session ended, video bytes %lu", g.video_bytes);
}

static int transport_open(void)
{
	if (g.tcp)
		return tcp_open(g.tcp);
	return usb_open();
}

static void transport_close(void)
{
	if (g.sock >= 0) {
		close(g.sock);
		g.sock = -1;
	} else if (!g.tcp) {
		usb_close();
	}
}

int main(int argc, char **argv)
{
	pthread_t t;
	int i, seconds = 0;
	uint64_t start;

	g.graph_type = "trackplayer";
	g.output = "mixer:DSPOUT_PCI1_RIPPER";
	g.url = "http://127.0.0.1:37002/aa.264";
	g.gps_dev = "/dev/flexgps";
	g.graph_fd = -1;
	g.dump_fd = -1;
	g.hmi_fd = -1;
	g.sock = -1;
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-t") && i + 1 < argc)
			g.graph_type = argv[++i];
		else if (!strcmp(argv[i], "-T"))
			g.graph_type = NULL;
		else if (!strcmp(argv[i], "-o") && i + 1 < argc)
			g.output = argv[++i];
		else if (!strcmp(argv[i], "-O"))
			g.output = NULL;
		else if (!strcmp(argv[i], "-u") && i + 1 < argc)
			g.url = argv[++i];
		else if (!strcmp(argv[i], "-d") && i + 1 < argc)
			g.dump_fd = open(argv[++i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (!strcmp(argv[i], "-s") && i + 1 < argc)
			seconds = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-l") && i + 1 < argc)
			g.level = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-c") && i + 1 < argc)
			g.tcp = argv[++i];
		else if (!strcmp(argv[i], "-v"))
			g.autoshow = 1;
		else if (!strcmp(argv[i], "-g") && i + 1 < argc)
			g.gps_dev = argv[++i];
		else if (!strcmp(argv[i], "-G"))
			g.gps_dev = NULL;
	}

	signal(SIGPIPE, SIG_IGN);
	pthread_mutex_init(&g.aa_lock, NULL);
	pthread_mutex_init(&g.ring_lock, NULL);
	pthread_cond_init(&g.ring_cond, NULL);
	pthread_mutex_init(&g.hmi_lock, NULL);
	g.ring = malloc(RING_SIZE);
	if (!g.ring)
		return 1;

	logmsg("aad starting: transport=%s graph=%s url=%s", g.tcp ? g.tcp : "usb",
	       g.graph_type ? g.graph_type : "-", g.url);
	pthread_create(&t, NULL, http_server, NULL);
	pthread_create(&t, NULL, hmi_thread, NULL);
	if (g.gps_dev)
		pthread_create(&t, NULL, gps_thread, NULL);
	if (!g.tcp && usb_start() < 0)
		return 1;

	start = now_us(NULL);
	for (;;) {
		if (seconds && now_us(NULL) - start > (uint64_t)seconds * 1000000)
			break;
		if (transport_open() < 0) {
			delay(g.tcp ? RECONNECT_MS : 200);
			continue;
		}
		hmi_send("SESSION 1\n");
		if (g.autoshow)
			hmi_send("SHOW\n");
		run_session();
		transport_close();
		hmi_send("SESSION 0\n");
		if (g.graph_fd >= 0) {
			iom_stop(g.graph_fd);
			close(g.graph_fd);
			g.graph_fd = -1;
		}
		shown(0);
		if (g.tcp)
			delay(RECONNECT_MS);
	}
	if (!g.tcp)
		usb_stop();
	logmsg("aad exit");
	return 0;
}
