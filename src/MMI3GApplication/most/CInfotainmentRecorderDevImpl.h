#ifndef CINFOTAINMENTRECORDERDEVIMPL_H
#define CINFOTAINMENTRECORDERDEVIMPL_H

#pragma interface

#include "CMostProperty.h"

class CRecorderProperty : public CMostProperty {
public:
    void addClient(int device) __asm__("FUN_080a0760");
    void removeClient(int device) __asm__("FUN_080a06fc");
    int clientCount() __asm__("FUN_080a044c");
    void send(int opType) __asm__("FUN_0809eb84");
    int send() __asm__("FUN_08099b1a");
};

class CRecorderFunction512 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f4e68");
};

class CRecorderFunction1026 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f515c");
};

class CRecorderFunction1027 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5318");
};

class CRecorderFunction1028 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f54d4");
};

class CRecorderFunction1030 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5690");
};

class CRecorderFunction1031 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f584c");
};

class CRecorderFunction1032 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5a08");
};

class CRecorderFunction1033 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5bc4");
};

class CRecorderFunction1034 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5d80");
};

class CRecorderFunction1035 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f5f3c");
};

class CRecorderFunction1040 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f60f8");
};

class CRecorderFunction1041 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f62b4");
};

class CRecorderFunction1042 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f6470");
};

class CRecorderFunction1043 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f662c");
};

class CRecorderFunction1044 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f67e8");
};

class CRecorderFunction1045 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f69a4");
};

class CRecorderFunction1046 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f6b60");
};

class CRecorderFunction1047 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f6d1c");
};

class CRecorderFunction1048 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7e74");
};

class CRecorderFunction1049 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f81ec");
};

class CRecorderFunction1050 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f8030");
};

class CRecorderFunction1051 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7094");
};

class CRecorderFunction1052 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7cb8");
};

class CRecorderFunction1054 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7784");
};

class CRecorderFunction1056 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f83a8");
};

class CRecorderFunction1057 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7250");
};

class CRecorderFunction1058 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f740c");
};

class CRecorderFunction1059 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f75c8");
};

class CRecorderFunction1061 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7940");
};

class CRecorderFunction1062 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f7afc");
};

class CRecorderFunction1063 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f6ed8");
};

class CRecorderFunction1280 : public CRecorderProperty {
public:
    int setValue(const CMostPayload &value) __asm__("FUN_084f8564");
};

class CRecorderFunction1281 : public CRecorderProperty {
public:
    int setFirst(unsigned short first) __asm__("FUN_084f8890");
    int setStatus(unsigned char status) __asm__("FUN_084f88e8");
    int setCount(unsigned short count) __asm__("FUN_084f8940");
    int setValue(const CMostPayload &value) __asm__("FUN_084f8998");
    int first() __asm__("FUN_084f883c");
    int count() __asm__("FUN_084f8858");
    int limit() __asm__("FUN_084f8874");
};

class CRecorderFunction1282 : public CRecorderProperty {
public:
    int value() __asm__("FUN_084f8c08");
};

class CRecorderFunction1283 : public CRecorderProperty {
public:
    int value() __asm__("FUN_084f8e3c");
};

class CRecorderFunction1284 : public CRecorderProperty {
public:
    int value() __asm__("FUN_084f9070");
};

class CRecorderFunction1535 : public CRecorderProperty {
public:
    int value() __asm__("FUN_084f9208");
    int setValue(int value) __asm__("FUN_084f9224");
};

class CRecorderFunction1536 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f93f0");
    int setValue(const CMostPayload &value) __asm__("FUN_084f940c");
};

class CRecorderFunction1538 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f95d4");
    int setValue(const CMostPayload &value) __asm__("FUN_084f95f0");
};

class CRecorderFunction1539 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f97b8");
    int setValue(const CMostPayload &value) __asm__("FUN_084f97d4");
};

class CRecorderFunction1540 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f999c");
    int setValue(const CMostPayload &value) __asm__("FUN_084f99b8");
};

class CRecorderFunction1542 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f9b80");
    int setValue(const CMostPayload &value) __asm__("FUN_084f9b9c");
};

class CRecorderFunction1545 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f9d64");
    int setValue(const CMostPayload &value) __asm__("FUN_084f9d80");
};

class CRecorderFunction1546 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084f9f48");
    int setValue(const CMostPayload &value) __asm__("FUN_084f9f64");
};

class CRecorderFunction1547 : public CRecorderProperty {
public:
    const CMostPayload &value() __asm__("FUN_084fa12c");
    int setValue(const CMostPayload &value) __asm__("FUN_084fa148");
};

class CRecorderVersion : public CRecorderProperty {
public:
    int setMajor(int major) __asm__("FUN_084fa38c");
    int setMinor(int minor) __asm__("FUN_084fa3e4");
    int setRevision(int revision) __asm__("FUN_084fa43c");
};

