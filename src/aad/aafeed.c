#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static struct {
	uint8_t *data;
	long long size;
	long long rate;
	long long burst;
	uint64_t start_ms;
	int verbose;
} g;

static uint64_t now_ms(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static long long avail(void)
{
	long long n;

	if (!g.rate)
		return g.size;
	n = g.burst + g.rate * (long long)(now_ms() - g.start_ms) / 1000;
	return n < g.size ? n : g.size;
}

static void say(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char *fmt, ...)
{
	va_list ap;

	printf("%6llu ", (unsigned long long)(now_ms() - g.start_ms));
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	fflush(stdout);
}

static int do_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int rc = iofunc_open_default(ctp, msg, handle, extra);

	say("open ioflag 0x%x pid %d -> %d\n", msg->connect.ioflag, ctp->info.pid, rc);
	return rc;
}

static int do_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	long long off = ocb->offset, a;
	int nonblock, rc, n;

	if ((rc = iofunc_read_verify(ctp, msg, ocb, &nonblock)) != EOK)
		return rc;
	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return ENOSYS;
	while (off >= (a = avail()) && a < g.size && off < g.size)
		delay(10);
	n = off < a ? (a - off < msg->i.nbytes ? a - off : msg->i.nbytes) : 0;
	if (g.verbose || n == 0 || off == 0)
		say("read ocb %p off %lld want %d -> %d (avail %lld)\n", (void *)ocb, off, msg->i.nbytes, n, a);
	ocb->offset += n;
	_IO_SET_READ_NBYTES(ctp, n);
	if (!n)
		return _RESMGR_NPARTS(0);
	SETIOV(ctp->iov, g.data + off, n);
	return _RESMGR_NPARTS(1);
}

static int do_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *ocb)
{
	long long from = ocb->offset;
	int rc = iofunc_lseek_default(ctp, msg, ocb);

	say("lseek ocb %p %lld whence %d: %lld -> %lld (%d)\n", (void *)ocb, (long long)msg->i.offset,
	     msg->i.whence, from, (long long)ocb->offset, rc);
	return rc;
}

static int do_stat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb)
{
	say("stat ocb %p\n", (void *)ocb);
	return iofunc_stat_default(ctp, msg, ocb);
}

static int do_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	say("devctl ocb %p 0x%08x\n", (void *)ocb, msg->i.dcmd);
	return iofunc_devctl_default(ctp, msg, ocb);
}

static int do_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	say("close ocb %p at %lld\n", (void *)ocb, (long long)ocb->offset);
	return iofunc_close_ocb_default(ctp, reserved, ocb);
}

int main(int argc, char **argv)
{
	static resmgr_connect_funcs_t cf;
	static resmgr_io_funcs_t iof;
	static iofunc_attr_t attr;
	resmgr_attr_t rattr;
	dispatch_t *dpp;
	dispatch_context_t *ctp;
	long long report = -1;
	const char *src = NULL, *path = NULL;
	int i, fd;

	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-r") && i + 1 < argc)
			g.rate = strtoll(argv[++i], NULL, 0);
		else if (!strcmp(argv[i], "-b") && i + 1 < argc)
			g.burst = strtoll(argv[++i], NULL, 0);
		else if (!strcmp(argv[i], "-z") && i + 1 < argc)
			report = strtoll(argv[++i], NULL, 0);
		else if (!strcmp(argv[i], "-v"))
			g.verbose = 1;
		else if (!src)
			src = argv[i];
		else
			path = argv[i];
	}
	if (!path) {
		printf("usage: aafeed [-r bytes/s] [-b burst] [-z reported_size] [-v] src_file path\n");
		return 2;
	}

	fd = open(src, O_RDONLY);
	if (fd < 0 || (g.size = lseek(fd, 0, SEEK_END)) <= 0 || lseek(fd, 0, SEEK_SET) != 0 ||
	    !(g.data = malloc(g.size)) || read(fd, g.data, g.size) != g.size) {
		printf("%s: %s\n", src, strerror(errno));
		return 1;
	}
	close(fd);

	dpp = dispatch_create();
	memset(&rattr, 0, sizeof(rattr));
	rattr.nparts_max = 1;
	rattr.msg_max_size = 2048;
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &cf, _RESMGR_IO_NFUNCS, &iof);
	cf.open = do_open;
	iof.read = do_read;
	iof.lseek = do_lseek;
	iof.stat = do_stat;
	iof.devctl = do_devctl;
	iof.close_ocb = do_close;
	iofunc_attr_init(&attr, S_IFREG | 0444, NULL, NULL);
	attr.nbytes = report >= 0 ? report : g.size;
	if (!dpp || resmgr_attach(dpp, &rattr, path, _FTYPE_ANY, 0, &cf, &iof, &attr) == -1) {
		printf("resmgr_attach %s: %s\n", path, strerror(errno));
		return 1;
	}
	ctp = dispatch_context_alloc(dpp);
	g.start_ms = now_ms();
	say("serving %s (%lld bytes, reported %lld, rate %lld/s, burst %lld) at %s\n", src, g.size,
	     (long long)attr.nbytes, g.rate, g.burst, path);
	for (;;) {
		if (!(ctp = dispatch_block(ctp)))
			break;
		dispatch_handler(ctp);
	}
	printf("dispatch_block: %s\n", strerror(errno));
	return 1;
}
