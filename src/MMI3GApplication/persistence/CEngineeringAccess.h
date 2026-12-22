#ifndef CENGINEERINGACCESS_H
#define CENGINEERINGACCESS_H

#pragma interface

#include "CPersistencePresCtrl.h"

struct SEngineeringRequest {
    long long m_key;
    int m_type;
    int m_value;
};

class CEngineeringRequestList {
public:
    void append(const int &token, const SEngineeringRequest &request) __asm__("FUN_08921e70");

    int m_0[10];
};

class CEngineeringAccess {
public:
    virtual ~CEngineeringAccess();

    CSPHPersistenceStub *m_stub;
    CEngineeringRequestList m_requests;
    SEngineeringRequest m_request;
    int m_result;
    int m_44[8];
};

class CEngineeringListener {
public:
    virtual ~CEngineeringListener();

    int m_4[3];
};

class CSerialTestState {
public:
    const int &value() const { return m_value; }
    const int &status() const { return m_status; }

    int m_0[25];
    int m_value;
    int m_status;
};

class CSerialTest : public CSerialTestState {
public:
    void start() __asm__("FUN_085f3678");
    void stop() __asm__("FUN_085f36a0");
    int requestResult(CEngineeringListener *listener) __asm__("FUN_085f36c8");
    void reset() __asm__("FUN_085f3710");
    void startIpodVersion() __asm__("FUN_085f3738");
    void startIpod() __asm__("FUN_085f3760");
};

class CEngineeringAccessSerialIfTest : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessSerialIfTest();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_089231b8");
    void requestReadInt(const long long &key) __asm__("FUN_089233b4");
    void requestReadBuffer(const long long &key) __asm__("FUN_08923608");

    CSerialTest *m_etc;
    CSerialTest *m_vics;
    CSerialTest *m_ipod;
};

class CFscsClient {
public:
    void resetHistory() __asm__("FUN_0872c130");
    int requestEntry(CEngineeringListener *listener, int index) __asm__("FUN_0872c1a0");

    const int &state() const { return m_state; }
    const int &stateStatus() const { return m_stateStatus; }

    int m_0[38];
    int m_state;
    int m_9c[30];
    int m_stateStatus;
};

class CEngineeringAccessFscs : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessFscs();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08922694");
    void requestReadInt(const long long &key) __asm__("FUN_08922760");

    CFscsClient *m_client;
    int m_status;
    int m_index;
};

class CEngineeringAccessUsb : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessUsb();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_08925028");

    int m_74[6];
    unsigned char m_port;
    unsigned char m_8d;
    unsigned char m_device;
};

class CClusterDisplay {
public:
    void activateAmFm(int on) __asm__("FUN_091294dc");
    void activateCdc(int on) __asm__("FUN_09129510");
    void activateDvdc(int on) __asm__("FUN_09129544");
};

class CEngineeringAccessMme : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessMme();
    void requestReadInt(const long long &key) __asm__("FUN_0892e5a0");
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_0892e72c");

    int m_74[6];
    CClusterDisplay *m_cluster;
};

class CDabTuner {
public:
    void requestSeek(const int &direction) __asm__("FUN_0916ecbc");
    void setMonitoring(int on) __asm__("FUN_0916ed38");
};

class CEngineeringAccessDab : public CEngineeringAccess, public CEngineeringListener {
public:
    virtual ~CEngineeringAccessDab();
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_0892c03c");

    int m_74[5];
    CDabTuner *m_tuner;
};

#endif
