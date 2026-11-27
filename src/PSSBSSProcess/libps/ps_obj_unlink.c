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
extern int _ps_connect(void);
extern int _ps_disconnect(void);

int ps_obj_unlink(ps_objid_t *objid, uint32_t instance, unsigned flags)
{
	PObjUnlinkMsg msg;
	int reply;
	int ret;

	if (objid == NULL) {
		errno = EINVAL;
		return 0;
	}
	pthread_mutex_lock(&_ps_mutex);
	if ((ret = _ps_connect()) < 0) {
		pthread_mutex_unlock(&_ps_mutex);
		return -1;
	}
	_ps_conn->refs++;
	msg.type = 0x5002;
	msg.objid = *objid;
	msg.instance = instance;
	msg.flags = flags;
	errno = 0;
	ret = MsgSend(_ps_conn->fd, &msg, sizeof msg, &reply, sizeof reply);
	_ps_conn->refs--;
	_ps_disconnect();
	if (ret != 0) {
		pthread_mutex_unlock(&_ps_mutex);
		return -1;
	}
	pthread_mutex_unlock(&_ps_mutex);
	return 0;
}
