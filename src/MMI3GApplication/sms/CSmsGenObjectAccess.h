#ifndef CSMSGENOBJECTACCESS_H
#define CSMSGENOBJECTACCESS_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGObjectAccessDeviceClientBase.h"

class CIdList {
public:
    CIdList();
    ~CIdList();
    CIdList &operator=(const CIdList &other) __asm__("FUN_0832d5f8");
    int &operator[](int i) __asm__("FUN_080a0610");
    const int &operator[](int i) const __asm__("FUN_080a0610");
    const int &first() const __asm__("FUN_0896b274");
    int &last() __asm__("FUN_080d91c8");
    void append(const int &value) __asm__("FUN_0806dfe8");
    void removeLast() __asm__("FUN_080d91e0");
    void resize(int count, const int &fill) __asm__("FUN_0806de7c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CStringList {
public:
    CStringList();
    ~CStringList();
    const CHBString &operator[](int i) const __asm__("FUN_0806c590");
    void append(const CHBString &value) __asm__("FUN_08064d54");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    int m_default;
};

class CRecordList {
public:
    const CStringList &operator[](int i) const __asm__("FUN_0896b49c");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSmsObject {
public:
    CSmsObject();

    int m_objectId;
    int m_index;
    int m_status;
    CHBString m_number;
};

class CSmsObjectList {
public:
    void append(const CSmsObject &object) __asm__("FUN_0896516c");

private:
    int m_0[4];
};

struct CSmsDeviceObjects {
    int m_device;
    int m_4[3];
    CSmsObjectList m_objects;
};

class CSmsStorageBuffer {
public:
    CSmsDeviceObjects &operator[](int i) __asm__("FUN_08963310");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSmsGenOAIfActions;

class CSmsGenFSMBase {
public:
    CSmsGenFSMBase();
    virtual ~CSmsGenFSMBase();

private:
    int m_4[3];
};

class CSmsGenOAIfFSM : public CSmsGenFSMBase {
public:
    CSmsGenOAIfFSM(CSmsGenOAIfActions *actions);
    virtual ~CSmsGenOAIfFSM();
    void registerTrace() __asm__("FUN_08973ba0");
    void start() __asm__("FUN_089760fc");
    void init()
    {
        m_148 = 0;
        start();
    }
    const char *stateName() __asm__("FUN_08973cf8");
    void devicesPending(const CIdList &devices) __asm__("FUN_08973ec0");
    void next(int event) __asm__("FUN_089740b4");
    void requestModify() __asm__("FUN_08974820");
    void requestCreate() __asm__("FUN_08974948");
    void objectsReceived() __asm__("FUN_08974a70");
    void complexTypeFound() __asm__("FUN_08974b98");
    void objectTypeFound() __asm__("FUN_08974cc0");
    void abort() __asm__("FUN_08974de8");
    void responseDelete(const int &object) __asm__("FUN_08975828");
    void responseModify(const int &object) __asm__("FUN_08975990");
    void responseGetAll(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_08975af8");
    void responseGet(const CIdList &types, const CRecordList &records) __asm__("FUN_08975ccc");
    void objectTypesReceived(const CIdList &types) __asm__("FUN_08975e3c");
    void requestRetrieve() __asm__("FUN_08975fa4");
    const int &objectType() const { return m_objectType; }
    const int &complexType() const { return m_complexType; }
    void setObjectType(const int &type) { m_objectType = type; }
    void setComplexType(const int &type) { m_complexType = type; }

private:
    CSmsGenOAIfActions *m_actions;
    int m_targets[24];
    int m_state;
    int m_inAction;
    CIdList m_pending;
    int m_objectType;
    int m_complexType;
    int m_148;
};

class CSmsStorageAccess {
public:
    CSmsStorageAccess();
    virtual int retrieveData(CSmsStorageBuffer *storage) = 0;
    virtual int createData(int *device, CSmsObject *message) = 0;
    virtual int modifyData(int *device, CSmsObject *message) = 0;
    virtual void abortOperation() = 0;
    virtual int state() const = 0;

private:
    int m_4;
};

class CSmsGenOAIfActions {
public:
    CSmsGenOAIfActions();
    virtual ~CSmsGenOAIfActions();
    virtual void criticalError() = 0;
    virtual void discardObject() = 0;
    virtual void requestObjectTypes() = 0;
    virtual void requestObjectType(const CIdList &types) = 0;
    virtual void requestDevices() = 0;
    virtual void requestObjects() = 0;
    virtual void processNextObject() = 0;
    virtual void processNextDevice() = 0;
    virtual void requestComplexTypes() = 0;
    virtual void deleteObject() = 0;
    virtual void storeDevice(const int &device) = 0;
    virtual void storeObject(const int &error, const CIdList &types, const CRecordList &records) = 0;
    virtual void storeMessage(const int &error, const CIdList &types, const CRecordList &records) = 0;
    virtual void readObject() = 0;
    virtual void createObject() = 0;
    virtual void storeObjectId(const int &object) = 0;
    virtual void modifyObject() = 0;
    virtual void objectModified() = 0;
    virtual void operationAborted() = 0;
    virtual void operationFailed() = 0;
    virtual void objectDeleted() = 0;

private:
    int m_4;
};

class CSmsGenObjectAccess : public CSmsStorageAccess,
    public CSmsGenOAIfActions,
    public CSGObjectAccessDeviceClientBase {
public:
    CSmsGenObjectAccess();
    virtual int retrieveData(CSmsStorageBuffer *storage) __asm__("FUN_0896badc");
    virtual int createData(int *device, CSmsObject *message) __asm__("FUN_0896a69c");
    virtual int modifyData(int *device, CSmsObject *message) __asm__("FUN_0896a788");
    virtual void abortOperation() __asm__("FUN_0896a874");
    virtual int state() const __asm__("FUN_0896b12c");
    virtual void operationAborted() __asm__("FUN_0896a8d0");
    virtual void operationFailed() __asm__("FUN_0896a92c");
    virtual void operationFinished() __asm__("FUN_0896a988");
    virtual void requestObjects() __asm__("FUN_0896b770");
    virtual void requestComplexTypes() __asm__("FUN_0896b6e0");
    virtual void requestObjectTypes() __asm__("FUN_0896aa68");
    virtual void requestObjectType(const CIdList &types) __asm__("FUN_0896b298");
    virtual void requestDevices() __asm__("FUN_0896aa1c");
    virtual void criticalError() __asm__("FUN_0896a9d4");
    virtual void processNextObject() __asm__("FUN_0896ac6c");
    virtual void processNextDevice() __asm__("FUN_0896abec");
    virtual void discardObject() __asm__("FUN_0896ad04");
    virtual void storeObject(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896bc44");
    virtual void deleteObject() __asm__("FUN_0896ad54");
    virtual void storeDevice(const int &device) __asm__("FUN_0896adcc");
    virtual void storeMessage(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896b4e0");
    virtual void readObject() __asm__("FUN_0896ae40");
    virtual void createObject() __asm__("FUN_0896aeb8");
    virtual void storeObjectId(const int &object) __asm__("FUN_0896af74");
    virtual void modifyObject() __asm__("FUN_0896bec4");
    virtual void objectModified() __asm__("FUN_0896afe8");
    virtual void objectDeleted() __asm__("FUN_0896b14c");
    virtual void objectAccessReady() __asm__("FUN_0896a634");
    virtual void responseComplexTypes(const int &error, const CIdList &types, const CStringList &names) __asm__("FUN_0896b358");
    virtual void responseObjectTypes(const int &error, const CIdList &types) __asm__("FUN_0896b9f0");
    virtual void responseObjectType(const int &error, const CHBString &name) __asm__("FUN_0896b7e0");
    virtual void responseObjects(const int &error, const CIdList &objects) __asm__("FUN_0896b904");
    virtual void responseGetAll(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896ab58");
    virtual void responseGet(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896aac4");
    virtual void responseModify(const int &error, const int &object) __asm__("FUN_0896b020");
    virtual void responseDelete(const int &error, const int &object) __asm__("FUN_0896b0ac");

private:
    CSmsGenOAIfFSM m_fsm;
    CIdList m_devices;
    CIdList m_objects;
    CSmsStorageBuffer *m_storage;
    int *m_device;
    CSmsObject *m_message;
};

#endif