class CRecorderGetVersion : public CRecorderProperty {
public:
    int setMajor(int major) __asm__("FUN_084fa680");
    int setMinor(int minor) __asm__("FUN_084fa6d8");
    int setRevision(int revision) __asm__("FUN_084fa730");
};

class CRecorderNotificationControl : public CRecorderProperty {
public:
    int control() __asm__("FUN_084faa64");
    int device() __asm__("FUN_084faa80");
    int function() __asm__("FUN_084faa9c");
};

class CMostDevInterfaceA {
public:
    virtual ~CMostDevInterfaceA();
    virtual void a2();
    virtual void a3();

private:
    int m_4[4];
};

class CMostDevImplA : public CMostDevInterfaceA {
public:
    CMostDevImplA();
    virtual ~CMostDevImplA();
};

class CMostDevInterfaceB {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();

private:
    int m_4[26];
};

class CMostDevImplB : public CMostDevInterfaceB {
public:
    CMostDevImplB();
    ~CMostDevImplB();
};

class CMostDevInterfaceC {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();

private:
    int m_4[3];
};

class CMostDevImplC : public CMostDevInterfaceC {
public:
    CMostDevImplC();
    ~CMostDevImplC();
};

class CMostDevInterfaceD {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();

private:
    int m_4[3];
};

class CMostDevImplD : public CMostDevInterfaceD {
public:
    CMostDevImplD();
    ~CMostDevImplD();
};

class CMostDevImplE {
public:
    CMostDevImplE();
    ~CMostDevImplE();
    void registerListener() __asm__("FUN_084dbfdc");
    virtual void e0();
    virtual void e1();
    virtual void e2();

private:
    int m_4[3];
};

class CInfotainmentRecorderFblock {
public:
    CInfotainmentRecorderFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    void addDevice(void *device) __asm__("FUN_0808fb60");
    void removeDevice(CMostDevImplC *device) __asm__("FUN_0808fecc");
    void deviceDetached(CMostDevImplC *device) __asm__("FUN_0808eec8");
    void deviceAttached(CMostDevImplC *device) __asm__("FUN_0808ee78");
    char m_pad0[184];
    CRecorderFunction512 m_function512;
    char m_pad272[588];
    CRecorderFunction1026 m_function1026;
    char m_pad948[312];
    CRecorderFunction1027 m_function1027;
    char m_pad1348[312];
    CRecorderFunction1028 m_function1028;
    char m_pad1748[312];
    CRecorderFunction1030 m_function1030;
    char m_pad2148[312];
    CRecorderFunction1031 m_function1031;
    char m_pad2548[312];
    CRecorderFunction1032 m_function1032;
    char m_pad2948[312];
    CRecorderFunction1033 m_function1033;
    char m_pad3348[312];
    CRecorderFunction1034 m_function1034;
    char m_pad3748[312];
    CRecorderFunction1035 m_function1035;
    char m_pad4148[312];
    CRecorderFunction1040 m_function1040;
    char m_pad4548[312];
    CRecorderFunction1041 m_function1041;
    char m_pad4948[312];
    CRecorderFunction1042 m_function1042;
    char m_pad5348[312];
    CRecorderFunction1043 m_function1043;
    char m_pad5748[312];
    CRecorderFunction1044 m_function1044;
    char m_pad6148[312];
    CRecorderFunction1045 m_function1045;
    char m_pad6548[312];
    CRecorderFunction1046 m_function1046;
    char m_pad6948[312];
    CRecorderFunction1047 m_function1047;
    char m_pad7348[312];
    CRecorderFunction1063 m_function1063;
    char m_pad7748[312];
    CRecorderFunction1051 m_function1051;
    char m_pad8148[312];
    CRecorderFunction1057 m_function1057;
    char m_pad8548[312];
    CRecorderFunction1058 m_function1058;
    char m_pad8948[312];
    CRecorderFunction1059 m_function1059;
    char m_pad9348[312];
    CRecorderFunction1054 m_function1054;
    char m_pad9748[312];
    CRecorderFunction1061 m_function1061;
    char m_pad10148[312];
    CRecorderFunction1062 m_function1062;
    char m_pad10548[312];
    CRecorderFunction1052 m_function1052;
    char m_pad10948[312];
    CRecorderFunction1048 m_function1048;
    char m_pad11348[312];
    CRecorderFunction1050 m_function1050;
    char m_pad11748[312];
    CRecorderFunction1049 m_function1049;
    char m_pad12148[312];
    CRecorderFunction1056 m_function1056;
    char m_pad12548[312];
    CRecorderFunction1280 m_function1280;
    char m_pad12948[312];
    CRecorderFunction1281 m_function1281;
    char m_pad13348[408];
    CRecorderFunction1282 m_function1282;
    char m_pad13844[292];
    CRecorderFunction1283 m_function1283;
    char m_pad14224[292];
    CRecorderFunction1284 m_function1284;
    char m_pad14604[292];
    CRecorderFunction1535 m_function1535;
    char m_pad14984[268];
    CRecorderFunction1536 m_function1536;
    char m_pad15340[312];
    CRecorderFunction1538 m_function1538;
    char m_pad15740[312];
    CRecorderFunction1539 m_function1539;
    char m_pad16140[312];
    CRecorderFunction1540 m_function1540;
    char m_pad16540[312];
    CRecorderFunction1542 m_function1542;
    char m_pad16940[312];
    CRecorderFunction1545 m_function1545;
    char m_pad17340[312];
    CRecorderFunction1546 m_function1546;
    char m_pad17740[312];
    CRecorderFunction1547 m_function1547;
    char m_pad18140[312];
    CRecorderVersion m_version;
    char m_pad18540[316];
    CRecorderGetVersion m_getVersion;
    char m_pad18944[316];
    CRecorderNotificationControl m_notificationControl;
    char m_pad19348[408];
};

