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
#include <sys/statvfs.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "adb.h"

#define MAX_CHANS 32
#define XBUF 65536
#define XPUSH 1048576
#define XLINE 1024

extern char **environ;

static struct chan {
	int used;
	int kind;
	int rfd, wfd;
	pid_t pid;
	int group;
	int sock;
	int xin, xout;
	pid_t xpid;
	pthread_t xt;
} chans[MAX_CHANS];
static pthread_mutex_t chan_lock = PTHREAD_MUTEX_INITIALIZER;
static const struct adb_service *services;
static int nservices;

void logmsg(const char *fmt, ...)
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
	sdlog_add(line, n);
}

void own_fd(int fd, int nonblock)
{
	fcntl(fd, F_SETFD, FD_CLOEXEC);
	if (nonblock)
		fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

static int write_all(int fd, const void *p, size_t n)
{
	const char *d = p;

	while (n) {
		ssize_t w = write(fd, d, n);

		if (w < 0 && errno == EINTR)
			continue;
		if (w <= 0)
			return -1;
		d += w;
		n -= w;
	}
	return 0;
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
			chans[i].xin = chans[i].xout = -1;
			break;
		}
	pthread_mutex_unlock(&chan_lock);
	return i < MAX_CHANS ? i : -1;
}

static pid_t spawn_ksh(char **argv, const int map[3], int *group)
{
	struct inheritance inh;
	pid_t pid;

	memset(&inh, 0, sizeof(inh));
	inh.flags = SPAWN_SETGROUP | SPAWN_SETSIGDEF;
	inh.pgroup = SPAWN_NEWPGROUP;
	sigemptyset(&inh.sigdefault);
	sigaddset(&inh.sigdefault, SIGPIPE);
	pid = spawn("/bin/ksh", 3, map, &inh, argv, environ);
	*group = pid > 0;
	if (pid <= 0)
		pid = spawn("/bin/ksh", 3, map, NULL, argv, environ);
	if (pid <= 0)
		logmsg("spawn /bin/ksh failed: %s", strerror(errno));
	return pid;
}

static int spawn_shell(struct chan *c, const int map[3], int interactive)
{
	static char ksh[] = "ksh", opt_i[] = "-i";
	char *argv[3];

	argv[0] = ksh;
	argv[1] = interactive ? opt_i : NULL;
	argv[2] = NULL;
	c->pid = spawn_ksh(argv, map, &c->group);
	return c->pid > 0 ? 0 : -1;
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
	own_fd(master, 1);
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
	own_fd(in[1], 1);
	own_fd(out[0], 1);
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
	own_fd(s, 1);
	c->rfd = c->wfd = c->sock = s;
	return 0;
}

static void xreply(struct chan *c, const char *fmt, ...)
{
	char line[XLINE + 128];
	va_list ap;
	int n;

	va_start(ap, fmt);
	n = vsnprintf(line, sizeof(line), fmt, ap);
	va_end(ap);
	if (n > (int)sizeof(line) - 1)
		n = sizeof(line) - 1;
	write_all(c->xout, line, n);
}

static void xtrailer(struct chan *c, int status, uint32_t crc, uint32_t size, const char *msg)
{
	xreply(c, "\nadblink-end %d %lu %lu %s\n", status, (unsigned long)cksum_final(crc, size),
	       (unsigned long)size, msg);
}

static int crc_file(const char *path, uint8_t *buf, size_t cap, uint32_t *crc, uint32_t *size)
{
	int fd = open(path, O_RDONLY);
	ssize_t n;

	*crc = *size = 0;
	if (fd < 0)
		return -1;
	while ((n = read(fd, buf, cap)) > 0) {
		*crc = cksum_update(*crc, buf, n);
		*size += n;
	}
	close(fd);
	if (n < 0)
		return -1;
	*crc = cksum_final(*crc, *size);
	return 0;
}

static int copy_file(const char *from, const char *to, unsigned mode, uint8_t *buf, size_t cap)
{
	int in = open(from, O_RDONLY), out;
	ssize_t n = -1;

	if (in < 0)
		return -1;
	out = open(to, O_WRONLY | O_CREAT | O_TRUNC, mode);
	if (out >= 0) {
		while ((n = read(in, buf, cap)) > 0)
			if (write_all(out, buf, n) < 0) {
				n = -1;
				break;
			}
		if (close(out) < 0)
			n = -1;
	}
	close(in);
	return n < 0 ? -1 : 0;
}

