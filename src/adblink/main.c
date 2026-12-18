#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sched.h>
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
#define MAX_FWD 4
#define KEYGEN_PRIO 5
#define USB_CHUNK 16384
#define ATTACH_TRIES 3
#define TCP_NODELAY 0x01
#define USB_ALIVE_S 5

struct forward {
	int port;
	char dest[32];
};

struct devslot {
	int present;
	unsigned gen, failed_gen, fails;
	usbd_device_instance_t inst;
};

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
	volatile int gone;
	volatile int active_devno;
	usbd_device_instance_t inst;
	int zlp_broken;
	unsigned xfers, polled;

	struct adb_service svc[MAX_SVC];
	int nsvc;
	struct forward fwd[MAX_FWD];
	int nfwd;
	struct adb *adb;
	pthread_mutex_t adb_lock;
	const char *self;
} g;

extern char **environ;

static struct devslot devs[128];
static pthread_mutex_t dev_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t dev_cond = PTHREAD_COND_INITIALIZER;
static int key_made;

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
	int waited = 0, step = 1, rc;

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
			ts.tv_nsec += step * 1000000;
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
		waited += step;
		if (step < 32)
			step *= 2;
		if (g.gone || (timeout_ms && waited >= timeout_ms)) {
			usbd_abort_pipe(pipe);
			return g.gone ? -1 : EBUSY;
		}
	}
	g.xfers++;
	if (!*flag)
		g.polled++;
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
		uint32_t n = len - done > USB_CHUNK ? USB_CHUNK : len - done;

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

static void t_log(void *ctx, const char *msg)
{
	(void)ctx;
	logmsg("adb: %s", msg);
}

static void *forward_thread(void *arg)
{
	const struct forward *f = arg;
	struct sockaddr_in sa;
	int s, c, h, one = 1;

	s = socket(AF_INET, SOCK_STREAM, 0);
	if (s < 0)
		return NULL;
	own_fd(s, 0);
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
	memset(&sa, 0, sizeof(sa));
	sa.sin_len = sizeof(sa);
	sa.sin_family = AF_INET;
	sa.sin_port = htons(f->port);
	sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) < 0 || listen(s, 4) < 0) {
		logmsg("forward 127.0.0.1:%d: %s", f->port, strerror(errno));
		close(s);
		return NULL;
	}
	logmsg("forward 127.0.0.1:%d to the phone's %s", f->port, f->dest);
	for (;;) {
		c = accept(s, NULL, NULL);
		if (c < 0) {
			if (errno != EINTR)
				delay(100);
			continue;
		}
		setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
		h = -1;
		pthread_mutex_lock(&g.adb_lock);
		if (g.adb && adb_online(g.adb)) {
			h = chan_socket(c);
			if (h >= 0 && adb_connect(g.adb, f->dest, h, c, c) < 0) {
				chan_reap(NULL, h);
				h = -2;
			}
		}
		pthread_mutex_unlock(&g.adb_lock);
		if (h == -1) {
			logmsg("forward %d: no phone session", f->port);
			close(c);
		}
	}
	return NULL;
}

static int forward_parse(struct forward *f, const char *arg)
{
	char *e;

	f->port = strtol(arg, &e, 10);
	if (f->port <= 0 || f->port > 65535 || *e != '=' || !e[1] || strlen(e + 1) >= sizeof(f->dest))
		return -1;
	strcpy(f->dest, e + 1);
	return 0;
}

static int is_adb(const usbd_device_instance_t *inst)
{
	return inst->ident.dclass == 0xff && inst->ident.subclass == 0x42 && inst->ident.protocol == 1;
}

static void insertion(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	struct devslot *d = &devs[inst->devno & 127];

	(void)c;
	logmsg("usb insert devno %u gen %u %04x:%04x class %x/%x/%x if %u", inst->devno, inst->generation,
	       inst->ident.vendor, inst->ident.device, inst->ident.dclass, inst->ident.subclass, inst->ident.protocol,
	       inst->iface);
	if (inst->ident.dclass == 9)
		return;
	pthread_mutex_lock(&dev_lock);
	if (!d->present) {
		d->present = 1;
		d->gen++;
		d->fails = 0;
		d->inst = *inst;
	} else if (is_adb(inst) && !is_adb(&d->inst))
		d->inst = *inst;
	pthread_cond_signal(&dev_cond);
	pthread_mutex_unlock(&dev_lock);
}

