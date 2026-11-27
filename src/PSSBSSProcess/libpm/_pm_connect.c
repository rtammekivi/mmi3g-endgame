/* cflags: -gcc=nto2.95 -O -fno-function-cse */
#include <errno.h>
#include <fcntl.h>
#include <share.h>
#include <stdlib.h>
#include <sys/iomsg.h>
#include <sys/pm.h>
#include <sys/stat.h>

int _pm_connect(const char *name, int flags, mode_t mode, void *extra, int extra_len, void *response, int response_len)
{
	char *path;
	int fd;

	if (mode) {
		if (!(mode & S_IFMT))
			mode |= S_IFNAM;
		if ((mode & S_IFMT) != S_IFDIR && (mode & S_IFMT) != S_IFNAM) {
			errno = EINVAL;
			return -1;
		}
	}
	if ((path = _pm_pathname(name)) == NULL)
		return -1;
	fd = _connect(_NTO_SIDE_CHANNEL, path, mode, flags, SH_DENYNO, extra ? _IO_CONNECT_COMBINE : _IO_CONNECT_OPEN,
		0, _IO_FLAG_RD | _IO_FLAG_WR, _FTYPE_ANY, 0, extra_len, extra, response_len, response, 0);
	free(path);
	return fd;
}
