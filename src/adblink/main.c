#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/usbdi.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "adb.h"

#define MAX_SVC 8
#define MAX_CHANS 16
#define KEY_SIZE 768

extern char **environ;

static struct {
	struct usbd_connection *conn;
	struct usbd_device *dev;
	struct usbd_pipe *in, *out;
	struct usbd_urb *urb_in, *urb_out;
	uint8_t *buf_in, *buf_out;
	unsigned mps;
	pthread_mutex_t usb_lock;
	pthread_cond_t usb_cond;
	volatile int in_done, out_done;
	volatile int pending, gone;
	usbd_device_instance_t inst;
	int active_devno;
	uint8_t ignored[128];
	int zlp_broken;

	struct adb_service svc[MAX_SVC];
	int nsvc;
	uint8_t key[KEY_SIZE];
	char *pubkey;
} g;

static struct chan {
	int used;
	int rfd, wfd;
	pid_t pid;
	int group;
	int sock;
} chans[MAX_CHANS];
static pthread_mutex_t chan_lock = PTHREAD_MUTEX_INITIALIZER;

static void logmsg(const char *fmt, ...)
{
	char msg[300], line[340];
	struct timespec ts;
	va_list ap;
	int n;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	va_start(ap, fmt);
	vsnprintf(msg, sizeof(msg), fmt, ap);
	va_end(ap);
	n = snprintf(line, sizeof(line), "%lu.%03lu %s\n", (unsigned long)ts.tv_sec,
		     (unsigned long)(ts.tv_nsec / 1000000), msg);
	if (n > (int)sizeof(line) - 1)
		n = sizeof(line) - 1;
	write(1, line, n);
}

static char *slurp(const char *path, size_t *len)
{
	int fd = open(path, O_RDONLY);
	size_t cap = 4096, n = 0;
	char *p;

	if (fd < 0)
		return NULL;
	p = malloc(cap + 1);
	while (p) {
		ssize_t r = read(fd, p + n, cap - n);

		if (r <= 0)
			break;
		n += r;
		if (n == cap) {
			char *q = realloc(p, cap * 2 + 1);

			if (!q)
				free(p);
			p = q;
			cap *= 2;
		}
	}
	close(fd);
	if (!p)
		return NULL;
	p[n] = 0;
	*len = n;
	return p;
}

static void urb_cb(struct usbd_urb *urb, struct usbd_pipe *pipe, void *handle)
{
	(void)urb;
	(void)pipe;
	pthread_mutex_lock(&g.usb_lock);
	*(volatile int *)handle = 1;
	pthread_cond_broadcast(&g.usb_cond);
	pthread_mutex_unlock(&g.usb_lock);
}

static int bulk(struct usbd_pipe *pipe, struct usbd_urb *urb, volatile int *flag, uint32_t dir, void *buf,
		uint32_t len, uint32_t *got, int timeout_ms)
{
	uint32_t status = 0, n = 0;
	int waited = 0, rc;

	*flag = 0;
	rc = usbd_setup_bulk(urb, dir, buf, len);
	if (rc == EOK)
		rc = usbd_io(urb, pipe, urb_cb, (void *)flag, USBD_TIME_INFINITY);
	if (rc != EOK)
		return rc;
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
		rc = usbd_urb_status(urb, &status, &n);
		if (rc != EBUSY)
			break;
		waited += 50;
		if (g.gone || (timeout_ms && waited >= timeout_ms)) {
			usbd_abort_pipe(pipe);
			return g.gone ? -1 : EBUSY;
		}
	}
	if (rc != EOK)
		return rc;
	if (got)
		*got = n;
	return (status & USBD_URB_STATUS_MASK) == USBD_STATUS_CMP ? EOK : (int)status;
}

static int t_send(void *ctx, const void *p, size_t len)
{
	const uint8_t *d = p;
	size_t done = 0;
	int rc;

	(void)ctx;
	while (done < len) {
		uint32_t n = len - done > ADB_MAXDATA ? ADB_MAXDATA : len - done;

		memcpy(g.buf_out, d + done, n);
		rc = bulk(g.out, g.urb_out, &g.out_done, URB_DIR_OUT, g.buf_out, n, NULL, 5000);
		if (rc != EOK) {
			logmsg("bulk out failed: %d", rc);
			return -1;
		}
		done += n;
	}
	if (len && g.mps && len % g.mps == 0 && !g.zlp_broken) {
		rc = bulk(g.out, g.urb_out, &g.out_done, URB_DIR_OUT, g.buf_out, 0, NULL, 1000);
		if (rc != EOK) {
			logmsg("zero-length packet failed: %d", rc);
			g.zlp_broken = 1;
		}
	}
	return (int)len;
}

