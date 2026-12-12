#include "navlibs.h"

extern "C" {
#include "flexgps.h"
int FlexGPS_Timestamp(void);
int FlexGPS_Tx(const char *buf, int len);
void FlexGPS_ConfigReady(void);
void FlexGPS_NMEA_TelegrammEmpfangen(int ts, const char *msg, int len) __asm__("FUN_080419c0");
void FlexGPS_UBX_TelegrammEmpfangen(int ts) __asm__("FUN_08041ee0");
void FlexGPS_DatenAusserh_TelegrEmpf(int reason, const unsigned char *data, unsigned int len);
}

static int s_cfgCtx;

class GpsConfiguratorAdapter_drvd : public Sensors::GpsConfigurator {
public:
    GpsConfiguratorAdapter_drvd();
    ~GpsConfiguratorAdapter_drvd();
    static GpsConfiguratorAdapter_drvd *getInstance();
    static void Configure()
    {
        GpsConfiguratorAdapter_drvd *p = getInstance();
        p->configure(1, s_cfgCtx);
    }
    virtual int getTime() { return FlexGPS_Timestamp(); }
    virtual void configReady() { FlexGPS_ConfigReady(); }

private:
    static GpsConfiguratorAdapter_drvd *s_pInstance;
};

GpsConfiguratorAdapter_drvd *GpsConfiguratorAdapter_drvd::s_pInstance = 0;

GpsConfiguratorAdapter_drvd *GpsConfiguratorAdapter_drvd::getInstance()
{
    if (s_pInstance == 0)
        s_pInstance = new GpsConfiguratorAdapter_drvd();
    return s_pInstance;
}

GpsConfiguratorAdapter_drvd::GpsConfiguratorAdapter_drvd() : Sensors::GpsConfigurator(300)
{
}

GpsConfiguratorAdapter_drvd::~GpsConfiguratorAdapter_drvd()
{
}

extern "C" int GpsConfAdapt_SetContext(int ctx)
{
    s_cfgCtx = ctx;
    return 0;
}

extern "C" int GpsConfAdapt_Configure(void)
{
    GpsConfiguratorAdapter_drvd::Configure();
    return 0;
}

extern "C" int GpsConfAdapt_SetBaudrate(int baud)
{
    GpsConfiguratorAdapter_drvd *p = GpsConfiguratorAdapter_drvd::getInstance();
    return p->setBaudrate(baud, s_cfgCtx);
}

extern "C" int GpsConfAdapt_SetMode(int mode)
{
    GpsConfiguratorAdapter_drvd::getInstance()->setMode(mode, s_cfgCtx);
    return 0;
}

extern "C" int FlexGPS_Updater_Prepare(void)
{
    Sensors::GpsConfigurator::setTxFunction(FlexGPS_Tx);
    return 0;
}

class GpsStreamDecoderAdapter_drvd : public Sensors::GpsStreamDecoder {
public:
    GpsStreamDecoderAdapter_drvd();
    ~GpsStreamDecoderAdapter_drvd();
    static GpsStreamDecoderAdapter_drvd *getInstance();
    static void Reset()
    {
        getInstance()->reset();
    }
    virtual int getTime();
    virtual void nmeaReceived(int ts, const char *msg, int len) { FlexGPS_NMEA_TelegrammEmpfangen(ts, msg, len); }
    virtual void ubxReceived(int ts) { FlexGPS_UBX_TelegrammEmpfangen(ts); }
    virtual void otherReceived(int reason, const unsigned char *data, unsigned int len)
    {
        FlexGPS_DatenAusserh_TelegrEmpf(reason, data, len);
    }

private:
    short m_on;
    static GpsStreamDecoderAdapter_drvd *s_pInstance;
};

GpsStreamDecoderAdapter_drvd *GpsStreamDecoderAdapter_drvd::s_pInstance = 0;

GpsStreamDecoderAdapter_drvd *GpsStreamDecoderAdapter_drvd::getInstance()
{
    if (s_pInstance == 0)
        s_pInstance = new GpsStreamDecoderAdapter_drvd();
    return s_pInstance;
}

GpsStreamDecoderAdapter_drvd::GpsStreamDecoderAdapter_drvd()
{
    m_on = 1;
}

GpsStreamDecoderAdapter_drvd::~GpsStreamDecoderAdapter_drvd()
{
}

int GpsStreamDecoderAdapter_drvd::getTime()
{
    return FlexGPS_Timestamp();
}

extern "C" int GpsDecAdapt_Decode(const unsigned char *buf, int len)
{
    GpsStreamDecoderAdapter_drvd *dec = GpsStreamDecoderAdapter_drvd::getInstance();
    const unsigned char *p = buf;
    if (p != 0) {
        while (len-- > 0)
            dec->decode(*p++);
    }
    return 0;
}

extern "C" void GpsDecAdapt_Reset(void)
{
    GpsStreamDecoderAdapter_drvd::Reset();
}

extern "C" void GpsDecAdapt_SetPlainMode(int on)
{
    GpsStreamDecoderAdapter_drvd::getInstance()->setPlainMode(on);
}

extern "C" int GpsDecAdapt_GetPlainData(unsigned short *data)
{
    return GpsStreamDecoderAdapter_drvd::getInstance()->getPlainData(data);
}

extern "C" int FlexGPS_SendUbx(int cls, int id, const void *data, int len)
{
    Sensors::GpsConfigurator::sendUbx(cls, id, data, len);
    return 0;
}
