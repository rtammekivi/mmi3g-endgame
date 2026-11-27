#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/iomsg.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include "trace.h"
#include "device.h"

__asm__(".hidden mlb_rx_thread");

void mlb_rx_thread(THREAD *t, void *arg)
{
	DEVICE *dev = arg;
	struct _pulse pulse;
	int chid, coid, ret, armed;
	EVENT *ev;

	armed = 0;
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Rx thread started");
	chid = threadCreateChannel(0);
	coid = threadConnectToChannel(chid);
	ev = threadCreateEvent(coid, dev->cfg.priority);
	if (ev == NULL) {
		TRACE_LOG(_SLOG_ERROR, "devn-mlb: Can't create rx event");
		return;
	}
	threadCreateTerminationEvent(t, coid, 30);
	threadSetState(t, THREAD_STATE_RUNNING);
	for (;;) {
		while (!armed) {
			ret = ionotify(dev->rx_fd, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_INPUT, &ev->ev);
			if (ret == -1) {
				TRACE_LOG(_SLOG_ERROR, "devn-mlb: 'ionotify' error ('%s')", strerror(errno));
				mlb_deregister(dev);
				return;
			}
			if (ret == 0)
				armed = 1;
			else if (mlb_rx_process(dev) == -1) {
				mlb_deregister(dev);
				return;
			}
		}
		ret = threadWaitForEvents(t, chid, &pulse, 0);
		if (ret == 0) {
			if (pulse.code == ev->ev.sigev_code) {
				if (mlb_rx_process(dev) == -1) {
					mlb_deregister(dev);
					break;
				}
				armed = 0;
			}
		} else {
			if (ret != EINTR)
				TRACE_LOG(_SLOG_ERROR, "devn-mlb: Error in waiting for rx pulse");
			break;
		}
	}
	threadSetState(t, THREAD_STATE_TERMINATING);
	threadDisconnectFromChannel(coid);
	threadDestroyChannel(chid);
	threadDestroyEvent(ev);
	TRACE_LOG(_SLOG_INFO, "devn-mlb: Rx thread terminated");
}