static int short_lower(const char *path)
{
	const char *b = strrchr(path, '/'), *dot = NULL, *p;
	char dir[XLINE + 8];
	struct statvfs sv;
	int lower = 0;

	b = b ? b + 1 : path;
	for (p = b; *p; p++) {
		if (*p == '.') {
			if (dot || p == b)
				return 0;
			dot = p;
		} else if (*p >= 'a' && *p <= 'z')
			lower = 1;
		else if ((*p >= 'A' && *p <= 'Z') || (unsigned char)*p >= 0x80 || strchr(" +,;=[]", *p))
			return 0;
	}
	if (!lower || (dot ? dot - b : p - b) > 8 || (dot && p - dot - 1 > 3))
		return 0;
	if (b == path)
		snprintf(dir, sizeof(dir), ".");
	else
		snprintf(dir, sizeof(dir), "%.*s", (int)(b - path), path);
	return statvfs(dir, &sv) == 0 && !strncmp(sv.f_basetype, "dos", 3);
}

static void xpush(struct chan *c, char *args, uint8_t *buf, size_t have)
{
	char tmp[XLINE + 8], err[XLINE + 128];
	unsigned long size, want;
	uint32_t crc = 0, got = 0, rcrc, rsize;
	unsigned mode;
	struct stat st;
	char *path;
	uint8_t *big, *wb;
	size_t cap, fill;
	int fd, direct, inplace;

	err[0] = 0;
	size = strtoul(args, &args, 10);
	want = strtoul(args, &args, 10);
	mode = strtoul(args, &args, 8) & 07777;
	while (*args == ' ')
		args++;
	path = args;
	if (!*path || !mode) {
		xreply(c, "error 0 0 usage: push <size> <cksum> <octal mode> <path>\n");
		return;
	}
	direct = stat(path, &st) == 0 && !S_ISREG(st.st_mode);
	inplace = !direct && short_lower(path);
	snprintf(tmp, sizeof(tmp), "%s%s", path, direct || inplace ? "" : ".part");
	if (inplace)
		unlink(path);
	fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, mode);
	if (fd < 0) {
		xreply(c, "error 0 0 %s: %s\n", tmp, strerror(errno));
		return;
	}
	big = malloc(XPUSH);
	wb = big ? big : buf;
	cap = big ? XPUSH : XBUF;
	fill = have < size ? have : size;
	if (big)
		memcpy(big, buf, fill);
	crc = cksum_update(crc, wb, fill);
	got = fill;
	for (;;) {
		ssize_t n;

		if (fill && (fill == cap || got == size)) {
			if (!err[0] && write_all(fd, wb, fill) < 0)
				snprintf(err, sizeof(err), "write %s: %s", tmp, strerror(errno));
			fill = 0;
		}
		if (got == size)
			break;
		n = read(c->xin, wb + fill, size - got < cap - fill ? size - got : cap - fill);
		if (n <= 0)
			break;
		crc = cksum_update(crc, wb + fill, n);
		fill += n;
		got += n;
	}
	if (fill && !err[0] && write_all(fd, wb, fill) < 0)
		snprintf(err, sizeof(err), "write %s: %s", tmp, strerror(errno));
	if (!err[0] && !direct && fsync(fd) < 0 && errno == EIO)
		snprintf(err, sizeof(err), "fsync %s: %s", tmp, strerror(errno));
	if (close(fd) < 0 && !err[0])
		snprintf(err, sizeof(err), "close %s: %s", tmp, strerror(errno));
	crc = cksum_final(crc, got);
	if (!err[0] && got < size)
		snprintf(err, sizeof(err), "short: %lu of %lu bytes", (unsigned long)got, size);
	if (!err[0] && crc != want)
		snprintf(err, sizeof(err), "checksum %lu, want %lu", (unsigned long)crc, want);
	if (!err[0] && !direct) {
		if (crc_file(tmp, wb, cap, &rcrc, &rsize) < 0)
			snprintf(err, sizeof(err), "read back %s: %s", tmp, strerror(errno));
		else if (rcrc != crc || rsize != got)
			snprintf(err, sizeof(err), "read back %s: %lu %lu, written %lu %lu", tmp, (unsigned long)rcrc,
				 (unsigned long)rsize, (unsigned long)crc, (unsigned long)got);
	}
	if (!err[0] && !direct) {
		chmod(tmp, mode);
		if (!inplace && rename(tmp, path) < 0 && (unlink(path), rename(tmp, path) < 0)) {
			if (copy_file(tmp, path, mode, wb, cap) < 0)
				snprintf(err, sizeof(err), "copy %s: %s", tmp, strerror(errno));
			else if (crc_file(path, wb, cap, &rcrc, &rsize) < 0 || rcrc != crc || rsize != got)
				snprintf(err, sizeof(err), "copy %s: read back differs", tmp);
			if (err[0])
				unlink(path);
		}
	}
	if (!direct && (err[0] || !inplace))
		unlink(tmp);
	free(big);
	if (err[0])
		xreply(c, "error %lu %lu %s\n", (unsigned long)crc, (unsigned long)got, err);
	else
		xreply(c, "ok %lu %lu\n", (unsigned long)crc, (unsigned long)got);
}

