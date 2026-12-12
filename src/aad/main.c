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
#include <sys/usbdi.h>
#include <time.h>
#include <unistd.h>

#include "aa.h"
#include "iom.h"

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

#define GOOGLE_VID 0x18d1
#define TCP_NODELAY 0x01
#define HMI_PORT 37001
#define HTTP_PORT 37002
#define XFER_SIZE 16384
#define RING_SIZE (512 * 1024)

static struct {
	pthread_mutex_t aa_lock;
	struct aa_session *aa;

	struct usbd_connection *conn;
	struct usbd_device *dev;
	struct usbd_pipe *in, *out;
	struct usbd_urb *urb_in, *urb_out;
	uint8_t *buf_in, *buf_out;
	pthread_mutex_t usb_lock;
	pthread_cond_t usb_cond;
	volatile int in_done, out_done;
	volatile int accessory_ready;
	volatile int switched;
	usbd_device_instance_t acc_inst;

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

	const char *graph_type;
	const char *url;
	int graph_fd;
	int dump_fd;
	unsigned long video_bytes;
} g;

static const char *aoa_strings[] = {
	"Android", "Android Auto", "Android Auto", "2.0.1", "https://github.com", "mmi3g-aa",
};

static uint64_t now_us(void *ctx)
{
	struct timespec ts;

	(void)ctx;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static void logmsg(const char *fmt, ...)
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

static void urb_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	(void)pipe;
	pthread_mutex_lock(&g.usb_lock);
	if (handle == &g.in_done)
		g.in_done = 1;
	else
		g.out_done = 1;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
	(void)urb;
}

static int urb_wait(struct usbd_urb *urb, volatile int *flag, uint32_t *len, int timeout_ms)
{
	uint32_t status = 0;
	int waited = 0, rc;

	for (;;) {
		struct timespec ts;

		pthread_mutex_lock(&g.usb_lock);
		if (!*flag) {
			clock_gettime(CLOCK_REALTIME, &ts);
			ts.tv_nsec += 50 * 1000000;
			if (ts.tv_nsec >= 1000000000) {
				ts.tv_sec++;
				ts.tv_nsec -= 1000000000;
			}
			pthread_cond_timedwait(&g.usb_cond, &g.usb_lock, &ts);
		}
		pthread_mutex_unlock(&g.usb_lock);
		rc = usbd_urb_status(urb, &status, len);
		if (rc != EBUSY)
			break;
		waited += 50;
		if (timeout_ms && waited >= timeout_ms)
			return EBUSY;
	}
	if (rc != EOK)
		return rc;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static int send_cb(void *ctx, const uint8_t *data, size_t len)
{
	size_t done = 0;

	(void)ctx;
	while (done < len) {
		uint32_t n = len - done > XFER_SIZE * 2 ? XFER_SIZE * 2 : len - done, got = 0;
		int rc;

		memcpy(g.buf_out, data + done, n);
		g.out_done = 0;
		rc = usbd_setup_bulk(g.urb_out, URB_DIR_OUT, g.buf_out, n);
		if (rc == EOK)
			rc = usbd_io(g.urb_out, g.out, urb_cb, (void *)&g.out_done, 0);
		if (rc == EOK)
			rc = urb_wait(g.urb_out, &g.out_done, &got, 3000);
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			return -1;
		}
		done += n;
	}
	return (int)len;
}

static void video_cb(void *ctx, const uint8_t *p, size_t n, uint64_t ts)
{
	(void)ctx;
	(void)ts;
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

static void show(int on)
{
	if (on == g.shown)
		return;
	g.shown = on;
	logmsg("display %s", on ? "android auto" : "stock");
	hmi_send(on ? "CTX 6\n" : "RESTORE\n");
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

static void hmi_key(char type, int code, int a, int b)
{
	pthread_mutex_lock(&g.aa_lock);
	if (!g.aa) {
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	if (type == 'T' && code != 16 && code != 20) {
		if (g.shown)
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
		if (k && g.shown)
			aa_send_key(g.aa, k, down);
	}
	pthread_mutex_unlock(&g.aa_lock);
	if (type == 'P' && code == 5)
		show(!g.shown);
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
		logmsg("connected to hmi plug-in");
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = s;
		pthread_mutex_unlock(&g.hmi_lock);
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
			}
		}
		logmsg("hmi plug-in disconnected");
		pthread_mutex_lock(&g.hmi_lock);
		g.hmi_fd = -1;
		pthread_mutex_unlock(&g.hmi_lock);
		close(s);
	}
	return NULL;
}

