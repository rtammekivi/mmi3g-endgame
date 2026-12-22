/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CDiagnosisStubC2Ev=0x0902da20 _ZN14CDiagnosisStubD2Ev=0x0902da4c _ZN15CDtcEnvironmentC1Ei=0x08c7aa24 _ZN15CDtcEnvironmentC1Ev=0x08c7aa10 _ZN15CDtcEnvironmentD1Ev=0x08c7aa60 _ZN15CRegistryChangeC1ERKS_=0x080896d8 _ZN15CRegistryChangeD1Ev=0x08089688 _ZN17CDtcCollectorStubC2Ev=0x091963a4 _ZN17CDtcCollectorStubD2Ev=0x091963d0 _ZN19CErrorMemoryAppStubC2Ev=0x0902aad8 _ZN19CErrorMemoryAppStubD2Ev=0x0902aafc _ZN20CErrorMemoryListenerC2Ev=0x08071044 _ZN20CErrorMemoryListenerD2Ev=0x0807105c _ZN20CMostControlListenerC2Ev=0x08088cd0 _ZN20CMostControlListenerD2Ev=0x08088cf4 _ZN26CMostServiceBrokerListenerC2Ev=0x0808adb8 _ZN26CMostServiceBrokerListenerD2Ev=0x0808addc _ZN29CSPHNetworkMasterDtcCollectorC1Ev=0x0888edb0 _ZN29CSPHNetworkMasterDtcCollectorD0Ev=0x0888e750 _ZN29CSPHNetworkMasterDtcCollectorD1Ev=0x0888e8ec _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhE6resizeEiRKh=0x08066840 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIhEixEi=0x08085ef4 _ZN7CHBListIiE6appendERKi=0x0806bec8 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiED1Ev=0x0804d504 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPresCtrlC2Ev=0x08075388 _ZN9CPresCtrlD2Ev=0x080753b4 _ZNK7CHBListIhE4findERKh=0x08346f6c _ZTV29CSPHNetworkMasterDtcCollector=0x09686818 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBTrace.h"
#include "CDtcEnvironment.h"

extern const CHBTraceInfo traceCSPHNetworkMasterDtcCollectorOthers __asm__("d_09cff994");
extern const CHBTraceInfo traceCSPHNetworkMasterDtcCollectorProcessevent __asm__("d_09cff9a0");
extern const char s_096868fc[];
extern const char s_09686918[];
extern const char s_09686974[];
extern const char s_096869e4[];
extern const char s_096869f4[];
extern const char s_09686a1c[];
extern const char s_09686a34[];
extern const char s_09686a5c[];

struct CHBEvent {
    int m_0[7];
    unsigned m_id;
};

class CErrorMemoryListener;
class CMostControlListener;
class CMostServiceBrokerListener;

class CErrorMemoryClient {
public:
    void unregisterClient(const CHBString &name) __asm__("FUN_0902a4d0");
    void removeListener(CErrorMemoryListener *listener) __asm__("FUN_0902a420");
    void setError(int dtc, const int &active, const CDtcEnvironment &environment) __asm__("FUN_0902a538");
};

class CMostControlClient {
public:
    void detach(CMostControlListener *listener) __asm__("FUN_08088640");
    void release() __asm__("FUN_080885b8");
    const int &communicationState() const { return m_communicationState; }
    int communicationStateValidity() const { return m_communicationStateValidity; }

private:
    int m_0[26];
    int m_communicationState;
    int m_108;
    int m_communicationStateValidity;
};

class CRegistryChange {
public:
    CRegistryChange(const CRegistryChange &other);
    ~CRegistryChange();

    short m_0;
    unsigned short m_fblockKey;
    int m_4[3];
};

class CMostServiceBrokerClient {
public:
    void detach(CMostServiceBrokerListener *listener) __asm__("FUN_0808a0bc");
    void release() __asm__("FUN_0808a034");
    const CRegistryChange &registryChange() const { return m_registryChange; }
    int registryChangeValidity() const { return m_registryChangeValidity; }

private:
    int m_0[33];
    CRegistryChange m_registryChange;
    int m_148[75];
    int m_registryChangeValidity;
};

class CDtcCollectorStub {
public:
    CDtcCollectorStub();
    virtual ~CDtcCollectorStub();
    virtual void v2();

private:
    int m_4[26];
};

class CDiagnosisStub {
public:
    CDiagnosisStub();
    virtual ~CDiagnosisStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();

private:
    int m_4[26];
};