static void removal(struct usbd_connection *c, usbd_device_instance_t *inst)
{
	(void)c;
	logmsg("usb remove devno %u gen %u %04x:%04x", inst->devno, inst->generation, inst->ident.vendor,
	       inst->ident.device);
	pthread_mutex_lock(&dev_lock);
	devs[inst->devno & 127].present = 0;
	if (inst->devno == g.active_devno)
		g.gone = 1;
	pthread_mutex_unlock(&dev_lock);
}

static void event(struct usbd_connection *c, usbd_device_instance_t *inst, uint16_t type)
{
	(void)c;
	(void)inst;
	(void)type;
}

static int pick(unsigned *gen, int usbfd)
{
	struct timespec ts;
	struct stat st;
	int i, idle = 0;

	pthread_mutex_lock(&dev_lock);
	for (;;) {
		if (key_made) {
			key_made = 0;
			auth_refresh();
		}
		for (i = 0; i < 128; i++)
			if (devs[i].present && devs[i].failed_gen != devs[i].gen)
				break;
		if (i < 128 && auth_ready())
			break;
		if (usbfd >= 0 && fstat(usbfd, &st) < 0) {
			pthread_mutex_unlock(&dev_lock);
			return 0;
		}
		if (!idle)
			logmsg(i < 128 ? "idle: a device is there, waiting for the first key" :
					 "idle: waiting for a USB device");
		idle = 1;
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_sec += USB_ALIVE_S;
		pthread_cond_timedwait(&dev_cond, &dev_lock, &ts);
	}
	g.inst = devs[i].inst;
	g.active_devno = g.inst.devno;
	g.gone = 0;
	*gen = devs[i].gen;
	pthread_mutex_unlock(&dev_lock);
	if (idle)
		logmsg("woken for devno %u gen %u", g.inst.devno, *gen);
	return 1;
}

static void attempt_failed(unsigned gen, int permanent)
{
	struct devslot *d = &devs[g.inst.devno & 127];

	pthread_mutex_lock(&dev_lock);
	if (d->gen == gen && (permanent || ++d->fails >= ATTACH_TRIES)) {
		d->failed_gen = gen;
		logmsg("ignoring devno %u until it is replugged", g.inst.devno);
	}
	g.active_devno = -1;
	pthread_mutex_unlock(&dev_lock);
}

static int open_adb(void)
{
	struct usbd_desc_node *dev_node, *cfg_node, *if_node, *ep_node;
	usbd_descriptors_t *d;
	int i, j, rc;

	rc = usbd_attach(g.conn, &g.inst, 0, &g.dev);
	if (rc != EOK) {
		logmsg("attach devno %u gen %u failed: %d %s", g.inst.devno, g.inst.generation, rc, strerror(rc));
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
		logmsg("no adb interface with bulk pipes");
		return -2;
	}
	g.urb_in = usbd_alloc_urb(NULL);
	g.urb_out = usbd_alloc_urb(NULL);
	g.buf_in = usbd_alloc(USB_CHUNK);
	g.buf_out = usbd_alloc(USB_CHUNK);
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
	int i, heard = 0, online = 0;

	memset(&ops, 0, sizeof(ops));
	ops.mps = g.mps;
	ops.pubkey = auth_begin();
	ops.send = t_send;
	ops.sign = auth_sign;
	ops.open = chan_open;
	ops.shut = chan_shut;
	ops.stop = chan_stop;
	ops.reap = chan_reap;
	ops.log = t_log;
	for (i = 0; i < g.nsvc; i++)
		rev[i] = g.svc[i].spec;
	a = adb_new(&ops, rev, g.nsvc);
	if (!a)
		return;
	pthread_mutex_lock(&g.adb_lock);
	g.adb = a;
	pthread_mutex_unlock(&g.adb_lock);
	g.xfers = g.polled = 0;
	logmsg("session start, mps %u", g.mps);
	if (adb_start(a) < 0) {
		logmsg("adb start failed");
		pthread_mutex_lock(&g.adb_lock);
		g.adb = NULL;
		pthread_mutex_unlock(&g.adb_lock);
		adb_free(a);
		return;
	}
	while (!g.gone) {
		uint32_t got = 0, want = adb_want(a);
		int rc;

		if (want > USB_CHUNK)
			want = USB_CHUNK;
		rc = bulk(g.in, g.urb_in, &g.in_done, URB_DIR_IN | URB_SHORT_XFER_OK, g.buf_in, want, &got,
			  heard ? 0 : 5000);
		if (rc == EBUSY && !heard) {
			logmsg("no answer from the phone, CNXN again");
			if (adb_start(a) < 0)
				break;
			continue;
		}
		if (rc != EOK) {
			logmsg("bulk in failed: %d", rc);
			break;
		}
		heard |= got > 0;
		if (adb_feed(a, g.buf_in, got) < 0) {
			logmsg("protocol error");
			break;
		}
		if (!online && adb_online(a)) {
			online = 1;
			auth_accepted();
		}
	}
	pthread_mutex_lock(&g.adb_lock);
	g.adb = NULL;
	pthread_mutex_unlock(&g.adb_lock);
	adb_free(a);
	logmsg("usb: %u transfers, %u completed without a callback", g.xfers, g.polled);
}

