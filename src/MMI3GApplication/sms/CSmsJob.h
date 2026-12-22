#ifndef CSMSJOB_H
#define CSMSJOB_H

#pragma interface

#include "CSmsPresentationController.h"

enum {
    SMS_JOB_DOWNLOAD = 1,
    SMS_JOB_INCOMING = 4,
    SMS_JOB_SEND = 6,
    SMS_JOB_BATCH = 10
};

class CSmsJobResult {
public:
    int kind() const { return m_kind; }

private:
    void *m_vtable;
    int m_kind;
};

class CSmsJob {
public:
    CSmsJob(int request, int type, int priority, int valid, CSmsDeviceListener *listener);
    virtual ~CSmsJob();
    virtual void response(const CSmsJobResult &result) __asm__("FUN_0896ea88");
    virtual void finish();
    virtual void objectMoved(int newStorage, int oldId, int storage, int newId);

    int type() const { return m_type; }
    int priority() const { return m_priority; }
    int valid() const { return m_valid; }
    void setValid(int valid) { m_valid = valid; }

protected:
    int m_request;
    int m_priority;
    int m_type;
    CSmsDeviceListener *m_listener;
    int m_valid;
};

class CSmsJobList {
public:
    CSmsJobList();
    CSmsJobList(const CSmsJobList &other);
    void append(CSmsJob *const &job) __asm__("FUN_08968784");
    ~CSmsJobList();
    CSmsJob *&operator[](int i) __asm__("FUN_0896cb8c");
    CSmsJob *const &operator[](int i) const __asm__("FUN_0896d278");
    void invalidate() __asm__("FUN_0896e584");
    int count() const { return m_count; }
    void reset() { m_default = 0; }

private:
    int m_count;
    int m_capacity;
    CSmsJob **m_data;
    CSmsJob *m_default;
};

class CSmsJobQueue {
public:
    static CSmsJobQueue *instance() __asm__("FUN_0896e7a4");
    const CSmsJobList &jobs() __asm__("FUN_0896e574");
};

class CSmsSendJob : public CSmsJob {
public:
    CSmsSendJob(int request, CSmsDeviceListener *listener, const CSmsObject &object, const int &mode, int store);
    int store() const { return m_store; }
    int mode() const { return m_mode; }
    const CSmsObject &object() const { return m_object; }

private:
    int m_store;
    CSmsObject m_object;
    int m_mode;
    int m_result[2];
};

class CSmsIncomingJob : public CSmsJob {
public:
    CSmsIncomingJob();
    const int &storage() const { return m_storage; }
    const int &index() const { return m_index; }

private:
    int m_storage;
    int m_index;
};

class CSmsBatchJob : public CSmsJob {
public:
    CSmsBatchJob(int request, CSmsDeviceListener *listener, const CSmsJobList &jobs);
    virtual void addJob(CSmsJob *job) = 0;
    int jobCount() __asm__("FUN_0896ca6e");

protected:
    CSmsJobList m_jobs;
};

class CSmsBatchSendJob : public CSmsBatchJob {
public:
    CSmsBatchSendJob(int request, CSmsDeviceListener *listener, const CSmsJobList &jobs);
    virtual void addJob(CSmsJob *job) __asm__("FUN_0896c8d4");
    CSmsObjectList &objects() { return m_objects; }

private:
    int m_mode;
    int m_store;
    CSmsObjectList m_objects;
};

class CSmsStatusJob : public CSmsJob {
public:
    CSmsStatusJob();
    virtual void finish() __asm__("FUN_0896d2ac");

private:
    int m_oldDevice;
    int m_objectId;
    int m_newDevice;
    CSmsObject m_object;
};

class CSmsDeleteJob : public CSmsJob {
public:
    CSmsDeleteJob();
    virtual void objectMoved(int newStorage, int oldId, int storage, int newId) __asm__("FUN_0896d5ec");

private:
    CIdList m_objects;
};

class CStorageList {
public:
    CStorageList();
    ~CStorageList();
    const int &operator[](int i) const __asm__("FUN_0896dfc0");
    void resize(int count, const int &fill) __asm__("FUN_084a3888");

private:
    int m_data[4];
};

class CDeviceIndex {
public:
    CDeviceIndex();

private:
    int m_data[4];
};

class CSmsDownloadJob : public CSmsJob {
public:
    CSmsDownloadJob(int request, CSmsDeviceListener *listener);
    virtual void response(const CSmsJobResult &result) __asm__("FUN_0896dce4");
    virtual void finish() __asm__("FUN_0896dff4");
    virtual void storagesReceived(const CSmsJobResult &result);
    virtual void propertiesReceived(const CSmsJobResult &result);
    virtual void messageReceived(const CSmsJobResult &result);

private:
    CStorageList m_storages;
    CDeviceIndex m_devices;
    CIdList m_sizes;
    CIdList m_used;
    CIdList m_indices;
    CSmsStorageBuffer m_buffer;
};

#endif
