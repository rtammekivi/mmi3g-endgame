#ifndef CSMSGENOBJECTACCESS_H
#define CSMSGENOBJECTACCESS_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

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

class CSmsGenOAIfFSM {
public:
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
    int m_0[35];
    int m_objectType;
    int m_complexType;
    int m_148;
};

class CObjectAccessProxy {
public:
    int requestCreate(void *client, const int &device, const int &type, const CHBString &name,
                      const int &flags) __asm__("FUN_084c8afc");
};

class CSmsGenObjectAccessClientIf {
public:
    int requestObjectType(const int &type) __asm__("FUN_0896a454");
    int requestObjects(const int &device, const int &type) __asm__("FUN_0896a494");
    int requestDelete(const int &object) __asm__("FUN_0896a4d8");
    int requestCreate(const int &device, const int &type, const CHBString &name, const int &flags) __asm__("FUN_0896a518");
    int requestModify(const int &object, const int &type, const CStringList &values) __asm__("FUN_0896a5a0");
    int requestComplexTypes(const int &object) __asm__("FUN_0896a5e8");

private:
    int m_0[5];
    CObjectAccessProxy *m_proxy;
    int m_24;
};

class CSmsGenObjectAccess {
public:
    int retrieveData(CSmsStorageBuffer *storage) __asm__("FUN_0896badc");
    int createData(int *device, CSmsObject *message) __asm__("FUN_0896a69c");
    int modifyData(int *device, CSmsObject *message) __asm__("FUN_0896a788");
    void operationAborted() __asm__("FUN_0896a8d0");
    void operationFinished() __asm__("FUN_0896a988");
    void requestObjects() __asm__("FUN_0896b770");
    void requestComplexTypes() __asm__("FUN_0896b6e0");
    void requestObjectType(const CIdList &types) __asm__("FUN_0896b298");
    void processNextObject() __asm__("FUN_0896ac6c");
    void processNextDevice() __asm__("FUN_0896abec");
    void storeObject(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896bc44");
    void deleteObject() __asm__("FUN_0896ad54");
    void storeDevice(const int &device) __asm__("FUN_0896adcc");
    void storeMessage(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896b4e0");
    void readObject() __asm__("FUN_0896ae40");
    void createObject() __asm__("FUN_0896aeb8");
    void storeObjectId(const int &object) __asm__("FUN_0896af74");
    void modifyObject() __asm__("FUN_0896bec4");
    void responseComplexTypes(const int &error, const CIdList &types, const CStringList &names) __asm__("FUN_0896b358");
    void responseObjectTypes(const int &error, const CIdList &types) __asm__("FUN_0896b9f0");
    void responseObjectType(const int &error, const CHBString &name) __asm__("FUN_0896b7e0");
    void responseObjects(const int &error, const CIdList &objects) __asm__("FUN_0896b904");
    void responseGetAll(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896ab58");
    void responseGet(const int &error, const CIdList &types, const CRecordList &records) __asm__("FUN_0896aac4");
    void responseModify(const int &error, const int &object) __asm__("FUN_0896b020");
    void responseDelete(const int &error, const int &object) __asm__("FUN_0896b0ac");

private:
    int m_0[4];
    CSmsGenObjectAccessClientIf m_client;
    CSmsGenOAIfFSM m_fsm;
    CIdList m_devices;
    CIdList m_objects;
    CSmsStorageBuffer *m_storage;
    int *m_device;
    CSmsObject *m_message;
};

#endif