static int control(struct usbd_device *dev, uint32_t dir, uint8_t req, uint8_t rtype, uint16_t index,
		   void *data, uint32_t len)
{
	struct usbd_desc_node *node;
	struct usbd_pipe *pipe = NULL;
	struct usbd_urb *urb = usbd_alloc_urb(NULL);
	uint8_t *buf = usbd_alloc(256);
	usbd_descriptors_t *dd = usbd_parse_descriptors(dev, NULL, USB_DESC_DEVICE, 0, &node);
	uint32_t got = 0, status = 0;
	int rc, tries;

	if (!urb || !buf || !dd || usbd_open_pipe(dev, dd, &pipe) != EOK) {
		rc = -1;
		goto out;
	}
	if (len)
		memcpy(buf, data, len);
	rc = usbd_setup_vendor(urb, dir, req, rtype, 0, index, buf, len);
	if (rc == EOK)
		rc = usbd_io(urb, pipe, NULL, NULL, 0);
	for (tries = 0; rc == EOK && tries < 50; tries++) {
		rc = usbd_urb_status(urb, &status, &got);
		if (rc != EBUSY)
			break;
		rc = EOK;
		delay(20);
	}
	if (rc == EOK && (status & USBD_URB_STATUS_MASK) != USBD_STATUS_CMP)
		rc = -1;
	if (rc == EOK && (dir & URB_DIR_IN))
		memcpy(data, buf, got < len ? got : len);
out:
	if (pipe)
		usbd_close_pipe(pipe);
	if (buf)
		usbd_free(buf);
	if (urb)
		usbd_free_urb(urb);
	return rc;
}

static void aoa_switch(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	struct usbd_device *dev = NULL;
	uint8_t ver[2] = { 0, 0 };
	int i, rc;

	if (usbd_attach(c, inst, 0, &dev) != EOK)
		return;
	rc = control(dev, URB_DIR_IN | URB_SHORT_XFER_OK, 51, 0xc0, 0, ver, 2);
	if (rc == EOK && (ver[0] | ver[1] << 8)) {
		logmsg("device %04x:%04x speaks AOA %d, switching", inst->ident.vendor, inst->ident.device,
		       ver[0] | ver[1] << 8);
		for (i = 0; i < 6; i++)
			control(dev, URB_DIR_OUT, 52, 0x40, i, (void *)aoa_strings[i], strlen(aoa_strings[i]) + 1);
		control(dev, URB_DIR_OUT, 53, 0x40, 0, NULL, 0);
		g.switched = 1;
	}
	usbd_detach(dev);
}

