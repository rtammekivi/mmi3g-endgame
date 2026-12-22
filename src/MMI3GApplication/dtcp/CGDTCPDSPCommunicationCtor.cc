/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CGDTCPDSPCommunicationC1EP14CGDTCPServices=0x084409f0 _ZTV22CGDTCPDSPCommunication=0x0951a948 _ZN22CSGDTCPSetupClientBaseC2EPv=0x0848c454 _ZN23CDTCPPersistenceHandlerC2Ev=0x0844088c _ZN31CSGDTCPParamsProviderClientBaseC2EPv=0x0852a83c _ZN18CDTCPStateListenerC2Ev=0x08524330 _ZN19CDTCPPersistentDataC1EP23CDTCPPersistenceHandler=0x08441d78 _ZN16CDTCPPersistenceC1EP19CDTCPPersistentData=0x08523f3c */
#pragma interface

class CHBClientObserver {
public:
    virtual void observe0();
    virtual void observe1();
    virtual void observe2();
    virtual void observe3();

private:
    int m_4[2];
};

class CHBClientHeader {
public:
    virtual ~CHBClientHeader();
    virtual void onMessage(void *msg);

private:
    int m_4[3];
};

class CSGDTCPSetupClientBase : public CHBClientHeader, public CHBClientObserver {
public:
    CSGDTCPSetupClientBase(void *proxy);
    void request(unsigned id, bool start) __asm__("FUN_0848c63c");
    virtual void setup4();
    virtual void setup5();
    virtual void setup6();
    virtual void setup7();
    virtual void setup8();
    virtual void setup9();
    virtual void setup10();
    virtual void setup11();
    virtual void setup12();
    virtual void setup13();
    virtual void setup14();
    virtual void setup15();
    virtual void setup16();
    virtual void setup17();
    virtual void setup18();
    virtual void setup19();
    virtual void setup20();
    virtual void setup21();
    virtual void setup22();
    virtual void setup23();
};

class CDTCPPersistenceHandler {
public:
    CDTCPPersistenceHandler();
    virtual void persistence0();
    virtual void persistence1();
    virtual void persistence2();
    virtual void persistence3();
    virtual void persistence4();
    virtual void persistence5();
    virtual void persistence6();
    virtual void persistence7();
    virtual void persistence8();
};

class CSGDTCPParamsProviderClientBase : public CHBClientHeader, public CHBClientObserver {
public:
    CSGDTCPParamsProviderClientBase(void *proxy);
    int getDataChangeInfo() __asm__("FUN_08440944");
    virtual void params2();
    virtual void params3();
    virtual void params4();
    virtual void params5();
    virtual void params6();
    virtual void params7();
    virtual void params8();
    virtual void params9();
};

class CDTCPStateListener {
public:
    CDTCPStateListener();
    virtual ~CDTCPStateListener();
    void set(const int &state) __asm__("FUN_08524520");

private:
    char m_4[112];
};

class CGDTCPServices {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void *paramsProvider();
    virtual void *setup();
};

class CDTCPPersistentData {
public:
    CDTCPPersistentData(CDTCPPersistenceHandler *handler);

private:
    char m_0[124];
};

class CDTCPPersistence {
public:
    CDTCPPersistence(CDTCPPersistentData *data);

private:
    char m_0[116];
};

class CGDTCPDSPCommunication : public CSGDTCPSetupClientBase, public CDTCPPersistenceHandler, public CSGDTCPParamsProviderClientBase, public CDTCPStateListener {
public:
    CGDTCPDSPCommunication(CGDTCPServices *services);
    virtual ~CGDTCPDSPCommunication();

private:
    CGDTCPServices *m_services;
    CDTCPPersistentData m_persistentData;
    CDTCPPersistence m_persistence;
    int m_engKeys;
    int m_certificatesValid;
    int m_seedValid;
    int m_srmListValid;
    int m_persistency;
    int m_requestState;
};

CGDTCPDSPCommunication::CGDTCPDSPCommunication(CGDTCPServices *services)
    : CSGDTCPSetupClientBase(services->setup()), CSGDTCPParamsProviderClientBase(services->paramsProvider()),
      m_services(services), m_persistentData(this), m_persistence(&m_persistentData), m_engKeys(0), m_certificatesValid(0), m_seedValid(0),
      m_srmListValid(0), m_persistency(0), m_requestState(0)
{
    request(0x80000000, true);
    request(0x80000001, true);
    getDataChangeInfo();
    set(0);
}
