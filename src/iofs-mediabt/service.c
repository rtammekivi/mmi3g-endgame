#line 1 "subsystem\\WICOME\\tools\\iofsmediabt\\src\\gcfstub.c"
#include "mediabt.h"

static int timerCallback(void) __asm__("FUN_00009758");

int send_Msg(char *msg)
{
	return sss_write(fildes, msg, StarRec_PAL_strlen(msg));
}

void sendInfoGCF(char *msg)
{
	char buf[256] = "";

	StarRec_PAL_strcat(buf, infoCALLMsg);
	StarRec_PAL_strcat(buf, msg);
	StarRec_PAL_strcat(buf, "' ;");
	send_Msg(buf);
}

int IOFSMedia_BT_regS(void)
{
	err_result = sss_write(fildes, regSMsg, StarRec_PAL_strlen(regSMsg));
	if (err_result == 0) {
#line 2135
		wms_log(0, 2, __FUNCTION__, __LINE__, "Can not write register Service IOFSMediaBT. ");
		return err_result;
	}
	err_result = sss_write(fildes, regAMsg, StarRec_PAL_strlen(regAMsg));
	if (err_result == 0) {
#line 2143
		wms_log(0, 2, __FUNCTION__, __LINE__, "Can not Write Message REGISTER ADDRESS (regAMsg) ");
		return err_result;
	}
	err_result = sss_write(fildes, regFMsg, StarRec_PAL_strlen(regFMsg));
	if (err_result == 0) {
#line 2151
		wms_log(0, 2, __FUNCTION__, __LINE__, "Can not close Registration ");
		return err_result;
	}
	return err_result;
}

void startTimer(void)
{
	timErr = StarRec_PAL_TimerStart(timer, 10000, timerCallback, 0, timerID);
	if (timErr != 0) {
#line 2169
		wms_log(0, 2, __FUNCTION__, __LINE__, "Could not Start the Timer.");
	}
}

void stopTimer(void)
{
	timErr = StarRec_PAL_TimerStop(timer, timID);
	if (timErr != 0) {
#line 2178
		wms_log(0, 2, __FUNCTION__, __LINE__, "Could not Strop the Timer.");
	}
}

int IOFSMedia_BT_init(void)
{
	int ret = -1;

	sem_init(&gSemaResponse, 0, 0);
	sem_init(&gSemaParseRespReady, 0, 0);
	tm.tv_sec = 20;
	pRespGcfString = internStarRec_PAL_calloc(1, 0x4000);
	if (pRespGcfString == 0) {
#line 2215
		wms_log(0, 2, __FUNCTION__, __LINE__, "Could not allocate memory for the reader thread buffer.");
		return -1;
	}
	pTempFileNameBuffer = internStarRec_PAL_calloc(1, 0x4000);
	if (pTempFileNameBuffer == 0) {
#line 2221
		wms_log(0, 2, __FUNCTION__, __LINE__, "Could not allocate memory for the file name buffer.");
		return -1;
	}
	lastDevice = internStarRec_PAL_malloc(sizeof *lastDevice);
	timerID = &timID;
	timErr = StarRec_PAL_TimerInitializeTiming();
	if (timErr != 0) {
#line 2230
		wms_log(0, 2, __FUNCTION__, __LINE__, "Timer Module could not be initialized. Could not establish connection to SAS start of IOFSMedia_BT fail.");
		return -1;
	}
	timErr = StarRec_PAL_TimerInit(&timer, 10000);
	fildes = sss_open("dev/scp_pss", 0);
	if (fildes == 0) {
		err_result = sss_errorno(0, &tserr);
#line 2238
		wms_log(0, 2, __FUNCTION__, __LINE__, "Cannot open a connection to 'dev/scp_pss' retrying...to connect");
	}
	if (fildes != 0) {
		resp = internStarRec_PAL_malloc(0x4000);
		ret = IOFSMedia_BT_regS();
	} else {
#line 2254
		wms_log(0, 2, __FUNCTION__, __LINE__, "Could not establish connection to SAS start of IOFSMedia_BT fail.");
	}
	return ret;
}
