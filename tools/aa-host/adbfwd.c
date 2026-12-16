#include <arpa/inet.h>
#include <fcntl.h>
#include <libusb.h>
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

#include "adb.h"

static struct {
	libusb_context *usb;
	libusb_device_handle *dev;
	uint8_t ep_in, ep_out;
	unsigned mps;
	uint8_t key[768];
	char pubkey[1024];
	int signed_once;
	struct adb *adb;
	int port;
	const char *dest;
} g;

void logmsg(const char *fmt, ...)
{
	struct timespec ts;
	va_list ap;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	fprintf(stderr, "%lu.%03lu ", (unsigned long)ts.tv_sec, (unsigned long)(ts.tv_nsec / 1000000));
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	fputc('\n', stderr);
}

void own_fd(int fd, int nonblock)
{
	fcntl(fd, F_SETFD, FD_CLOEXEC);
	if (nonblock)
		fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

static int bulk_out(const void *p, size_t n)
{
	int done = 0, rc;

	rc = libusb_bulk_transfer(g.dev, g.ep_out, (uint8_t *)p, n, &done, 5000);
	return rc || (size_t)done != n ? -1 : 0;
}

static int t_send(void *ctx, const void *p, size_t len)
{
	(void)ctx;
	if (bulk_out(p, len) < 0)
		return -1;
	if (len && len % g.mps == 0 && bulk_out(p, 0) < 0)
		return -1;
	return (int)len;
}

static int t_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig)
{
	(void)ctx;
	if (g.signed_once)
		return 0;
	g.signed_once = 1;
	return rsa_sign_sha1(g.key, token, n, sig);
}

static int t_open(void *ctx, const char *dest, int *rfd, int *wfd)
{
	(void)ctx;
	(void)dest;
	(void)rfd;
	(void)wfd;
	return -1;
}

static void t_shut(void *ctx, int h)
{
	(void)ctx;
	shutdown(h, SHUT_WR);
}

static void t_stop(void *ctx, int h)
{
	(void)ctx;
	shutdown(h, SHUT_RDWR);
}

static void t_reap(void *ctx, int h)
{
	(void)ctx;
	close(h);
}

static void t_log(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("adb: %s", msg);
}

static void *listener(void *arg)
{
	struct sockaddr_in sa;
	int s = socket(AF_INET, SOCK_STREAM, 0), one = 1;

	(void)arg;
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&sa, 0, sizeof(sa));
	sa.sin_family = AF_INET;
	sa.sin_port = htons(g.port);
	sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0 || listen(s, 4) < 0) {
		perror("listen");
		exit(1);
	}
	logmsg("forward 127.0.0.1:%d to the phone's %s", g.port, g.dest);
	for (;;) {
		int c = accept(s, NULL, NULL);

		if (c < 0)
			continue;
		own_fd(c, 1);
		if (!adb_online(g.adb) || adb_connect(g.adb, g.dest, c, c, c) < 0) {
			logmsg("forward: no phone session");
			close(c);
		}
	}
	return NULL;
}

static int find_adb(void)
{
	libusb_device **list;
	ssize_t n = libusb_get_device_list(g.usb, &list), i;
	int found = -1;

	for (i = 0; i < n && found < 0; i++) {
		struct libusb_config_descriptor *cfg;
		int j, k;

		if (libusb_get_active_config_descriptor(list[i], &cfg))
			continue;
		for (j = 0; j < cfg->bNumInterfaces && found < 0; j++) {
			const struct libusb_interface_descriptor *alt = &cfg->interface[j].altsetting[0];

			if (alt->bInterfaceClass != 0xff || alt->bInterfaceSubClass != 0x42 || alt->bInterfaceProtocol != 1)
				continue;
			for (k = 0; k < alt->bNumEndpoints; k++) {
				const struct libusb_endpoint_descriptor *ep = &alt->endpoint[k];

				if ((ep->bmAttributes & 3) != LIBUSB_TRANSFER_TYPE_BULK)
					continue;
				if (ep->bEndpointAddress & 0x80)
					g.ep_in = ep->bEndpointAddress;
				else {
					g.ep_out = ep->bEndpointAddress;
					g.mps = ep->wMaxPacketSize;
				}
			}
			if (libusb_open(list[i], &g.dev) == 0 && libusb_claim_interface(g.dev, alt->bInterfaceNumber) == 0)
				found = 0;
		}
		libusb_free_config_descriptor(cfg);
	}
	libusb_free_device_list(list, 1);
	return found;
}

static int slurp(const char *path, void *buf, size_t cap)
{
	FILE *f = fopen(path, "rb");
	size_t n;

	if (!f)
		return -1;
	n = fread(buf, 1, cap, f);
	fclose(f);
	return (int)n;
}

int main(int argc, char **argv)
{
	struct adb_ops ops;
	char pub[256];
	pthread_t t;
	uint8_t buf[16384];
	int n;

	if (argc != 4) {
		fprintf(stderr, "usage: adbfwd <adbkey from out/build/adblink> <port> <tcp:phoneport>\n");
		return 2;
	}
	g.port = atoi(argv[2]);
	g.dest = argv[3];
	snprintf(pub, sizeof(pub), "%s.pub", argv[1]);
	if (slurp(argv[1], g.key, sizeof(g.key)) != (int)sizeof(g.key) ||
	    (n = slurp(pub, g.pubkey, sizeof(g.pubkey) - 1)) <= 0) {
		fprintf(stderr, "cannot read %s and %s\n", argv[1], pub);
		return 1;
	}
	g.pubkey[strcspn(g.pubkey, "\n")] = 0;
	signal(SIGPIPE, SIG_IGN);
	if (libusb_init(&g.usb) || find_adb() < 0) {
		fprintf(stderr, "no adb interface (adb kill-server first)\n");
		return 1;
	}
	memset(&ops, 0, sizeof(ops));
	ops.mps = g.mps;
	ops.pubkey = g.pubkey;
	ops.send = t_send;
	ops.sign = t_sign;
	ops.open = t_open;
	ops.shut = t_shut;
	ops.stop = t_stop;
	ops.reap = t_reap;
	ops.log = t_log;
	g.adb = adb_new(&ops, NULL, 0);
	if (!g.adb || adb_start(g.adb) < 0)
		return 1;
	pthread_create(&t, NULL, listener, NULL);
	for (;;) {
		size_t want = adb_want(g.adb);
		int got = 0, rc;

		if (want > sizeof(buf))
			want = sizeof(buf);
		rc = libusb_bulk_transfer(g.dev, g.ep_in, buf, want, &got, 0);
		if (rc) {
			logmsg("bulk in: %s", libusb_error_name(rc));
			break;
		}
		if (adb_feed(g.adb, buf, got) < 0) {
			logmsg("protocol error");
			break;
		}
	}
	return 1;
}
