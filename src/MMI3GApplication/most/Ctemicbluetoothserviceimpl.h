#ifndef CTEMICBLUETOOTHSERVICEIMPL_H
#define CTEMICBLUETOOTHSERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

class CtemicbluetoothserviceReader : public Ctemicscpapi {
public:
    CtemicbluetoothserviceReader(const char *threadName, const char *serviceName, const char *connectionType);
    virtual ~CtemicbluetoothserviceReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);

private:
    int m_140[2];
};

class CtemicbluetoothserviceStub {
public:
    CtemicbluetoothserviceStub();
    virtual ~CtemicbluetoothserviceStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();

private:
    char m_4[104];
};

class CBluetoothWriter {
public:
    CBluetoothWriter(const char *threadName);
    virtual ~CBluetoothWriter();

private:
    char m_4[400];
};

class Ctemicbluetoothserviceimpl : public CtemicbluetoothserviceStub, public CHBMOSTDeviceStub, public CHBObject {
public:
    Ctemicbluetoothserviceimpl();
    virtual ~Ctemicbluetoothserviceimpl();

private:
    CMostSession *m_session;
    CBluetoothWriter *m_writer;
    CtemicbluetoothserviceReader *m_reader;
};

#endif