static int t_sign(void *ctx, const uint8_t *token, size_t n, uint8_t *sig)
{
	(void)ctx;
	return rsa_sign_sha1(g.key, token, n, sig);
}

static int alloc_chan(void)
{
	int i;

	pthread_mutex_lock(&chan_lock);
	for (i = 0; i < MAX_CHANS; i++)
		if (!chans[i].used) {
			memset(&chans[i], 0, sizeof(chans[i]));
			chans[i].used = 1;
			chans[i].rfd = chans[i].wfd = chans[i].sock = -1;
			break;
		}
	pthread_mutex_unlock(&chan_lock);
	return i < MAX_CHANS ? i : -1;
}

static int spawn_shell(struct chan *c, const int map[3], int interactive)
{
	static char ksh[] = "ksh", opt_i[] = "-i";
	char *argv[3];
	struct inheritance inh;

	argv[0] = ksh;
	argv[1] = interactive ? opt_i : NULL;
	argv[2] = NULL;
	memset(&inh, 0, sizeof(inh));
	inh.flags = SPAWN_SETGROUP;
	inh.pgroup = SPAWN_NEWPGROUP;
	c->pid = spawn("/bin/ksh", 3, map, &inh, argv, environ);
	c->group = c->pid > 0;
	if (c->pid <= 0)
		c->pid = spawn("/bin/ksh", 3, map, NULL, argv, environ);
	if (c->pid <= 0) {
		logmsg("spawn /bin/ksh failed: %s", strerror(errno));
		return -1;
	}
	return 0;
}

static int open_pty(struct chan *c)
{
	static const char banks[] = "pqrs";
	char path[32];
	int b, i, master = -1, slave = -1, map[3];

	for (b = 0; banks[b] && slave < 0; b++)
		for (i = 0; i < 16 && slave < 0; i++) {
			snprintf(path, sizeof(path), "/dev/pty%c%x", banks[b], i);
			master = open(path, O_RDWR);
			if (master < 0)
				continue;
			snprintf(path, sizeof(path), "/dev/tty%c%x", banks[b], i);
			slave = open(path, O_RDWR);
			if (slave < 0) {
				close(master);
				master = -1;
			}
		}
	if (slave < 0) {
		logmsg("no free pty (is devc-pty running?)");
		return -1;
	}
	map[0] = map[1] = map[2] = slave;
	if (spawn_shell(c, map, 1) < 0) {
		close(master);
		close(slave);
		return -1;
	}
	close(slave);
	c->rfd = c->wfd = master;
	return 0;
}

static int open_sh(struct chan *c)
{
	int in[2], out[2], map[3];

	if (pipe(in) < 0)
		return -1;
	if (pipe(out) < 0) {
		close(in[0]);
		close(in[1]);
		return -1;
	}
	map[0] = in[0];
	map[1] = map[2] = out[1];
	if (spawn_shell(c, map, 0) < 0) {
		close(in[0]);
		close(in[1]);
		close(out[0]);
		close(out[1]);
		return -1;
	}
	close(in[0]);
	close(out[1]);
	c->rfd = out[0];
	c->wfd = in[1];
	return 0;
}

static int open_tcp(struct chan *c, int port)
{
	struct sockaddr_in sa;
	int s = socket(AF_INET, SOCK_STREAM, 0);

	if (s < 0)
		return -1;
	memset(&sa, 0, sizeof(sa));
	sa.sin_len = sizeof(sa);
	sa.sin_family = AF_INET;
	sa.sin_port = htons(port);
	sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
		logmsg("connect 127.0.0.1:%d failed: %s", port, strerror(errno));
		close(s);
		return -1;
	}
	c->rfd = c->wfd = c->sock = s;
	return 0;
}

static int t_open(void *ctx, const char *dest)
{
	const struct adb_service *s = adb_service_find(g.svc, g.nsvc, dest);
	int h, rc;

	(void)ctx;
	if (!s)
		return -1;
	h = alloc_chan();
	if (h < 0)
		return -1;
	if (s->kind == ADB_SVC_PTY)
		rc = open_pty(&chans[h]);
	else if (s->kind == ADB_SVC_SH)
		rc = open_sh(&chans[h]);
	else
		rc = open_tcp(&chans[h], s->target);
	if (rc < 0) {
		chans[h].used = 0;
		return -1;
	}
	return h;
}

static int t_read(void *ctx, int h, void *buf, size_t n)
{
	(void)ctx;
	return read(chans[h].rfd, buf, n);
}

static int t_write(void *ctx, int h, const void *p, size_t n)
{
	(void)ctx;
	return write(chans[h].wfd, p, n);
}

