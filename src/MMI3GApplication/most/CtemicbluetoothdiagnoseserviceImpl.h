#ifndef CTEMICBLUETOOTHDIAGNOSESERVICEIMPL_H
#define CTEMICBLUETOOTHDIAGNOSESERVICEIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo bluetoothDiagnoseTrace __asm__("d_09d08d28");

template <> CHBList<CHBString>::CHBList(int capacity);
template <> CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template <> CHBList<CHBString>::~CHBList();

class CtemicbluetoothdiagnoseserviceReader : public Ctemicscpapi {
public:
    CtemicbluetoothdiagnoseserviceReader(const char *threadName, const char *connectionType);
    virtual ~CtemicbluetoothdiagnoseserviceReader();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual void onRegistered();
    virtual int DiagOpen(CtemicscpCallback *callback, int mode, CHBList<CHBString> parameters);
    virtual int DiagExecute(CtemicscpCallback *callback, CHBList<CHBString> parameters);
    virtual int DiagClose(CtemicscpCallback *callback);
    virtual int isUp();

private:
    int m_140;
};

class CtemicbluetoothdiagnoseserviceStub {
public:
    CtemicbluetoothdiagnoseserviceStub();
    virtual ~CtemicbluetoothdiagnoseserviceStub();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void requestDiagOpen(const int &mode, const CHBList<CHBString> &parameters);
    virtual void requestDiagExecute(const CHBList<CHBString> &parameters);
    virtual void requestDiagClose();
    virtual void responseDiagOpen(const int &result, const int &error);
    virtual void responseDiagExecute(const int &result, const int &error, const CHBList<CHBString> &names, const CHBList<CHBString> &values);
    virtual void responseDiagClose(const int &result, const int &error);
    virtual void d11();
    virtual void d12();

private:
    char m_4[112];
};

class CtemicbluetoothdiagnoseserviceClient : public CtemicscpapiListener {
public:
    CtemicbluetoothdiagnoseserviceClient();
    virtual int RespDiagOpen(int result);
    virtual int RespDiagClose(int result);
    virtual int RespDiagExecute(const CHBList<CHBString> &names, const CHBList<CHBString> &values, int result);
    virtual void onDisconnected();
};

class CtemicbluetoothdiagnoseserviceImpl : public CtemicbluetoothdiagnoseserviceStub,
                                           public CHBObject,
                                           public CtemicbluetoothdiagnoseserviceClient {
public:
    CtemicbluetoothdiagnoseserviceImpl();
    virtual ~CtemicbluetoothdiagnoseserviceImpl();
    virtual void requestDiagOpen(const int &mode, const CHBList<CHBString> &parameters);
    virtual void requestDiagExecute(const CHBList<CHBString> &parameters);
    virtual void requestDiagClose();
    virtual void connected(Ctemicscpapi *api);
    virtual void disconnected(Ctemicscpapi *api);
    virtual void onDisconnected();
    virtual int RespDiagOpen(int result);
    virtual int RespDiagClose(int result);
    virtual int RespDiagExecute(const CHBList<CHBString> &names, const CHBList<CHBString> &values, int result);
    virtual int translateResult(int result);

private:
    CtemicbluetoothdiagnoseserviceReader *m_reader;
};

#endif
