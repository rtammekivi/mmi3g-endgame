#include "iomedia.h"

__SRCVERSION("events.c $Rev: 153156 $");

static int readx(int fd, void *buf, size_t nbytes, unsigned xtype)
{
    struct _io_read msg;

    msg.type = _IO_READ;
    msg.combine_len = sizeof msg;
    msg.nbytes = nbytes;
    msg.xtype = xtype;
    msg.zero = 0;
    return MsgSend(fd, &msg, sizeof msg, buf, nbytes);
}

int iom_read_events(int gfd, void *buf, size_t size, const struct sigevent *event)
{
    int n;

    if (event == NULL || event->sigev_notify == SIGEV_UNBLOCK) {
        n = readx(gfd, buf, size, _IO_XFLAG_BLOCK);
    } else {
        for (;;) {
            if ((n = readx(gfd, buf, size, _IO_XFLAG_NONBLOCK)) >= 0 || errno != EAGAIN)
                break;
            if ((n = ionotify(gfd, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_INPUT, event)) != _NOTIFY_COND_INPUT)
                break;
        }
    }
    return n;
}
