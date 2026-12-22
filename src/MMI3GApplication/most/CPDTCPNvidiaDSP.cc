/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV28CPDTCPCommunicationNvidiaDSP=0x095db45c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN28CPDTCPCommunicationNvidiaDSPC1EP15CMmeDeviceAudioP19CMostDeviceRegistry=0x0873dd98 _ZN18CDTCPCommunicationC2Ev=0x0873d864 _ZN17CDSPMessageSourceC2Ev=0x0873d888 _ZN17CMostInfoListenerC2Ev=0x08182f60 _ZN16CMostEventClientC2Ev=0x080b44a4 _ZN14CTimerListenerC2Ev=0x0808581c _ZN14CNvidiaChannelC1Ev=0x08739e14 _ZN12CDSPSessionsC1Ev=0x0873dcc4 _ZN11CDSPDevicesC1Ev=0x0873dd80 */
#include "CHBTrace.h"

extern const CHBTraceInfo constructorInfo __asm__("d_09cf6b44");
extern const char openedText[] __asm__("d_095dbf20");
extern const char notOpenedText[] __asm__("d_095dbf68");
extern const char workerName[] __asm__("d_095dbfa8");
extern const char startedText[] __asm__("d_095dbfc4");

class CDTCPCommunication {
public:
    CDTCPCommunication();
    virtual ~CDTCPCommunication();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[3];
};

class CDSPMessageSource {
public:
    CDSPMessageSource();
    virtual ~CDSPMessageSource();
    virtual void v2();

private:
    int m_4[3];
};

class CMostInfoListener {
public:
    CMostInfoListener();
    virtual ~CMostInfoListener();
    virtual void v2();

private:
    int m_4[3];
};

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();
    virtual void v2();

private:
    int m_4[3];
};

class CTimerListener {
public:
    CTimerListener();
    virtual ~CTimerListener();

private:
    int m_4[3];
};

class CNvidiaChannel {
public:
    CNvidiaChannel();
    int open() __asm__("FUN_08739e9c");

private:
    int m_0[2];
};

class CDSPSessions {
public:
    CDSPSessions();

private:
    int m_0[7];
};

class CDSPDevices {
public:
    CDSPDevices();

private:
    int m_0[7];
};

class CMmeAudioRoute {
public:
    virtual ~CMmeAudioRoute();
    virtual void v2();
    virtual void v3();
    virtual void activate(int route);
};

struct CMmeDeviceAudio {
    CMmeAudioRoute &route() { return m_472; }

    char m_0[472];
    CMmeAudioRoute m_472;
};

class CMostDeviceRegistry {
public:
    void addListener(CMostInfoListener &listener) __asm__("FUN_0808eec8");
};

void setCommunication(CDTCPCommunication *communication) __asm__("FUN_0873cb58");
void setMessageSource(CDSPMessageSource *source) __asm__("FUN_0873cb74");
short startWorker(const char *name) __asm__("FUN_0873d944");

class CPDTCPCommunicationNvidiaDSP : public CDTCPCommunication, public CDSPMessageSource, public CMostInfoListener, public CMostEventClient, public CTimerListener {
public:
    CPDTCPCommunicationNvidiaDSP(CMmeDeviceAudio *audio, CMostDeviceRegistry *registry);
    virtual void onParamsLoaded();
    virtual ~CPDTCPCommunicationNvidiaDSP();

private:
    CPDTCPCommunicationNvidiaDSP *self() __asm__("FUN_0873cb48");

    CMmeDeviceAudio *m_80;
    CMostDeviceRegistry *m_84;
    short m_88;
    CNvidiaChannel m_92;
    CDSPSessions m_100;
    CDSPDevices m_128;
    int m_156;
    int m_160;
    int m_164;
};

CPDTCPCommunicationNvidiaDSP::CPDTCPCommunicationNvidiaDSP(CMmeDeviceAudio *audio, CMostDeviceRegistry *registry)
    : m_80(audio), m_84(registry), m_88(32767), m_156(0), m_160(0), m_164(0)
{
    CHBTrace trace(&constructorInfo);
    if (m_92.open() == 1)
        trace.info(openedText);
    else
        trace.error(notOpenedText);
    m_80->route().activate(0);
    setCommunication(self());
    setMessageSource(self());
    m_88 = startWorker(workerName);
    trace.info(startedText);
    m_84->addListener(*this);
}
