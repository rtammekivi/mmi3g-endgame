/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV28CPDTCPCommunicationNvidiaDSP=0x095db45c _ZN28CPDTCPCommunicationNvidiaDSPD0Ev=0x0873f05c _ZN28CPDTCPCommunicationNvidiaDSPD1Ev=0x0873f1ec _ZN18CDTCPCommunicationD2Ev=0x0873d824 _ZN17CDSPMessageSourceD2Ev=0x0873d844 _ZN17CMostInfoListenerD2Ev=0x08182f1c _ZN16CMostEventClientD2Ev=0x080b43a4 _ZN14CTimerListenerD2Ev=0x080857fc _ZN14CNvidiaChannelD1Ev=0x08739e2a _ZN12CDSPSessionsD1Ev=0x0873dc6c _ZN11CDSPDevicesD1Ev=0x0873dd28 */

class CDTCPCommunication {
public:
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
    virtual ~CDSPMessageSource();
    virtual void v2();

private:
    int m_4[3];
};

class CMostInfoListener {
public:
    virtual ~CMostInfoListener();
    virtual void v2();

private:
    int m_4[3];
};

class CMostEventClient {
public:
    virtual ~CMostEventClient();
    virtual void v2();

private:
    int m_4[3];
};

class CTimerListener {
public:
    virtual ~CTimerListener();

private:
    int m_4[3];
};

class CLogDev {
public:
    void unregister(CMostEventClient *client) __asm__("FUN_08c6f160");
    void removeListener(CMostEventClient *client) __asm__("FUN_08c6f068");
};

class CNvidiaChannel {
public:
    ~CNvidiaChannel();
    int close() __asm__("FUN_08739e4c");

private:
    int m_0[2];
};

class CDSPSessions {
public:
    ~CDSPSessions();
    int count() const { return m_count; }
    CLogDev *const &at(int index) const __asm__("FUN_0873db44");
    void clear() __asm__("FUN_0873eff0");

private:
    int m_count;
    int m_4[6];
};

class CDSPDevices {
public:
    ~CDSPDevices();

private:
    int m_0[7];
};

struct CMmeDeviceAudio;

class CMostDeviceRegistry {
public:
    void removeListener(CMostInfoListener &listener) __asm__("FUN_0808ee78");
};

void resetCommunication(CDTCPCommunication *communication) __asm__("FUN_0873cb90");
void resetMessageSource(CDSPMessageSource *source) __asm__("FUN_0873cbac");

class CPDTCPCommunicationNvidiaDSP : public CDTCPCommunication, public CDSPMessageSource, public CMostInfoListener, public CMostEventClient, public CTimerListener {
public:
    virtual void onParamsLoaded();
    virtual ~CPDTCPCommunicationNvidiaDSP();
    void operator delete(void *object) __asm__("FUN_0807e414");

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

CPDTCPCommunicationNvidiaDSP::~CPDTCPCommunicationNvidiaDSP()
{
    m_84->removeListener(*this);
    m_92.close();
    resetCommunication(self());
    resetMessageSource(self());
    for (int i = 0; i < m_100.count(); i++) {
        CLogDev *device = m_100.at(i);
        device->unregister(this);
        device->removeListener(self());
    }
    m_100.clear();
}
