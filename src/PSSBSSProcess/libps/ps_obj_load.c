/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <ps/ps.h>
#include <ps/psm_msg.h>

struct ps_conn {
	int fd;
	int refs;
};

extern pthread_mutex_t _ps_mutex;
extern struct ps_conn *_ps_conn;

size_t ps_obj_load(ps_handle_t *hdl, void *buffer, size_t size, unsigned flags)
{
	PObjLoadMsg msg;
	iov_t iov[2];
	size_t ret = 0;

	pthread_mutex_lock(&_ps_mutex);
	if (_ps_conn == NULL || _ps_conn->fd == -1 || hdl == NULL) {
		errno = EBADF;
		goto fail;
	}
	msg.type = 0x5005;
	msg.objid = hdl->objid;
	msg.instance = hdl->instance;
	msg.flags = flags;
	msg.size = size;
	msg.handle = hdl->handle;
	SETIOV(&iov[0], buffer, size);
	SETIOV(&iov[1], &ret, sizeof ret);
	if (MsgSendsv(_ps_conn->fd, &msg, sizeof msg, iov, 2) != 0) {
fail:
		pthread_mutex_unlock(&_ps_mutex);
		return -1;
	}
	pthread_mutex_unlock(&_ps_mutex);
	return ret;
}
