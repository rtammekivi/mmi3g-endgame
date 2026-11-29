#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

void IOFSMedia_BT_shutdown(void)
{
	struct media_device *device;

	internStarRec_PAL_free(pRespGcfString);
	thread_shutdown = 0;
	timErr = StarRec_PAL_TimerUninitializeTiming();
	while ((device = lastDevice) != &medialist) {
		lastDevice = lastDevice->prev;
		internStarRec_PAL_free(device);
	}
	if (timErr != 0) {
#line 2268
		wms_log(0, 2, __FUNCTION__, __LINE__, "Timer Could not be Uninitialized.");
	}
#line 2270
	wms_log(0, 5, __FUNCTION__, __LINE__, "Deinitialization of ReaderThread\n");
	tError = StarRec_PAL_ThreadWait(thrd, &ThreadExitCode);
	if (tError != 0) {
#line 2275
		wms_log(0, 2, __FUNCTION__, __LINE__, "ERROR: ExportChannel_Stop() StarRec_PAL_ThreadWait() RemoteWriteThread failed.");
		PAL_ASSERT(0);
	}
	err_result = StarRec_PAL_ThreadDeInit(&thrd);
	if (err_result != 0) {
#line 2282
		wms_log(0, 2, __FUNCTION__, __LINE__, "Cann not Deinit ReaderThread");
		PAL_ASSERT(0);
	}
	err_result = sss_close(fildes);
	if (err_result == 0) {
#line 2289
		wms_log(0, 2, __FUNCTION__, __LINE__, "Can not close connection ");
	} else {
#line 2294
		wms_log(0, 2, __FUNCTION__, __LINE__, "Operation Close Connection was succed");
	}
}
