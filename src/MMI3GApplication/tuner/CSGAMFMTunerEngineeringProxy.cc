/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiS0_S0_=0x080936c8 _ZTV28CSGAMFMTunerEngineeringProxy=0x09951a48 _ZN28CSGAMFMTunerEngineeringProxyC1Eii=0x08fae724 _ZN27CAMFMTunerEngineeringStatusC1Ev=0x08f6c864 _ZN18CAMFMTunerSwitchesC1ERKh=0x08f6c8f4 _ZN19CSPHPersistenceDataC1Ev=0x0835cd10 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 */

class CHBProxy {
public:
    CHBProxy(int client, int server, int interface, int *requestMap, int *attributeStates, int *requestStates);
    virtual ~CHBProxy();

private:
    char m_4[96];
};

class CAMFMTunerEngineeringStatus {
public:
    CAMFMTunerEngineeringStatus();

private:
    int m_0[8];
};

class CAMFMTunerSwitches {
public:
    CAMFMTunerSwitches(const unsigned char &value);

private:
    char m_0[11];
};

class CSPHPersistenceData {
public:
    CSPHPersistenceData();

private:
    int m_0[4];
};

class CHBMemoryStream {
public:
    CHBMemoryStream();

private:
    int m_0;
};

int *engineeringRequestMap() __asm__("FUN_08fae5ac");

class CSGAMFMTunerEngineeringProxy : public CHBProxy {
public:
    CSGAMFMTunerEngineeringProxy(int client, int server);
    virtual void onMessage();

private:
    CAMFMTunerEngineeringStatus m_status;
    int m_mode;
    int m_attributeStates[2];
    int m_requestStates[14];
    char m_tuner;
    int m_frequency;
    char m_device;
    char m_antenna;
    char m_band;
    int m_value212;
    int m_value216;
    char m_register220;
    int m_value224;
    char m_value228;
    CAMFMTunerSwitches m_switches;
    int m_value240;
    CSPHPersistenceData m_data;
    CHBMemoryStream m_stream;
};

CSGAMFMTunerEngineeringProxy::CSGAMFMTunerEngineeringProxy(int client, int server)
    : CHBProxy(client, server, 37, engineeringRequestMap(), m_attributeStates, m_requestStates), m_switches(0xff)
{
}