static void xpull(struct chan *c, const char *path, uint8_t *buf)
{
	uint32_t crc = 0, size = 0;
	int fd = open(path, O_RDONLY), status = 0;
	ssize_t n;

	if (fd < 0) {
		status = errno;
		xtrailer(c, status, 0, 0, strerror(status));
		return;
	}
	while ((n = read(fd, buf, XBUF)) > 0) {
		if (write_all(c->xout, buf, n) < 0)
			break;
		crc = cksum_update(crc, buf, n);
		size += n;
	}
	if (n < 0)
		status = errno;
	close(fd);
	xtrailer(c, status, crc, size, status ? strerror(status) : "");
}

static void xexec(struct chan *c, char *cmd, uint8_t *buf)
{
	static char ksh[] = "ksh", opt_c[] = "-c";
	char *argv[4];
	uint32_t crc = 0, size = 0;
	int p[2], map[3], nul, group, st = 0, gone = 0;
	pid_t pid;
	ssize_t n;

	nul = open("/dev/null", O_RDONLY);
	if (nul < 0 || pipe(p) < 0) {
		if (nul >= 0)
			close(nul);
		xtrailer(c, 126, 0, 0, strerror(errno));
		return;
	}
	fcntl(p[0], F_SETFD, FD_CLOEXEC);
	map[0] = nul;
	map[1] = map[2] = p[1];
	argv[0] = ksh;
	argv[1] = opt_c;
	argv[2] = cmd;
	argv[3] = NULL;
	pid = spawn_ksh(argv, map, &group);
	close(nul);
	close(p[1]);
	if (pid <= 0) {
		close(p[0]);
		xtrailer(c, 126, 0, 0, "spawn /bin/ksh failed");
		return;
	}
	pthread_mutex_lock(&chan_lock);
	c->xpid = group ? -pid : pid;
	pthread_mutex_unlock(&chan_lock);
	while ((n = read(p[0], buf, XBUF)) != 0) {
		if (n < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		if (!gone && write_all(c->xout, buf, n) < 0) {
			gone = 1;
			kill(group ? -pid : pid, SIGKILL);
		}
		crc = cksum_update(crc, buf, n);
		size += n;
	}
	close(p[0]);
	while (waitpid(pid, &st, 0) < 0 && errno == EINTR)
		;
	pthread_mutex_lock(&chan_lock);
	c->xpid = 0;
	pthread_mutex_unlock(&chan_lock);
	xtrailer(c, WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st), crc, size, "");
}

static void *xfer_main(void *arg)
{
	struct chan *c = arg;
	uint8_t *buf = malloc(XBUF);
	size_t have = 0;
	char *line, *nl = NULL;

	while (buf && !nl && have < XLINE) {
		ssize_t n = read(c->xin, buf + have, XLINE - have);

		if (n <= 0)
			break;
		have += n;
		nl = memchr(buf, '\n', have);
	}
	if (buf && nl) {
		size_t len = (uint8_t *)nl - buf;

		line = malloc(len + 1);
		if (line) {
			memcpy(line, buf, len);
			line[len] = 0;
			have -= len + 1;
			memmove(buf, nl + 1, have);
			logmsg("xfer: %.200s", line);
			if (!strncmp(line, "push ", 5))
				xpush(c, line + 5, buf, have);
			else if (!strncmp(line, "pull ", 5))
				xpull(c, line + 5, buf);
			else if (!strncmp(line, "exec ", 5))
				xexec(c, line + 5, buf);
			else
				xreply(c, "error 0 0 unknown request; push <size> <cksum> <mode> <path> | pull <path> | exec <command>\n");
			free(line);
		}
	} else if (have)
		xreply(c, "error 0 0 no request line\n");
	close(c->xin);
	close(c->xout);
	free(buf);
	return NULL;
}