static int put(const char *path, const void *data, size_t n, int mode)
{
	char tmp[256];
	int fd, ok;

	snprintf(tmp, sizeof(tmp), "%s.tmp", path);
	fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, mode);
	ok = fd >= 0 && write(fd, data, n) == (ssize_t)n && fsync(fd) == 0;
	if (fd >= 0)
		close(fd);
	if (ok && rename(tmp, path) == 0)
		return 0;
	logmsg("keygen: writing %s failed: %s", path, strerror(errno));
	unlink(tmp);
	return -1;
}

static unsigned ms_since(const struct timespec *t0)
{
	struct timespec t;

	clock_gettime(CLOCK_REALTIME, &t);
	return (t.tv_sec - t0->tv_sec) * 1000 + (t.tv_nsec - t0->tv_nsec) / 1000000;
}

static int generate(const char *path)
{
	struct pool pool;
	struct timespec t0;
	uint8_t key[RSA_KEY], token[20], sig[4 * RSA_WORDS];
	char pub[RSA_PUB + 2], pubpath[256], sources[160];
	unsigned tried, tested, ms;
	int prio = getprio(0);
	clock_t cpu;

	setprio(0, KEYGEN_PRIO);
	logmsg("keygen: making an RSA-2048 key for %s at priority %d", path, getprio(0));
	clock_gettime(CLOCK_REALTIME, &t0);
	memset(&pool, 0, sizeof(pool));
	pool_seed(&pool, sources, sizeof(sources));
	logmsg("keygen: random numbers from %s, gathered in %u ms", sources, ms_since(&t0));
	clock_gettime(CLOCK_REALTIME, &t0);
	cpu = clock();
	if (rsa_generate(key, pool_random, &pool, &tried, &tested) < 0) {
		logmsg("keygen: no key came out, nothing written");
		return 1;
	}
	ms = ms_since(&t0);
	cpu = clock() - cpu;
	logmsg("keygen: key made in %u.%03u s, %u ms of CPU: %u numbers tried, %u prime tests", ms / 1000, ms % 1000,
	       (unsigned)(cpu / (CLOCKS_PER_SEC / 1000)), tried, tested);
	clock_gettime(CLOCK_REALTIME, &t0);
	pool_random(&pool, token, sizeof(token));
	if (rsa_sign_sha1(key, token, sizeof(token), sig) != sizeof(sig) || rsa_verify_sha1(key, token, sig) < 0 ||
	    rsa_public(key, pub, RSA_PUB) < 0) {
		logmsg("keygen: the new key does not sign, nothing written");
		return 1;
	}
	logmsg("keygen: signed and checked with the new key in %u ms", ms_since(&t0));
	setprio(0, prio);
	if (auth_is_key(path)) {
		logmsg("keygen: %s is there by now, kept", path);
		return 0;
	}
	strcat(pub, "\n");
	snprintf(pubpath, sizeof(pubpath), "%s.pub", path);
	if (put(pubpath, pub, strlen(pub), 0644) < 0 || put(path, key, sizeof(key), 0600) < 0)
		return 1;
	logmsg("keygen: %s and %s written", path, pubpath);
	return 0;
}

