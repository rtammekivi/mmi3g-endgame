/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <stdlib.h>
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
extern int _ps_connect(void);

ps_handle_t *ps_obj_open(ps_objid_t *objid, uint32_t instance, size_t size, void *options, unsigned flags)
{
	PObjOpenMsg msg;
	char *handle;
	ps_handle_t *hdl;
	int ret;

	if (objid == NULL) {
		errno = EINVAL;
		return NULL;
	}
	pthread_mutex_lock(&_ps_mutex);
	if ((ret = _ps_connect()) < 0) {
		if (ret == -1)
			errno = ESRCH;
		goto fail;
	}
	msg.type = 0x5000;
	msg.objid = *objid;
	msg.instance = instance;
	msg.flags = flags;
	msg.size = size;
	errno = 0;
	if (MsgSend(_ps_conn->fd, &msg, sizeof msg, &handle, sizeof handle) != 0) {
fail:
		pthread_mutex_unlock(&_ps_mutex);
		return NULL;
	}
	hdl = malloc(sizeof *hdl);
	hdl->handle = handle;
	hdl->objid = *objid;
	hdl->instance = instance;
	_ps_conn->refs++;
	pthread_mutex_unlock(&_ps_mutex);
	return hdl;
}