static int open_xfer(struct chan *c)
{
	pthread_attr_t attr;
	int in[2], out[2], rc;

	if (pipe(in) < 0)
		return -1;
	if (pipe(out) < 0) {
		close(in[0]);
		close(in[1]);
		return -1;
	}
	own_fd(in[0], 0);
	own_fd(in[1], 1);
	own_fd(out[0], 1);
	own_fd(out[1], 0);
	c->xin = in[0];
	c->xout = out[1];
	c->rfd = out[0];
	c->wfd = in[1];
	pthread_attr_init(&attr);
	pthread_attr_setstacksize(&attr, 65536);
	rc = pthread_create(&c->xt, &attr, xfer_main, c);
	pthread_attr_destroy(&attr);
	if (rc != 0) {
		close(in[0]);
		close(in[1]);
		close(out[0]);
		close(out[1]);
		return -1;
	}
	return 0;
}

int chan_open(void *ctx, const char *dest, int *rfd, int *wfd)
{
	const struct adb_service *s = adb_service_find(services, nservices, dest);
	struct chan *c;
	int h, rc;

	(void)ctx;
	if (!s)
		return -1;
	h = alloc_chan();
	if (h < 0) {
		logmsg("%s: all %d channels busy", dest, MAX_CHANS);
		return -1;
	}
	c = &chans[h];
	c->kind = s->kind;
	if (s->kind == ADB_SVC_PTY)
		rc = open_pty(c);
	else if (s->kind == ADB_SVC_SH)
		rc = open_sh(c);
	else if (s->kind == ADB_SVC_XFER)
		rc = open_xfer(c);
	else
		rc = open_tcp(c, s->target);
	if (rc < 0) {
		c->used = 0;
		return -1;
	}
	*rfd = c->rfd;
	*wfd = c->wfd;
	return h;
}

int chan_socket(int sock)
{
	int h = alloc_chan();

	if (h < 0) {
		logmsg("forward: all %d channels busy", MAX_CHANS);
		return -1;
	}
	own_fd(sock, 1);
	chans[h].kind = ADB_SVC_TCP;
	chans[h].rfd = chans[h].wfd = chans[h].sock = sock;
	return h;
}

static void kill_chan(struct chan *c)
{
	if (c->pid > 0)
		kill(c->group ? -c->pid : c->pid, SIGKILL);
	pthread_mutex_lock(&chan_lock);
	if (c->xpid)
		kill(c->xpid, SIGKILL);
	pthread_mutex_unlock(&chan_lock);
}

void chan_shut(void *ctx, int h)
{
	struct chan *c = &chans[h];

	(void)ctx;
	if (c->kind == ADB_SVC_PTY)
		kill_chan(c);
	else if (c->sock >= 0)
		shutdown(c->sock, SHUT_WR);
	else if (c->wfd >= 0) {
		close(c->wfd);
		c->wfd = -1;
	}
}

void chan_stop(void *ctx, int h)
{
	(void)ctx;
	if (chans[h].sock >= 0)
		shutdown(chans[h].sock, SHUT_RDWR);
	kill_chan(&chans[h]);
}

void chan_reap(void *ctx, int h)
{
	struct chan *c = &chans[h];

	(void)ctx;
	if (c->kind != ADB_SVC_XFER)
		kill_chan(c);
	if (c->pid > 0)
		waitpid(c->pid, NULL, 0);
	if (c->wfd >= 0 && c->wfd != c->rfd)
		close(c->wfd);
	if (c->rfd >= 0)
		close(c->rfd);
	if (c->kind == ADB_SVC_XFER)
		pthread_join(c->xt, NULL);
	pthread_mutex_lock(&chan_lock);
	c->used = 0;
	pthread_mutex_unlock(&chan_lock);
}


void chan_services(const struct adb_service *s, int n)
{
	services = s;
	nservices = n;
}