static void insertion(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	logmsg("usb insert %04x:%04x class %x", inst->ident.vendor, inst->ident.device, inst->ident.dclass);
	if (inst->ident.vendor == GOOGLE_VID && (inst->ident.device & 0xfff0) == 0x2d00) {
		g.acc_inst = *inst;
		g.accessory_ready = 1;
		return;
	}
	if (inst->ident.dclass != 9 && inst->ident.vendor != 0x05ac && inst->ident.vendor != 0x0b95)
		aoa_switch(c, inst);
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb remove %04x:%04x", inst->ident.vendor, inst->ident.device);
	if (inst->ident.vendor == GOOGLE_VID && (inst->ident.device & 0xfff0) == 0x2d00)
		g.accessory_ready = -1;
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

static int open_accessory(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i, rc;

	rc = usbd_attach(g.conn, &g.acc_inst, 0, &g.dev);
	if (rc != EOK) {
		logmsg("accessory attach failed: %d %s", rc, strerror(rc));
		return -1;
	}
	if (!usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(g.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node) ||
	    !usbd_parse_descriptors(g.dev, cfg_node, USB_DESC_INTERFACE, 0, &if_node)) {
		logmsg("accessory descriptors missing");
		return -1;
	}
	for (i = 0; i < 4; i++) {
		struct usbd_pipe **pp;

		d = usbd_parse_descriptors(g.dev, if_node, USB_DESC_ENDPOINT, i, &ep_node);
		if (!d)
			break;
		if ((d->endpoint.bmAttributes & 3) != 2)
			continue;
		pp = (d->endpoint.bEndpointAddress & 0x80) ? &g.in : &g.out;
		rc = usbd_open_pipe(g.dev, d, pp);
		logmsg("endpoint %02x open: %d", d->endpoint.bEndpointAddress, rc);
	}
	if (!g.in || !g.out)
		return -1;
	g.urb_in = usbd_alloc_urb(NULL);
	g.urb_out = usbd_alloc_urb(NULL);
	g.buf_in = usbd_alloc(XFER_SIZE);
	g.buf_out = usbd_alloc(XFER_SIZE * 2);
	return g.urb_in && g.urb_out && g.buf_in && g.buf_out ? 0 : -1;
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
	g.aa = aa_new(&cfg, &io, aa_hu_cert, aa_hu_key);
	if (!g.aa || aa_start(g.aa) < 0) {
		logmsg("session init failed");
		pthread_mutex_unlock(&g.aa_lock);
		return;
	}
	pthread_mutex_unlock(&g.aa_lock);

	while (g.accessory_ready > 0) {
		uint32_t got = 0;
		int rc;

		g.in_done = 0;
		rc = usbd_setup_bulk(g.urb_in, URB_DIR_IN | URB_SHORT_XFER_OK, g.buf_in, XFER_SIZE);
		if (rc == EOK)
			rc = usbd_io(g.urb_in, g.in, urb_cb, (void *)&g.in_done, 0);
		if (rc == EOK)
			rc = urb_wait(g.urb_in, &g.in_done, &got, 0);
		if (rc != EOK) {
			logmsg("bulk in failed: %d", rc);
			break;
		}
		pthread_mutex_lock(&g.aa_lock);
		if (got && aa_feed(g.aa, g.buf_in, got) < 0) {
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

int main(int argc, char **argv)
{
	usbd_device_ident_t ident = {
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
	};
	usbd_funcs_t funcs = { _USBDI_NFUNCS, insertion, removal, event };
	usbd_connect_parm_t parm;
	pthread_t t;
	int i, rc, seconds = 0;
	uint64_t start;

	g.graph_type = "nv_trackplayer";
	g.url = "http://127.0.0.1:37002/aa.264";
	g.graph_fd = -1;
	g.dump_fd = -1;
	g.hmi_fd = -1;
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-t") && i + 1 < argc)
			g.graph_type = argv[++i];
		else if (!strcmp(argv[i], "-T"))
			g.graph_type = NULL;
		else if (!strcmp(argv[i], "-u") && i + 1 < argc)
			g.url = argv[++i];
		else if (!strcmp(argv[i], "-d") && i + 1 < argc)
			g.dump_fd = open(argv[++i], O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (!strcmp(argv[i], "-s") && i + 1 < argc)
			seconds = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-v"))
			g.shown = -1;
	}

	signal(SIGPIPE, SIG_IGN);
	pthread_mutex_init(&g.aa_lock, NULL);
	pthread_mutex_init(&g.usb_lock, NULL);
	pthread_cond_init(&g.usb_cond, NULL);
	pthread_mutex_init(&g.ring_lock, NULL);
	pthread_cond_init(&g.ring_cond, NULL);
	pthread_mutex_init(&g.hmi_lock, NULL);
	g.ring = malloc(RING_SIZE);
	if (!g.ring)
		return 1;

	logmsg("aad starting: graph=%s url=%s", g.graph_type ? g.graph_type : "-", g.url);
	pthread_create(&t, NULL, http_server, NULL);
	pthread_create(&t, NULL, hmi_thread, NULL);

	memset(&parm, 0, sizeof(parm));
	parm.vusb = USB_VERSION;
	parm.vusbd = USBD_VERSION;
	parm.ident = &ident;
	parm.funcs = &funcs;
	parm.connect_wait = 5;
	rc = usbd_connect(&parm, &g.conn);
	logmsg("usbd_connect: %d %s", rc, strerror(rc));
	if (rc != EOK)
		return 1;

	start = now_us(NULL);
	for (;;) {
		if (seconds && now_us(NULL) - start > (uint64_t)seconds * 1000000)
			break;
		if (g.accessory_ready > 0 && !g.dev) {
			if (open_accessory() == 0) {
				if (g.shown == -1) {
					g.shown = 0;
					show(1);
				}
				run_session();
			}
			if (g.graph_fd >= 0) {
				iom_stop(g.graph_fd);
				close(g.graph_fd);
				g.graph_fd = -1;
			}
			if (g.dev) {
				usbd_detach(g.dev);
				g.dev = NULL;
				g.in = g.out = NULL;
			}
			show(0);
			g.accessory_ready = 0;
		}
		delay(200);
	}
	show(0);
	usbd_disconnect(g.conn);
	logmsg("aad exit");
	return 0;
}
