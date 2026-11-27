/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

void iochar_send_event(TTYDEV *dev)
{
	dev_lock(dev);
	if ((dev->flags & EVENT_QUEUED) == 0) {
		ttyctrl.event_queue[ttyctrl.num_events++] = dev;
		atomic_set(&dev->flags, EVENT_QUEUED);
		dev_unlock(dev);
		MsgSendPulse(ttyctrl.event.sigev_coid, ttyctrl.event.sigev_priority, ttyctrl.event.sigev_code, 0);
	} else
		dev_unlock(dev);
}