class CRecorderService {
public:
    int connect() __asm__("FUN_08c5d65c");
    int disconnect() __asm__("FUN_08c5d4d0");
    void addListener(CMostDevImplD *listener) __asm__("FUN_08c6dc20");
    void removeListener(CMostDevImplD *listener) __asm__("FUN_08c6e32c");
};

class CRecorderSession {
public:
    CRecorderService *service() __asm__("FUN_08754eb8");
    CRecorderService *controller() __asm__("FUN_08754ecc");
    void removeListener(CMostDevImplD *listener) __asm__("FUN_08c6f068");
};

inline CMostStream &append(CMostStream &stream, const void *data, unsigned size)
{
    stream.write(data, size);
    return stream;
}

struct CRecorderEventData {
    int m_reason;
    unsigned short m_4;
    unsigned short m_functionId;
    int m_8;
    int m_12;
    int m_device;
};

struct CRecorderEvent {
    const CRecorderEventData &data() const { return *(const CRecorderEventData *)&m_reason; }
    char m_0[20];
    int m_reason;
    unsigned short m_24;
    unsigned short m_functionId;
    int m_28;
    int m_32;
    int m_device;
};

struct CRecorderMessage {
    unsigned short m_size;
    unsigned short m_transaction;
    unsigned char m_command;
    unsigned short m_functionId;
    unsigned short m_parameter;
};

class CRecorderReader {
public:
    CRecorderReader();
    int stopped() const { return m_stop != 0; }
    int run() __asm__("FUN_084e038c");

private:
    int m_0[5];
    int m_stop;
    int m_24[3];
};

struct CRecorderJobId {
    CRecorderJobId(const CRecorderJobId &other);
    int m_0[2];
};

class CRecorderJobs {
public:
    CRecorderJobs(const char *name, int threads);
    ~CRecorderJobs();
    CRecorderJobId start(CRecorderReader *reader) __asm__("FUN_08305dac");

private:
    int m_0[10];
};

class CInfotainmentRecorderDevImpl : public CMostDevImplA, public CMostDevImplB, public CMostDevImplC,
                                     public CMostDevImplD, public CMostDevImplE {
public:
    CInfotainmentRecorderDevImpl();
    virtual void activate();
    virtual ~CInfotainmentRecorderDevImpl();
    int openConnection() __asm__("FUN_084dbff8");
    void initVersions() __asm__("FUN_084dc0a4");
    void talkToRM(CRecorderMessage *message) __asm__("FUN_084dcbf0");
    void sendEntry(unsigned short functionId, CMostPayload *payload) __asm__("FUN_084dcc8c");
    void processSet(const CRecorderEvent &event) __asm__("FUN_084dccf4");
    void sendStartResult(unsigned short functionId, int value) __asm__("FUN_084dd04c");
    void sendGetBlockInfo() __asm__("FUN_084dd084");
    void sendNotification(int functionId, int enable) __asm__("FUN_084dd0b4");
    void notificationSet(int functionId, int device, int internal) __asm__("FUN_084dd0e8");
    void notificationDelete(int functionId, int device, int internal) __asm__("FUN_084ddf0c");
    void processNotificationControl(const CRecorderEvent &event) __asm__("FUN_084defb8");
    void processStartResult(const CRecorderEvent &event) __asm__("FUN_084df07c");
    void sendGetData(int first, int count, int limit) __asm__("FUN_084df280");
    void processGet(const CRecorderEvent &event) __asm__("FUN_084df2bc");
    void processEvent(const CRecorderEvent &event) __asm__("FUN_084df488");
    void processSessionEvent(const CRecorderEvent &event) __asm__("FUN_084df648");

private:
    CInfotainmentRecorderFblock *m_fblock;
    CRecorderSession *m_session;
    CRecorderJobs m_jobs;
    unsigned short m_transaction;
};

extern CHBTrace recorderTrace __asm__("d_09cdeb10");
extern int recorderFd __asm__("d_09cdeb0c");
int *errnoLocation() __asm__("FUN_0804acc0");

#endif
