#ifndef CMUSPAREPARTNUMBER_H
#define CMUSPAREPARTNUMBER_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"

void *operator new(unsigned size) throw();

class CEngineeringReturnCallback {
public:
    typedef void (CEngineeringAccessPresCtrlBase::*Method)(const EngKey &key, CHBString &value, const int &status);

    CEngineeringReturnCallback(CEngineeringAccessPresCtrlBase *object, Method method);
    void operator()(const EngKey &key, CHBString &value, const int &status) __asm__("FUN_08943ee8");

private:
    CEngineeringAccessPresCtrlBase *m_object;
    Method m_method;
};

CEngineeringReturnCallback *createReturnCallback(CEngineeringAccessPresCtrlBase *object, CEngineeringReturnCallback::Method method) __asm__("FUN_08943ea0");

class CEngineeringReturnCallbackPtr {
public:
    int operator==(CEngineeringReturnCallback *callback) const __asm__("FUN_08943f28");
    CEngineeringReturnCallback &operator*() const __asm__("FUN_08943f58");

private:
    CEngineeringReturnCallback *m_callback;
};

class CEngineeringReturnValue {
public:
    void request() __asm__("FUN_08943fb0");

protected:
    CHBString m_hardwareNumber;
    CHBString m_partNumber;
    int m_8;
    CEngineeringReturnCallbackPtr m_callback;
};

class CMUSparePartNumberClient {
public:
    virtual ~CMUSparePartNumberClient();

private:
    int m_data[6];
};

class CMUSparePartNumber : public CMUSparePartNumberClient, public CEngineeringReturnValue {
public:
    CMUSparePartNumber(CEngineeringReturnCallback *callback);
    void requestNumbers() __asm__("FUN_089543cc");

private:
    int m_data44[8];
};

#endif