static void kill_chan(struct chan *c)
{
	if (c->pid > 0)
		kill(c->group ? -c->pid : c->pid, SIGKILL);
}

static void t_stop(void *ctx, int h)
{
	(void)ctx;
	if (chans[h].sock >= 0)
		shutdown(chans[h].sock, SHUT_RDWR);
	kill_chan(&chans[h]);
}

static void t_reap(void *ctx, int h)
{
	struct chan *c = &chans[h];

	(void)ctx;
	kill_chan(c);
	if (c->pid > 0)
		waitpid(c->pid, NULL, 0);
	if (c->wfd >= 0 && c->wfd != c->rfd)
		close(c->wfd);
	if (c->rfd >= 0)
		close(c->rfd);
	pthread_mutex_lock(&chan_lock);
	c->used = 0;
	pthread_mutex_unlock(&chan_lock);
}

static void t_log(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("adb: %s", msg);
}

static void insertion(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb insert devno %u %04x:%04x class %x/%x/%x if %u", inst->devno, inst->ident.vendor,
	       inst->ident.device, inst->ident.dclass, inst->ident.subclass, inst->ident.protocol, inst->iface);
	if (inst->ident.dclass == 9 || g.ignored[inst->devno & 127] || g.dev || g.pending)
		return;
	g.inst = *inst;
	g.pending = 1;
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb remove devno %u %04x:%04x", inst->devno, inst->ident.vendor, inst->ident.device);
	g.ignored[inst->devno & 127] = 0;
	if (g.dev && inst->devno == g.active_devno)
		g.gone = 1;
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

static int open_adb(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i, j, rc;

	rc = usbd_attach(g.conn, &g.inst, 0, &g.dev);
	if (rc != EOK) {
		logmsg("attach failed: %d %s", rc, strerror(rc));
		g.dev = NULL;
		return -1;
	}
	if (!usbd_parse_descriptors(g.dev, NULL, USB_DESC_DEVICE, 0, &dev_node) ||
	    !usbd_parse_descriptors(g.dev, dev_node, USB_DESC_CONFIGURATION, 0, &cfg_node)) {
		logmsg("no configuration descriptor");
		return -1;
	}
	for (i = 0; i < 16; i++) {
		d = usbd_parse_descriptors(g.dev, cfg_node, USB_DESC_INTERFACE, i, &if_node);
		if (!d)
			break;
		logmsg("interface %u class %x/%x/%x", d->interface.bInterfaceNumber, d->interface.bInterfaceClass,
		       d->interface.bInterfaceSubClass, d->interface.bInterfaceProtocol);
		if (d->interface.bInterfaceClass != 0xff || d->interface.bInterfaceSubClass != 0x42 ||
		    d->interface.bInterfaceProtocol != 0x01)
			continue;
		for (j = 0; j < 4; j++) {
			struct usbd_pipe **pp;

			d = usbd_parse_descriptors(g.dev, if_node, USB_DESC_ENDPOINT, j, &ep_node);
			if (!d)
				break;
			if ((d->endpoint.bmAttributes & 3) != 2)
				continue;
			pp = (d->endpoint.bEndpointAddress & 0x80) ? &g.in : &g.out;
			if (!(d->endpoint.bEndpointAddress & 0x80))
				g.mps = d->endpoint.wMaxPacketSize;
			rc = usbd_open_pipe(g.dev, d, pp);
			logmsg("endpoint %02x mps %u open: %d", d->endpoint.bEndpointAddress, d->endpoint.wMaxPacketSize,
			       rc);
		}
		break;
	}
	if (!g.in || !g.out) {
		logmsg("no adb interface with bulk pipes, ignoring until removed");
		return -1;
	}
	g.urb_in = usbd_alloc_urb(NULL);
	g.urb_out = usbd_alloc_urb(NULL);
	g.buf_in = usbd_alloc(ADB_MAXDATA);
	g.buf_out = usbd_alloc(ADB_MAXDATA);
	if (!g.urb_in || !g.urb_out || !g.buf_in || !g.buf_out) {
		logmsg("usb buffer allocation failed");
		return -1;
	}
	return 0;
}

static void close_adb(void)
{
	if (g.in)
		usbd_close_pipe(g.in);
	if (g.out)
		usbd_close_pipe(g.out);
	if (g.urb_in)
		usbd_free_urb(g.urb_in);
	if (g.urb_out)
		usbd_free_urb(g.urb_out);
	if (g.buf_in)
		usbd_free(g.buf_in);
	if (g.buf_out)
		usbd_free(g.buf_out);
	if (g.dev)
		usbd_detach(g.dev);
	g.in = g.out = NULL;
	g.urb_in = g.urb_out = NULL;
	g.buf_in = g.buf_out = NULL;
	g.dev = NULL;
	g.mps = 0;
}

