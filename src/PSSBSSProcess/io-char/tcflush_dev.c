/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void tti_unpage(TTYDEV *dev);

int tcflush_dev(TTYDEV *dev, int queue)
{
	int status = EINVAL;

	queue &= ~0x10000000;
	if (queue == TCIFLUSH || queue == TCIOFLUSH) {
		status = EOK;
		dev_lock(dev);
		dev->ibuf.cnt = 0;
		dev->ibuf.tail = dev->ibuf.head;
		dev->cbuf.cnt = 0;
		dev->cbuf.tail = dev->cbuf.head = dev->cbuf.buff;
		dev_unlock(dev);
		dev->fwdcnt = 0;
		tti_unpage(dev);
	}
	if (queue == TCOFLUSH || queue == TCIOFLUSH) {
		status = EOK;
		dev_lock(dev);
		dev->obuf.cnt = 0;
		dev->obuf.tail = dev->obuf.head;
		dev_unlock(dev);
	}
	return status;
}
