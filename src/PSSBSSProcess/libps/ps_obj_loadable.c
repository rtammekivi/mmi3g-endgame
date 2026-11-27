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

int ps_obj_loadable(ps_handle_t *hdl, unsigned flags)
{
	PObjLoadableMsg msg;
	int reply;

	pthread_mutex_lock(&_ps_mutex);
	if (_ps_conn == NULL || _ps_conn->fd == -1 || hdl == NULL) {
		errno = EBADF;
		goto fail;
	}
	msg.type = 0x5007;
	msg.objid = hdl->objid;
	msg.instance = hdl->instance;
	msg.handle = hdl->handle;
	msg.flags = flags;
	errno = 0;
	MsgSend(_ps_conn->fd, &msg, sizeof msg, &reply, sizeof reply);
	if (reply == 0) {
		pthread_mutex_unlock(&_ps_mutex);
		return 0;
	}
fail:
	pthread_mutex_unlock(&_ps_mutex);
	return -1;
}