static void *keygen_wait(void *arg)
{
	pid_t pid = (pid_t)(intptr_t)arg;
	int st = 0;

	while (waitpid(pid, &st, 0) < 0 && errno == EINTR)
		;
	if (WIFEXITED(st))
		logmsg("keygen: process %d ended with %d", (int)pid, WEXITSTATUS(st));
	else
		logmsg("keygen: process %d died, status 0x%x", (int)pid, st);
	pthread_mutex_lock(&dev_lock);
	key_made = 1;
	pthread_cond_signal(&dev_cond);
	pthread_mutex_unlock(&dev_lock);
	return NULL;
}

static void keygen_start(const char *path)
{
	char *argv[] = { (char *)g.self, "-g", (char *)path, NULL };
	struct inheritance inh;
	pthread_t t;
	pid_t pid;

	memset(&inh, 0, sizeof(inh));
	pid = spawnp(g.self, 0, NULL, &inh, argv, environ);
	if (pid <= 0) {
		logmsg("keygen: cannot start %s: %s", g.self, strerror(errno));
		return;
	}
	logmsg("keygen: no key in %s, process %d makes one", path, (int)pid);
	pthread_create(&t, NULL, keygen_wait, (void *)(intptr_t)pid);
}

static void usage(void)
{
	logmsg("usage: adblink [-d device key] [-k efs key] [-r phoneport=pty|sh|xfer|mmiport]..."
	       " [-f mmiport=tcp:phoneport]...");
	logmsg("       adblink -g <new key file>");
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
	const char *device = "/HBpersistence/adbkey", *efs = "/mnt/efs-system/etc/adbkey";
	unsigned gen;
	int i, rc, usbfd;

	if (argc == 3 && !strcmp(argv[1], "-g"))
		return generate(argv[2]);
	g.self = argv[0];
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-k") && i + 1 < argc)
			efs = argv[++i];
		else if (!strcmp(argv[i], "-d") && i + 1 < argc)
			device = argv[++i];
		else if (!strcmp(argv[i], "-r") && i + 1 < argc && g.nsvc < MAX_SVC) {
			if (adb_service_parse(&g.svc[g.nsvc], argv[++i]) < 0)
				usage();
			g.nsvc++;
		} else if (!strcmp(argv[i], "-f") && i + 1 < argc && g.nfwd < MAX_FWD) {
			if (forward_parse(&g.fwd[g.nfwd], argv[++i]) < 0)
				usage();
			g.nfwd++;
		} else
			usage();
	}
	if (!g.nsvc) {
		adb_service_parse(&g.svc[g.nsvc++], "2323=pty");
		adb_service_parse(&g.svc[g.nsvc++], "2324=sh");
		adb_service_parse(&g.svc[g.nsvc++], "2326=xfer");
	}
	signal(SIGPIPE, SIG_IGN);
	if (auth_start(device, efs))
		keygen_start(device);

	cksum_init();
	chan_services(g.svc, g.nsvc);
	pthread_mutex_init(&g.usb_lock, NULL);
	pthread_cond_init(&g.usb_cond, NULL);
	pthread_mutex_init(&g.adb_lock, NULL);
	g.active_devno = -1;
	for (i = 0; i < g.nfwd; i++) {
		pthread_t t;

		pthread_create(&t, NULL, forward_thread, &g.fwd[i]);
	}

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
	if (usbfd >= 0)
		fcntl(usbfd, F_SETFD, FD_CLOEXEC);

	for (;;) {
		if (!pick(&gen, usbfd)) {
			logmsg("io-usb went away (%s), exiting", strerror(errno));
			return 1;
		}
		rc = open_adb();
		if (rc == 0) {
			run_session();
			close_adb();
			logmsg("session ended");
			pthread_mutex_lock(&dev_lock);
			g.active_devno = -1;
			pthread_mutex_unlock(&dev_lock);
			if (!g.gone)
				sleep(2);
			continue;
		}
		close_adb();
		attempt_failed(gen, rc == -2);
		delay(1000);
	}
	return 0;
}
