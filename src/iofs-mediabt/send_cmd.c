#include <inttypes.h>
#include <sys/neutrino.h>
#include "mediabt.h"

int waitResponse(int sec)
{
	uint64_t timeout;
	int ret;
	int result;

	clock_gettime(CLOCK_MONOTONIC, &tm);
	tm.tv_sec += sec;
	timeout = timespec2nsec(&tm);
	if (TimerTimeout(CLOCK_MONOTONIC, TIMER_ABSTIME | _NTO_TIMEOUT_SEM, NULL, &timeout, NULL) == -1)
		ret = -1;
	else
		ret = SyncSemWait((sync_t *)&gSemaResponse, 0);
	if (ret != 0) {
		currentCallId = 0;
		result = -1;
	} else {
		result = 0;
	}
	return result;
}

int send_CMD(struct mediabt_dev *dev, int cmd, void *data, int nbytes, int wait)
{
	int ret = 0;

	pthread_mutex_lock(&dev->bt->mutex);
	if (startActivated) {
		if (dev) {
			devctlData = data;
			devctlNBytes = nbytes;
			ret = create_GCFCommand_CALL(dev, cmd);
			if (ret != -1) {
				if (wait)
					ret = waitResponse(30);
			}
		}
	}
	pthread_mutex_unlock(&dev->bt->mutex);
	return ret;
}
