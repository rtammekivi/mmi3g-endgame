#ifndef CTEMICBLUETOOTHDIAGNOSEAPI_H
#define CTEMICBLUETOOTHDIAGNOSEAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

class CHBStringList {
public:
    CHBStringList(int capacity);
    ~CHBStringList();
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");
    void resize(int count) __asm__("FUN_0806c5c4");
    void insert(int index, int count, const CHBString *values) __asm__("FUN_08064c00");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CtemicbluetoothdiagnoseapiListener : public CtemicscpapiListener {
public:
    virtual int respOpen(int rc, CtemicscpCallback *cookie);
    virtual int respClose(int rc, CtemicscpCallback *cookie);
    virtual int respExecute(const CHBStringList &names, const CHBStringList &values, int rc, CtemicscpCallback *cookie);
    virtual void respIntegrityVersionRead(const CHBString &version);
};

class Ctemicbluetoothdiagnoseapi : public Ctemicscpapi {
public:
    Ctemicbluetoothdiagnoseapi();
    virtual ~Ctemicbluetoothdiagnoseapi();
    virtual char **ctrlStrings() __asm__("FUN_0922c87c");
    virtual const char *name() __asm__("FUN_0922c890");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_0922c8a4");
    virtual void registered() __asm__("FUN_0922cf0c");
    virtual int onIntegrityGetVersionList() __asm__("FUN_0922cf34");
    virtual int onOpen(CtemicscpCallback *cookie, int mode) __asm__("FUN_0922cb3c");
    virtual int onExecute(CtemicscpCallback *cookie, const CHBStringList &params) __asm__("FUN_0922d204");
    virtual int onClose(CtemicscpCallback *cookie) __asm__("FUN_0922cdac");
    virtual int isRegistered() __asm__("FUN_0922cf20");
    virtual void respOpen(CtemicbluetoothdiagnoseapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922cd1c");
    virtual void respExecute(CtemicbluetoothdiagnoseapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922d3a0");
    virtual void respClose(CtemicbluetoothdiagnoseapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0922ce7c");
    virtual int respIntegrityVersionRead(CtemicbluetoothdiagnoseapiListener *listener, GCFStruct *gcf)
        __asm__("FUN_0922cfdc");
    virtual int getErrorCode(GCFStruct *gcf) __asm__("FUN_0922d144");

    int m_registered;
};

#endif