class CPresCtrl {
public:
    CPresCtrl();
    virtual ~CPresCtrl();

private:
    int m_4[4];
};

class CErrorMemoryAppStub {
public:
    CErrorMemoryAppStub();
    virtual ~CErrorMemoryAppStub();
    virtual void v2();

private:
    int m_4[3];
};

class CErrorMemoryListener {
public:
    CErrorMemoryListener();
    virtual ~CErrorMemoryListener();
    virtual void v2();
    virtual void v3();
};

class CMostControlListener {
public:
    CMostControlListener();
    virtual ~CMostControlListener();
    virtual void v2();

private:
    int m_4[3];
};

class CMostServiceBrokerListener {
public:
    CMostServiceBrokerListener();
    virtual ~CMostServiceBrokerListener();
    virtual void v2();

private:
    int m_4[3];
};

class CSPHNetworkMasterDtcCollector : public CDtcCollectorStub,
                                      public CDiagnosisStub,
                                      public CPresCtrl,
                                      public CErrorMemoryAppStub,
                                      public CErrorMemoryListener,
                                      public CMostControlListener,
                                      public CMostServiceBrokerListener {
public:
    CSPHNetworkMasterDtcCollector();
    virtual ~CSPHNetworkMasterDtcCollector();
    virtual void n3();
    virtual void n4();
    virtual void n5();
    virtual void n6();
    virtual void communicationStateEvent(const CHBEvent &event) __asm__("FUN_0888ed04");
    virtual void registryChangeEvent(const CHBEvent &event) __asm__("FUN_0888ebcc");
    virtual void n9();
    virtual void n10();
    virtual void n11();

private:
    void reportErrors() __asm__("FUN_0888ea24");

    CErrorMemoryClient *m_errorMemory;
    CMostControlClient *m_mostControl;
    CMostServiceBrokerClient *m_mostServiceBroker;
    CHBList<unsigned char> m_instanceIds;
};

CSPHNetworkMasterDtcCollector::~CSPHNetworkMasterDtcCollector()
{
    m_errorMemory->unregisterClient(s_096868fc);
    m_errorMemory->removeListener(this);
    m_mostControl->detach(this);
    m_mostControl->release();
    m_mostServiceBroker->detach(this);
    m_mostServiceBroker->release();
}

void CSPHNetworkMasterDtcCollector::reportErrors()
{
    CHBTrace trace(&traceCSPHNetworkMasterDtcCollectorOthers);
    if (m_instanceIds.count() == 0) {
        trace.info(s_09686918);
        m_errorMemory->setError(75, 0, CDtcEnvironment());
    } else {
        CDtcEnvironment environment(21);
        unsigned char data[21];
        for (int i = 0; i < m_instanceIds.count() * 3 && i < 21; i += 3) {
            data[i] = 107;
            data[i + 1] = 0;
            data[i + 2] = m_instanceIds[i];
        }
        environment.assign(data, m_instanceIds.count() * 3, 0);
        m_errorMemory->setError(75, 1, environment);
    }
}

void CSPHNetworkMasterDtcCollector::registryChangeEvent(const CHBEvent &event)
{
    CHBTrace trace(&traceCSPHNetworkMasterDtcCollectorProcessevent);
    if (event.m_id == 0xc0000001) {
        int validity = m_mostServiceBroker->registryChangeValidity();
        CRegistryChange change = m_mostServiceBroker->registryChange();
        if (validity == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_09686974,
                            change.m_fblockKey, (unsigned char)change.m_fblockKey);
            if (change.m_fblockKey >> 8 == 6) {
                unsigned char instanceId = change.m_fblockKey;
                if (m_instanceIds.find(instanceId) == -1) {
                    trace.info(s_096869e4);
                    m_instanceIds.append(instanceId);
                    if (m_mostControl->communicationState() == 1)
                        reportErrors();
                }
            }
        } else {
            trace.info(s_096869f4);
        }
    } else {
        trace.info(s_09686a1c);
    }
}

void CSPHNetworkMasterDtcCollector::communicationStateEvent(const CHBEvent &event)
{
    CHBTrace trace(&traceCSPHNetworkMasterDtcCollectorProcessevent);
    if (event.m_id == 0xc0000001) {
        int validity = m_mostControl->communicationStateValidity();
        int state = m_mostControl->communicationState();
        if (validity == 2) {
            if (state != 0) {
                if (state == 1)
                    reportErrors();
            } else {
                m_instanceIds.resize(0);
            }
        } else {
            trace.info(s_09686a34);
        }
    } else {
        trace.info(s_09686a5c);
    }
}