static void run_session(void)
{
	struct adb_ops ops;
	const char *rev[MAX_SVC];
	struct adb *a;
	int i;

	memset(&ops, 0, sizeof(ops));
	ops.mps = g.mps;
	ops.pubkey = g.pubkey;
	ops.send = t_send;
	ops.sign = t_sign;
	ops.open = t_open;
	ops.read = t_read;
	ops.write = t_write;
	ops.stop = t_stop;
	ops.reap = t_reap;
	ops.log = t_log;
	for (i = 0; i < g.nsvc; i++)
		rev[i] = g.svc[i].spec;
	a = adb_new(&ops, rev, g.nsvc);
	if (!a)
		return;
	logmsg("session start, mps %u", g.mps);
	if (adb_start(a) < 0) {
		logmsg("adb start failed");
		adb_free(a);
		return;
	}
	while (!g.gone) {
		uint32_t got = 0;
		int rc = bulk(g.in, g.urb_in, &g.in_done, URB_DIR_IN | URB_SHORT_XFER_OK, g.buf_in, adb_want(a), &got,
			      0);

		if (rc != EOK) {
			logmsg("bulk in failed: %d", rc);
			break;
		}
		if (adb_feed(a, g.buf_in, got) < 0) {
			logmsg("protocol error");
			break;
		}
	}
	adb_free(a);
}

static void usage(void)
{
	logmsg("usage: adblink [-k adbkey] [-r phoneport=pty|sh|mmiport]...");
	exit(2);
}

int main(int argc, char **argv)
{
	usbd_device_ident_t ident = {
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
		USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
	};
	usbd_funcs_t funcs = { _USBDI_NFUNCS, insertion, removal, event };
	usbd_connect_parm_t parm;
	const char *keypath = "/mnt/efs-system/etc/adbkey";
	char pubpath[256];
	size_t klen = 0, plen = 0;
	struct stat st;
	char *key;
	int i, rc, usbfd, tick;

	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-k") && i + 1 < argc)
			keypath = argv[++i];
		else if (!strcmp(argv[i], "-r") && i + 1 < argc && g.nsvc < MAX_SVC) {
			if (adb_service_parse(&g.svc[g.nsvc], argv[++i]) < 0)
				usage();
			g.nsvc++;
		} else
			usage();
	}
	if (!g.nsvc) {
		adb_service_parse(&g.svc[g.nsvc++], "2323=pty");
		adb_service_parse(&g.svc[g.nsvc++], "2324=sh");
	}
	key = slurp(keypath, &klen);
	snprintf(pubpath, sizeof(pubpath), "%s.pub", keypath);
	g.pubkey = slurp(pubpath, &plen);
	if (!key || !g.pubkey || !plen) {
		logmsg("cannot read %s and %s", keypath, pubpath);
		return 1;
	}
	if (klen != KEY_SIZE) {
		logmsg("%s: %u bytes, want %u", keypath, (unsigned)klen, KEY_SIZE);
		return 1;
	}
	memcpy(g.key, key, KEY_SIZE);
	free(key);
	g.pubkey[strcspn(g.pubkey, "\n")] = 0;

	signal(SIGPIPE, SIG_IGN);
	pthread_mutex_init(&g.usb_lock, NULL);
	pthread_cond_init(&g.usb_cond, NULL);

	memset(&parm, 0, sizeof(parm));
	parm.vusb = USB_VERSION;
	parm.vusbd = USBD_VERSION;
	parm.ident = &ident;
	parm.funcs = &funcs;
	parm.connect_wait = USBD_CONNECT_WAIT;
	for (;;) {
		rc = usbd_connect(&parm, &g.conn);
		if (rc == EOK)
			break;
		logmsg("usbd_connect: %d %s, retrying", rc, strerror(rc));
		sleep(5);
	}
	logmsg("adblink: connected to io-usb, %d services", g.nsvc);
	usbfd = open("/dev/io-usb/io-usb", O_RDONLY);

	for (tick = 0;; tick++) {
		if (usbfd >= 0 && tick % 25 == 0 && fstat(usbfd, &st) < 0) {
			logmsg("io-usb went away (%s), exiting", strerror(errno));
			return 1;
		}
		if (g.pending) {
			g.gone = 0;
			g.active_devno = g.inst.devno;
			if (open_adb() == 0) {
				run_session();
				close_adb();
				logmsg("session ended");
				if (!g.gone) {
					sleep(2);
					continue;
				}
			} else {
				close_adb();
				g.ignored[g.inst.devno & 127] = 1;
			}
			g.pending = 0;
		}
		delay(200);
	}
	return 0;
}
