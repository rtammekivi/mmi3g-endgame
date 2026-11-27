/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <ps/ps.h>
#include <ps/psm_msg.h>

struct ps_conn {
	int fd;
	int refs;
};

extern pthread_mutex_t _ps_mutex;
extern struct ps_conn *_ps_conn;
extern int _ps_disconnect(void);

int ps_obj_close(ps_handle_t *hdl, unsigned flags)
{
	PObjCloseMsg msg;
	int reply;

	pthread_mutex_lock(&_ps_mutex);
	if (_ps_conn == NULL || _ps_conn->fd == -1 || hdl == NULL) {
		errno = EBADF;
		goto fail;
	}
	msg.type = 0x5001;
	msg.objid = hdl->objid;
	msg.instance = hdl->instance;
	msg.handle = hdl->handle;
	msg.flags = flags;
	errno = 0;
	if (MsgSend(_ps_conn->fd, &msg, sizeof msg, &reply, sizeof reply) != 0) {
fail:
		pthread_mutex_unlock(&_ps_mutex);
		return -1;
	}
	_ps_conn->refs--;
	_ps_disconnect();
	pthread_mutex_unlock(&_ps_mutex);
	return 0;
}
