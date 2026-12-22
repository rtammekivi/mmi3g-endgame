#ifndef CERRORMEMORYDEVICE_H
#define CERRORMEMORYDEVICE_H

#pragma interface

#include "CHBTrace.h"
#include "CMostProperty.h"
#include "CHBString.h"

class CErrorMemoryFblockListener;

struct CErrorMemoryEvent {
    char m_0[20];
    int m_reason;
    unsigned short m_18;
    unsigned short m_functionId;
};

class CErrorMemoryByteField {
public:
    unsigned value() const __asm__("FUN_0809d03c");
};

class CErrorMemoryShortField {
public:
    unsigned short value() const __asm__("FUN_0809d2a8");
};

class CErrorMemoryFlagField {
public:
    int value() const __asm__("FUN_0809e6ec");
};

class CErrorMemoryStreamField {
public:
    const CMostPayload &value() const __asm__("FUN_0809baa4");
};

class CErrorMemoryProperty {
public:
    void addListener(CErrorMemoryFblockListener *listener) __asm__("FUN_08c6dc20");
    void removeListener(CErrorMemoryFblockListener *listener) __asm__("FUN_08c6e32c");
    int errorCode() __asm__("FUN_080b40c0");
    CMostPayload errorInfo() __asm__("FUN_08409f6c");
    int notify() __asm__("FUN_08c5d65c");

protected:
    char m_0[424];
};

class CDtcDataProperty : public CErrorMemoryProperty {
public:
    const CErrorMemoryStreamField &data() const { return m_data; }

private:
    char m_1a8[48];
    CErrorMemoryStreamField m_data;
};

class CDtcStatusProperty : public CErrorMemoryProperty {
public:
    int setDtc(unsigned short dtc) __asm__("FUN_089ba4b0");
    int setPassed(int passed) __asm__("FUN_089ba4fc");
    int setEnvironmentSize(unsigned char size) __asm__("FUN_089ba548");
    int setEnvironment(const CMostPayload &environment) __asm__("FUN_089ba594");
    int send(int operation) __asm__("FUN_08c5ae20");
    int abort() __asm__("FUN_08c5d4d0");
    unsigned state() const { return m_state.value(); }
    int passed() const { return m_passed.value(); }
    unsigned char environmentSize() const { return m_environmentSize.value(); }
    unsigned short dtc() const { return m_dtc.value(); }

private:
    CErrorMemoryByteField m_state;
    char m_1a9[23];
    CErrorMemoryFlagField m_passed;
    char m_1c1[19];
    CErrorMemoryByteField m_environmentSize;
    char m_1d5[91];
    CErrorMemoryShortField m_dtc;
};

class CErrorMemoryFblock {
public:
    static CErrorMemoryFblock *create(int instance, CErrorMemoryFblockListener *listener, int flags) __asm__("FUN_084dff14");
    void release(CErrorMemoryFblockListener *listener) __asm__("FUN_08c6f068");
    CDtcDataProperty *errorMemory() __asm__("FUN_08754eb8");
    CDtcStatusProperty *dtcStatus() __asm__("FUN_08754ecc");
};

class CDtcBuffer {
public:
    CDtcBuffer();
    CDtcBuffer(int size);
    ~CDtcBuffer();
    int write(const void *data, int size, int offset) __asm__("FUN_08c7ab14");

private:
    void *m_0;
};

class CErrorMemoryObject {
public:
    CErrorMemoryObject();
    virtual ~CErrorMemoryObject();

private:
    int m_4[4];
};

class CErrorMemoryStub {
public:
    CErrorMemoryStub();
    virtual ~CErrorMemoryStub();
    virtual void s2();
    virtual void s3();
    virtual void serviceStateChanged(const int &state);
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    void setServiceState(const int &state) __asm__("FUN_0902a0b4");

private:
    int m_4[28];
};

class CErrorMemoryClientStub {
public:
    CErrorMemoryClientStub();
    virtual ~CErrorMemoryClientStub();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void notifyResponse(const unsigned &event, const CDtcBuffer &data);
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();

private:
    int m_4[26];
};

class CErrorMemoryFblockListener {
public:
    CErrorMemoryFblockListener();
    virtual ~CErrorMemoryFblockListener();
    virtual void l2();

private:
    int m_4[3];
};

class CErrorMemoryApplication {
public:
    CErrorMemoryApplication();
    virtual ~CErrorMemoryApplication();
    virtual void a2();
    virtual void a3();
};

class CDtcList {
public:
    CDtcList();
    CDtcList(const CDtcList &other);
    ~CDtcList();
    int count() const { return m_count; }
    unsigned &at(int index) __asm__("FUN_0806baf8");
    const unsigned &at(int index) const __asm__("FUN_080d3950");
    int indexOf(const unsigned &dtc) const __asm__("FUN_08073e94");
    void add(const unsigned &dtc) __asm__("FUN_0806bec8");
    void remove(int first, int last) __asm__("FUN_080dda68");
    void resize(int count, const unsigned &value) __asm__("FUN_0814b1e0");

private:
    int m_count;
    int m_4[3];
};

class CDtcClients {
public:
    CDtcClients();
    ~CDtcClients();
    int count() const { return m_count; }
    CHBString &at(int index) __asm__("FUN_080643b4");
    void add(const CHBString &role) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");
    int contains(const CHBString &role)
    {
        for (int i = 0; i < m_count; i++)
            if (at(i) == role)
                return 1;
        return 0;
    }

private:
    int m_count;
    int m_4[3];
};

class CErrorMemoryCtrlClient {
public:
    static CErrorMemoryCtrlClient *create(const char *role, CErrorMemoryApplication *application) __asm__("FUN_0902ef30");
    static void release(CErrorMemoryCtrlClient *client, CErrorMemoryApplication *application) __asm__("FUN_0902ef60");
    void notifyStatus(int dtc, const CDtcBuffer &data, const int &event, int flags) __asm__("FUN_0902eff8");
};

struct CDtcRequest {
    int m_dtc;
    int m_status;
    CMostPayload m_environment;
};

class CDtcRequestQueue {
public:
    CDtcRequestQueue();
    ~CDtcRequestQueue();
    int count() const { return m_count; }
    CDtcRequest *&at(int index) __asm__("FUN_089ba9e0");
    void resize(int count, CDtcRequest *const &value) __asm__("FUN_089bc824");

private:
    int m_count;
    int m_4[3];
};

class CErrorMemoryDevice : public CErrorMemoryObject,
                           public CErrorMemoryStub,
                           public CErrorMemoryClientStub,
                           public CErrorMemoryFblockListener,
                           public CErrorMemoryApplication {
public:
    enum { DTC_COUNT = 279, ALL_DTCS = 280 };

    CErrorMemoryDevice();
    virtual ~CErrorMemoryDevice();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void requestNotify(const CDtcList &dtcs, int source, int handle, const int &event, const CHBString &role, const int &idType);
    virtual void requestDenotify(const CDtcList &dtcs, int source, int handle, const int &event, const CHBString &role, const int &idType);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void processEvent(const CErrorMemoryEvent &event);
    virtual void v18();
    virtual void v19();
    void sendTestStatus(const int &dtc, const int &status, CMostPayload &environment) __asm__("FUN_089bac04");

private:
    void processRequests() __asm__("FUN_089bad70");
    void notifyApplication(const int &dtc, const int &result) __asm__("FUN_089baad8");

    CErrorMemoryFblock *m_fblock;
    CDtcList m_codes;
    CDtcClients m_testClients[DTC_COUNT];
    CDtcClients m_statusClients[DTC_COUNT];
    CDtcRequestQueue m_requests;
};

#endif
