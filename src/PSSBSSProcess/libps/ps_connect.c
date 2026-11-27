/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <ps/ps.h>
#include <ps/psm_msg.h>

struct ps_conn {
	int fd;
	int refs;
};

pthread_mutex_t _ps_mutex = PTHREAD_MUTEX_INITIALIZER;
struct ps_conn *_ps_conn = NULL;

int _ps_connect(void)
{
	if (_ps_conn == NULL) {
		if ((_ps_conn = malloc(sizeof _ps_conn)) == NULL) {
			errno = ENOMEM;
			return -1;
		}
		_ps_conn->fd = -1;
		_ps_conn->refs = 0;
	}
	if (_ps_conn->fd == -1) {
		if ((_ps_conn->fd = open(PSMDEV, O_RDONLY)) < 0) {
			free(_ps_conn);
			_ps_conn = NULL;
			return -1;
		}
	}
	return 0;
}

int _ps_disconnect(void)
{
	if (_ps_conn != NULL && _ps_conn->fd != -1 && _ps_conn->refs == 0) {
		close(_ps_conn->fd);
		_ps_conn->fd = -1;
		free(_ps_conn);
		_ps_conn = NULL;
	}
	return 0;
}
