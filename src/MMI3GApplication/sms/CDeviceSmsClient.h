#ifndef CDEVICESMSCLIENT_H
#define CDEVICESMSCLIENT_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelephonyDeviceSMSClientBase.h"

class CStorageList {
public:
    CStorageList();
    ~CStorageList();
    const int &operator[](int i) const __asm__("FUN_084a2f40");
    void append(const int &storage) __asm__("FUN_084a39f4");
    int indexOf(const int &storage) const __asm__("FUN_0896f1d8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CIndexList {
public:
    CIndexList &operator=(const CIndexList &other) __asm__("FUN_0832d5f8");
    const int &operator[](int i) const __asm__("FUN_080a0610");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CErrorList {
public:
    const int &operator[](int i) const __asm__("FUN_0896f690");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSmsMessage;

class CSmsJobResult {
protected:
    CSmsJobResult() {}
    ~CSmsJobResult() {}

private:
    void *m_vtable;
};

class CSmsReadResult : public CSmsJobResult {
public:
    CSmsReadResult(const int &index, const CSmsMessage &message);
    ~CSmsReadResult();

private:
    int m_data[3];
};

class CSmsStoragePropertiesResult : public CSmsJobResult {
public:
    CSmsStoragePropertiesResult(const CStorageList &storages, const CIndexList &sizes, const CIndexList &used);
    ~CSmsStoragePropertiesResult();

private:
    int m_data[4];
};

class CSmsIndexListResult : public CSmsJobResult {
public:
    CSmsIndexListResult(const CIndexList &indices);
    ~CSmsIndexListResult();

private:
    int m_data[5];
};

class CSmsStorageListResult : public CSmsJobResult {
public:
    CSmsStorageListResult(const CStorageList &storages);
    ~CSmsStorageListResult();

private:
    int m_data[5];
};

class CSmsJob {
public:
    virtual ~CSmsJob();
    virtual void response(const CSmsJobResult &result);
};

class CSmsPcGenFSM {
public:
    CSmsJob *&job() { return m_job; }
    void messageRead() __asm__("FUN_08978c58");
    void indicesReceived() __asm__("FUN_08978f88");
    void downloadFinished() __asm__("FUN_089790b0");
    void storagePropertiesReceived() __asm__("FUN_089791d8");
    void storagesReceived() __asm__("FUN_08979300");
    void deviceConnected() __asm__("FUN_08979428");
    void centerNumberReceived(const CHBString &number) __asm__("FUN_08979830");
    void requestFailed() __asm__("FUN_08979fb4");
    void deviceDisconnected() __asm__("FUN_0897a100");

private:
    int m_0[70];
    CSmsJob *m_job;
};

class CSmsPresentationView {
public:
    virtual ~CSmsPresentationView();
    virtual void view2();
    virtual void view3();
    virtual void setMemoryOverflow(bool overflow);
};

class CStorageSwitch {
public:
    int switchStorages(const CStorageList &storages) __asm__("FUN_084d11dc");
};

class CDeviceSmsClient;

class CSmsDeviceController {
public:
    CSmsPresentationView *view() __asm__("FUN_08967a14");
    CDeviceSmsClient *device() __asm__("FUN_08968024");
    CSmsPcGenFSM *fsm() __asm__("FUN_08968034");
    void setDevice(CDeviceSmsClient *device) __asm__("FUN_08968056");
    CStorageSwitch *storageSwitch() __asm__("FUN_08968066");
    CIndexList &indices() __asm__("FUN_0896807a");
};

enum {
    SMS_MEMSTATE_UNDEFINED,
    SMS_MEMSTATE_FREE,
    SMS_MEMSTATE_FULL,
    SMS_MEMSTATE_OVERFLOW
};

class CDeviceSmsClient : public CSGTelephonyDeviceSMSClientBase {
public:
    CDeviceSmsClient(CSmsDeviceController *controller, const char *name);
    virtual ~CDeviceSmsClient();
    void updateMemoryState(const int &state, const int &valid) __asm__("FUN_0896ee24");
    void connected() __asm__("FUN_0896efb0");
    void disconnected() __asm__("FUN_0896f054");
    void responseReadMessage(const int &error, const int &index, const CSmsMessage &message) __asm__("FUN_0896f2b0");
    void responseCenterNumber(const CHBString &number, int, const int &error) __asm__("FUN_0896f4e4");
    void responseDownload(const int &error, const CErrorList &errors) __asm__("FUN_0896f6c4");
    void responseStorageProperties(const int &error, const CStorageList &storages, const CIndexList &sizes,
                                   const CIndexList &used) __asm__("FUN_0896f7a0");
    void responseIndices(const int &error, const CIndexList &indices) __asm__("FUN_0896f8bc");
    void switchStorages(const CStorageList &storages) __asm__("FUN_0896f994");
    void responseSupportedStorages(const int &error, const CStorageList &storages) __asm__("FUN_0896fa20");
    int requestSwitchStorages(const CStorageList &storages) __asm__("FUN_0896ede4");

private:
    CSmsDeviceController *m_controller;
    CStorageList m_storages;
    CHBString m_name;
};

#endif
