#ifndef CPDEVICEAUDINETWORKMASTERIMPL_H
#define CPDEVICEAUDINETWORKMASTERIMPL_H

#pragma interface

#include "CSGOnOffClientBase.h"
#include "CHBMOSTControlClientBase.h"
#include "CSGNetworkMasterDiagnosticsClientBase.h"

class CNetworkMasterDtcCollector;

struct CNetworkMasterEvent {
    char m_0[26];
    unsigned short m_functionId;
};

struct CFBlockKey {
    unsigned short m_instance;
    unsigned short m_key;
};

class CFBlockKeyList {
public:
    CFBlockKeyList(const CFBlockKeyList &other);
    ~CFBlockKeyList();
    const CFBlockKey &operator[](int i) const __asm__("FUN_08063eb0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

class CNetworkMasterProperty {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void begin();
    int setMMIState(int state) __asm__("FUN_092108c0");
    int setSystemState(int state) __asm__("FUN_09210a50");
    void setOk() __asm__("FUN_08741d84");
    int send() __asm__("FUN_08099b1a");
    void clearPending() { m_pending = 0; }
    void setNotify(int notify) { m_notify = notify; }

private:
    char m_4[80];
    int m_pending;
    char m_88[44];
    int m_notify;
    char m_136[140];
};

class CNetworkMasterDiagnosisProperty {
public:
    int setRingBreakResult(unsigned char value) __asm__("FUN_09210e28");
    int setSystemStateResult(unsigned char value) __asm__("FUN_09210e80");
    int setConfigurationResult(unsigned char value) __asm__("FUN_09210ed8");

private:
    char m_0[276];
};

struct CNetworkMasterDevice {
    char m_0[332];
    CFBlockKeyList m_fblockKeys;
    char m_364[96];
    int m_fblockKeyState;
    char m_464[1244];
    CNetworkMasterProperty m_mmiState;
    CNetworkMasterProperty m_systemState;
    CNetworkMasterProperty m_shutDownState;
    CNetworkMasterDiagnosisProperty m_diagnosis;
};

struct CNetworkMasterConfig {
    char m_0[20];
    CNetworkMasterDevice *m_registry;
    char m_24[68];
    CNetworkMasterDevice *m_device;
};

class CPDeviceAudiNetworkMaster {
public:
    CPDeviceAudiNetworkMaster(CNetworkMasterConfig *config);
    virtual ~CPDeviceAudiNetworkMaster();

protected:
    int m_4[3];
    CNetworkMasterConfig *m_config;
    int m_20;
};

class CPDeviceAudiNetworkMasterImpl : public CPDeviceAudiNetworkMaster,
                                      public CSGOnOffClientBase,
                                      public CHBMOSTControlClientBase,
                                      public CSGNetworkMasterDiagnosticsClientBase {
public:
    CPDeviceAudiNetworkMasterImpl(CNetworkMasterConfig *config);
    virtual ~CPDeviceAudiNetworkMasterImpl();
    virtual int updateProperty(CNetworkMasterEvent *event) __asm__("FUN_09211cd0");
    virtual void onSystemState(const int &state, const int &dataState) __asm__("FUN_09211430");
    virtual void onMMIState(const int &state, const int &dataState) __asm__("FUN_092112c4");
    virtual void onShutDownState(const int &state, const int &dataState) __asm__("FUN_09211538");
    virtual void onMostCommunicationState(const int &state, const int &dataState) __asm__("FUN_092115a8");
    virtual void onFBlockKeys(int id, int state) __asm__("FUN_09211a04");
    virtual void onFBlockUpdate(const int &id, const int &state) __asm__("FUN_0921167c");
    virtual void onFBlockRegistry(const int &id, const int &state) __asm__("FUN_092116a0");
    int updateMMIState(CNetworkMasterEvent *event) __asm__("FUN_09211ca4");
    int updateSystemState(CNetworkMasterEvent *event) __asm__("FUN_09211c64");
    int updateShutDownState(CNetworkMasterEvent *event) __asm__("FUN_09211c24");
    int updateDiagnosis(CNetworkMasterEvent *event) __asm__("FUN_09211be4");
    void broadcastMMIState(int state) __asm__("FUN_09211200");
    void broadcastSystemState(int state) __asm__("FUN_0921136c");
    void broadcastShutDownState(int state) __asm__("FUN_09211488");

private:
    CNetworkMasterDevice *m_device;
    int m_systemState;
    int m_mmiState;
    int m_shutDownState;
    CNetworkMasterDtcCollector *m_dtcCollector;
};

#endif
