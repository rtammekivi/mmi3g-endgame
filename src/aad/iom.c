#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/iomsg.h>
#include <sys/neutrino.h>
#include <unistd.h>

#include "iom.h"

static int dc(int fd, int dcmd, void *data, size_t n, int *info)
{
	int rc = devctl(fd, dcmd, data, n, info);

	if (rc != EOK) {
		errno = rc;
		return -1;
	}
	return 0;
}

int iom_create_graph(const char *type, const char *name, int flags)
{
	char path[1024];
	int fd, oflags, one = 1;

	if (type[0] == '/')
		snprintf(path, sizeof(path), "%s/%s", type, name);
	else
		snprintf(path, sizeof(path), "%s%s/%s", "/dev/io-media/graphs/", type, name);

	oflags = (flags & 4) ? O_WRONLY : O_RDWR;
	if (!(flags & 1))
		oflags |= O_CREAT | O_EXCL;
	fd = open(path, oflags, 0644);
	if (fd < 0)
		return -1;
	fcntl(fd, F_SETFD, fcntl(fd, F_GETFD) | FD_CLOEXEC);
	if (!(flags & 2) && dc(fd, IOM_DCMD_CREATE_INIT, &one, sizeof(one), NULL) < 0) {
		int e = errno;

		close(fd);
		errno = e;
		return -1;
	}
	return fd;
}

int iom_attach_input(int fd, const char *url, uint64_t fid)
{
	iov_t iov[2];
	int rc;

	iov[0].iov_base = &fid;
	iov[0].iov_len = sizeof(fid);
	iov[1].iov_base = (void *)url;
	iov[1].iov_len = strlen(url) + 1;
	rc = devctlv(fd, IOM_DCMD_ATTACH_INPUT, 2, 0, iov, iov, NULL);
	if (rc != EOK) {
		errno = rc;
		return -1;
	}
	return 0;
}

int iom_attach_output(int fd, const char *name)
{
	int info = 0;

	if (dc(fd, IOM_DCMD_ATTACH_OUTPUT, (void *)name, strlen(name) + 1, &info) < 0)
		return -1;
	return info;
}

int iom_play(int fd)
{
	return dc(fd, IOM_DCMD_PLAY, NULL, 0, NULL);
}

int iom_stop(int fd)
{
	return dc(fd, IOM_DCMD_STOP, NULL, 0, NULL);
}

int iom_get_status(int fd, void *buf)
{
	return dc(fd, IOM_DCMD_GET_STATUS, buf, IOM_STATUS_SIZE, NULL);
}

int iom_get_time(int fd, void *buf)
{
	return dc(fd, IOM_DCMD_GET_TIME, buf, IOM_TIME_SIZE, NULL);
}

int iom_get(int fd, int dcmd, void *buf, int n)
{
	return dc(fd, dcmd, buf, n, NULL);
}

int iom_set(int fd, int dcmd, const void *buf, int n)
{
	return dc(fd, dcmd, (void *)buf, n, NULL);
}

int iom_read_events_nb(int fd, void *buf, int n)
{
	struct _io_read msg;

	memset(&msg, 0, sizeof(msg));
	msg.type = _IO_READ;
	msg.combine_len = sizeof(msg);
	msg.nbytes = n;
	msg.xtype = _IO_XFLAG_NONBLOCK;
	return MsgSend(fd, &msg, sizeof(msg), buf, n);
}
