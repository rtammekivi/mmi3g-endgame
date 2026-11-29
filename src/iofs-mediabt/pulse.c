#include <sys/dispatch.h>
#include "mediabt.h"

static int iofsmediabt_pulse(message_context_t *ctp, int code, unsigned flags, void *handle) __attribute__((used));

static int iofsmediabt_pulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
	struct mediabt_dev *dev = handle;

#line 1721
	wms_log(dev, 7, __FUNCTION__, __LINE__, "iofsmediabt: notifying");
	if (dev->playback != 0)
		iofsmediabt_control_notify(dev->playback);
	return 0;
}
