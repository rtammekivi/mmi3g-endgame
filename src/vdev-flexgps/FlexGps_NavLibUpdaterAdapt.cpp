#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "navlibs.h"

extern "C" {
#include "flexgps.h"
int DbgLvlOutput(int fd, int lvl, const char *fmt, va_list ap) __asm__("FUN_08040220");
int FlexGPS_Timestamp(void);
int FlexGPS_Tx(const char *buf, int len);
void FlexGPS_ChangeGPS_SIO_Baudrate(int baud, char parity);
int FlexGPS_get_GPS_SIO_TxBuffAnzZeichen(void);
int FlexGPS_get_GPS_SIO_TxBuffSize(void);
void GpsDecAdapt_SetPlainMode(int on);
int GpsDecAdapt_GetPlainData(unsigned short *data);
}

class CFlexGpsUpdaterDebug : public Util::GenericDebugOutput {
public:
    virtual void print(int lvl, const char *fmt, ...);
};

void CFlexGpsUpdaterDebug::print(int lvl, const char *fmt, ...)
{
    char buf[244];
    va_list ap;

    va_start(ap, fmt);
    sprintf(buf, "FlexGPS NavLibUpd: t=%ld ", (long)(FlexGPS_Timestamp() - g_FlexGPS.startTime));
    strncat(buf, fmt, 200);
    DbgLvlOutput(DbgFd, DbgLvlInfo + 1, buf, ap);
}

class CFlexGps_NavLibUpdater : public Sensors::GpsUpdateAdapter {
public:
    CFlexGps_NavLibUpdater();
    virtual int getTime();
    virtual void setPlainMode(int on);
    virtual int getPlainData(unsigned short *data);
    virtual int getTxBuffCount();
    virtual int getTxBuffSize();
    virtual void changeBaudrate(int baud, char parity);
    virtual void resetGps();
    virtual void enableFlash(int on);
    virtual void sendData(const char *buf, int len);

private:
    CFlexGpsUpdaterDebug m_dbg;
};

CFlexGps_NavLibUpdater::CFlexGps_NavLibUpdater()
{
}

int CFlexGps_NavLibUpdater::getTime()
{
    return FlexGPS_Timestamp();
}

void CFlexGps_NavLibUpdater::changeBaudrate(int baud, char parity)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater: ChgSH3_Baudr(%d, 0x%X)\n", baud, parity);
    FlexGPS_ChangeGPS_SIO_Baudrate(baud, parity);
}

void CFlexGps_NavLibUpdater::resetGps()
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater: GPSReset\n");
}

void CFlexGps_NavLibUpdater::enableFlash(int on)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater: EnableFlash(%d)\n", on);
}

void CFlexGps_NavLibUpdater::sendData(const char *buf, int len)
{
    int ret = FlexGPS_Tx(buf, len);
    if (ret != len)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NLU:SendDataToGps $ERR: ret =  %u, AnzSoll = %d\n", ret, len);
}

int CFlexGps_NavLibUpdater::getTxBuffCount()
{
    return FlexGPS_get_GPS_SIO_TxBuffAnzZeichen();
}

int CFlexGps_NavLibUpdater::getTxBuffSize()
{
    return FlexGPS_get_GPS_SIO_TxBuffSize();
}

int CFlexGps_NavLibUpdater::getPlainData(unsigned short *data)
{
    int ret = GpsDecAdapt_GetPlainData(data);
    if (*data != 0)
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater: PlainData(%d)\n", *data);
    return ret;
}

void CFlexGps_NavLibUpdater::setPlainMode(int on)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater: SetPlainMode(%d)\n", on);
    GpsDecAdapt_SetPlainMode(on);
}

static Sensors::GpsUpdater *s_pUpdater;
static CFlexGps_NavLibUpdater *s_pAdapter;

extern "C" int FlexGps_NavLibUpdaterAdapt_init(void)
{
    static Sensors::GpsUpdater updater;
    s_pUpdater = &updater;
    static CFlexGps_NavLibUpdater adapter;
    s_pAdapter = &adapter;
    static CFlexGpsUpdaterDebug debug;
    updater.setAdapter(s_pAdapter);
    updater.setDebugOutput(&debug);
    return 0;
}

extern "C" void NLUpdAdapt_GpsUpdateStart(FlexGPS_UpdateInfo *info, int arg)
{
    if (info == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NLUpdAdapt_GpsUpdateStart $ERR NULL-Ptr call\n");
        return;
    }
    s_pUpdater->start(info->pLoader, info->loaderLen, info->pFirmware, info->firmwareLen, arg);
}

extern "C" void NLUpdAdapt_SetBaudrate(int baud)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Updater Set the firmware download baudrate (%dbaud)\n", baud);
    s_pUpdater->setBaudrate(baud);
}

extern "C" int NLUpdAdapt_GpsUpdateStop(void)
{
    return s_pUpdater->stop();
}

extern "C" int NLUpdAdapt_GetResult(void)
{
    return s_pUpdater->getResult();
}

extern "C" int NLUpdAdapt_GetProgress(void)
{
    return s_pUpdater->getProgress();
}

