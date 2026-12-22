#ifndef CSMSDEVICECONTROLLER_H
#define CSMSDEVICECONTROLLER_H

#pragma interface

#include "CSmsJob.h"

class CEncodedPdu {
public:
    virtual ~CEncodedPdu();
    virtual void pdu2();
    virtual void pdu3();
    virtual void pdu4();
    virtual void pdu5();
    virtual void pdu6();
    virtual void pdu7();
    virtual void pdu8();
    virtual void pdu9();
    virtual void pdu10();
    virtual void pdu11();
    virtual void pdu12();
    virtual void pdu13();
    virtual void pdu14();
    virtual void pdu15();
    virtual void pdu16();
    virtual void pdu17();
    virtual void pdu18();
    virtual void pdu19();
    virtual void pdu20();
    virtual void pdu21();
    virtual void pdu22();
    virtual void pdu23();
    virtual void pdu24();
    virtual void pdu25();
    virtual void pdu26();
    virtual void pdu27();
    virtual void pdu28();
    virtual void pdu29();
    virtual void pdu30();
    virtual void pdu31();
    virtual void pdu32();
    virtual void pdu33();
    virtual void pdu34();
    virtual void pdu35();
    virtual void pdu36();
    virtual void pdu37();
    virtual void pdu38();
    virtual void pdu39();
    virtual void pdu40();
    virtual void pdu41();
    virtual void pdu42();
    virtual void pdu43();
    virtual void pdu44();
    virtual void pdu45();
    virtual void pdu46();
    virtual void pdu47();
    virtual void pdu48();
    virtual void pdu49();
    virtual int encode(CHBString &data);
    virtual void pdu51();
    virtual int setConcatHeader(const CSmsConcatHeader8 &header);
    virtual int concatHeader(CSmsConcatHeader8 &header);
    virtual int setLongConcatHeader(const CSmsConcatHeader16 &header);
    virtual int longConcatHeader(CSmsConcatHeader16 &header);
    virtual void pdu56();
    virtual void pdu57();
    virtual void pdu58();
    virtual void pdu59();
    virtual void setNext(CEncodedPdu *next);
    virtual CEncodedPdu *next();
};

class CEncodedPduList {
public:
    CEncodedPduList();
    ~CEncodedPduList();
    CEncodedPdu *removeFirst() __asm__("FUN_08967d60");
    int count() const { return m_count; }

private:
    int m_count;
    CEncodedPdu *m_first;
    CEncodedPdu *m_last;
};

class CSubmitMessageEncoder : public CSmsSubmitMessage {
public:
    CSubmitMessageEncoder(const CSmsSubmitMessage &settings);
    CEncodedPduList encode(const CHBString &text, const CSmsAddress &destination) __asm__("FUN_08f78c5c");
};

class CSubmitPdu : public CSmsPdu {
public:
    CSubmitPdu(const CSmsSubmitMessage &submit);
    ~CSubmitPdu();
    int setDestination(const CSmsAddress &address) __asm__("FUN_08f78160");
    int setText(const CHBString &text) __asm__("FUN_08f783c4");
    int encode(CHBString &data) __asm__("FUN_08f78520");
};

class CSmsDeviceController;

class CDeviceSmsClient {
public:
    CDeviceSmsClient(CSmsDeviceController *controller, const char *role);
    virtual ~CDeviceSmsClient();

private:
    int m_0[12];
};

class CSmsGenObjectAccess {
public:
    CSmsGenObjectAccess();
    virtual int retrieveData(CSmsStorageBuffer *storage);
    virtual int createData(int *device, CSmsObject *message);
    virtual int modifyData(int *device, CSmsObject *message);
    virtual void abortOperation();
    void setController(CSmsDeviceController *controller) __asm__("FUN_0896ebfc");

private:
    CSmsDeviceController *m_controller;
    int m_0[58];
};

class CSmsJobScheduler {
public:
    CSmsJobScheduler(CSmsDeviceController *controller);
    ~CSmsJobScheduler();
    void addJob(CSmsJob *const &job) __asm__("FUN_089706a4");
    CSmsJob *sendJob() __asm__("FUN_089701f8");
    void jobFinished() __asm__("FUN_08970a40");

private:
    int m_0[2];
    CSmsDeviceController *m_controller;
};

class CSmsPcGenFSM {
public:
    CSmsPcGenFSM(CSmsJobScheduler *scheduler);
    ~CSmsPcGenFSM();
    void start() __asm__("FUN_08979c10");
    void addJob(CSmsJob *const &job) __asm__("FUN_089799e8");
    void trigger(int event) __asm__("FUN_08976c64");
    CSmsJob *&job() { return m_job; }
    CSmsBatchJob *&batch() { return m_batch; }
    void setJob(CSmsJob *job) { m_job = job; }
    void setBatch(CSmsBatchJob *batch) { m_batch = batch; }
    void reset()
    {
        m_job = 0;
        m_batch = 0;
        start();
    }

private:
    int m_0[70];
    CSmsJob *m_job;
    CSmsBatchJob *m_batch;
};

class CSmsDeviceController {
public:
    CSmsDeviceController(CSmsDeviceListener *listener, CStringList &roles, CSmsGenObjectAccess *access);
    virtual void device0();
    virtual void sendPdu(int request, const CSmsObject &object, int store, int mode) __asm__("FUN_08967db0");
    virtual void sendPdus(int request, const CSmsObjectList &objects, int store, int mode) __asm__("FUN_089687a0");
    virtual int sendText(int request, const CHBString &number, const CHBString &text, int store, int mode)
        __asm__("FUN_08968368");
    virtual void storePdu(int request, const CSmsObject &object, int storage);
    virtual int storeText(int request, const CHBString &number, const CHBString &text, int storage)
        __asm__("FUN_08967bd8");
    virtual void deleteObjects(int request, const CIdList &objects, int mode);
    virtual void setRead(int request, int object);
    virtual void setCenterNumber(int request, const CHBString &number);
    virtual ~CSmsDeviceController();

    CSmsDeviceListener *listener() __asm__("FUN_08967a14");
    CDeviceSmsClient *device() __asm__("FUN_08967930");
    void addJob(CSmsJob *job) __asm__("FUN_08967994");
    CSmsPcGenFSM *fsm() __asm__("FUN_08968034");
    CSmsGenObjectAccess *access() __asm__("FUN_08968046");
    void setGuard(int guard) __asm__("FUN_08967944");

private:
    CDeviceSmsClient **m_clients;
    CDeviceSmsClient *m_defaultClient;
    unsigned m_clientCount;
    CSmsGenObjectAccess *m_access;
    int m_ownsAccess;
    CSmsJobScheduler m_scheduler;
    CSmsPcGenFSM m_fsm;
    CSmsDeviceListener *m_listener;
    CDeviceSmsClient *m_device;
    CStorageList m_storages;
    CIdList m_objects;
};

#endif
