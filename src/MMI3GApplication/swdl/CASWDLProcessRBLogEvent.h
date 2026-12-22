#ifndef CASWDLPROCESSRBLOGEVENT_H
#define CASWDLPROCESSRBLOGEVENT_H

#pragma interface

#include "CHBNetBlockInformationClientBase.h"
#include "CHBString.h"
#include "CSGMostSubsystemClientBase.h"
#include "CSGOnOffClientBase.h"

class CRBLogFblock;
class CSWDataList;
class CSWNotification;
class CSWString;

class CASWDLEventProcessor {
public:
    CASWDLEventProcessor();
    virtual ~CASWDLEventProcessor();
    virtual void onNotification(CSWNotification *event) = 0;
};

class CRBLogMessageClient {
public:
    CRBLogMessageClient();
    virtual ~CRBLogMessageClient();
    virtual void onNotification(CSWNotification *event) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLRequestHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void begin(int request);
    virtual void v3();
    virtual void onBlock(const CSWString &name, int device, int number, int size, int offset, int flags, const CSWDataList &data, int request);
    virtual void v5();
    virtual void onDevice(const CSWString &name, int device, int number, int request);
    virtual void onModule(const CSWString &name, const CSWString &device, int number, const CSWString &version, const CSWString &state, int request);
    virtual void onApplication(const CSWString &name, const CSWString &device, int number, const CSWString &version, int request);
    virtual void onResult(const CSWString &name, const CSWString &device, int number, int result, int request);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void onVersion(int version, int request);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void onDisconnected();
    virtual void onConnected();
};

class CASWDLRequestReader {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void readBlock(CSWString &name, int &device, int &number, int &size, int &offset, int &flags, CSWDataList &data, int request);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void readDevice(CSWString &name, int &device, int &number, int request);
    virtual void readModule(CSWString &name, CSWString &device, int &number, CSWString &version, CSWString &state, int request);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void readApplication(CSWString &name, CSWString &device, int &number, CSWString &version, int request);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void readResult(CSWString &name, CSWString &device, int &number, int &result, int request);
};

class CASWDLProcessRBLogEvent : public CASWDLEventProcessor,
                                public CRBLogMessageClient,
                                public CHBNetBlockInformationClientBase,
                                public CSGOnOffClientBase,
                                public CSGMostSubsystemClientBase {
public:
    CASWDLProcessRBLogEvent(unsigned instance, CASWDLRequestReader *reader, CASWDLRequestHandler *handler);
    virtual ~CASWDLProcessRBLogEvent();
    virtual void onNotification(CSWNotification *event) __asm__("FUN_086a5478");
    virtual int onNetBlock(const int &block, const int &state) __asm__("FUN_086a4d48");
    virtual int onOnOff(const int &state) __asm__("FUN_086a4db0");
    virtual int onSubsystem(const int &state) __asm__("FUN_086a4e04");

private:
    void dispatch(CSWNotification *event) __asm__("FUN_086a52f0");
    void processBlock(CSWNotification *event) __asm__("FUN_086a5214");
    void onBlockEvent(CSWNotification *event) __asm__("FUN_086a52b8");
    void onFileEvent(CSWNotification *event) __asm__("FUN_086a4558");
    void onDeviceEvent(CSWNotification *event) __asm__("FUN_086a45e4");
    void processDevice(CSWNotification *event) __asm__("FUN_086a457c");
    void onModuleEvent(CSWNotification *event) __asm__("FUN_086a46ac");
    void processModule(CSWNotification *event) __asm__("FUN_086a4608");
    void onApplicationEvent(CSWNotification *event) __asm__("FUN_086a4760");
    void processApplication(CSWNotification *event) __asm__("FUN_086a46d0");
    void onResultEvent(CSWNotification *event) __asm__("FUN_086a480c");
    void processResult(CSWNotification *event) __asm__("FUN_086a4788");
    void onEvent34(CSWNotification *event) __asm__("FUN_086a4878");
    void onEvent35(CSWNotification *event) __asm__("FUN_086a48ec");
    void onEvent36(CSWNotification *event) __asm__("FUN_086a4960");
    void onEvent48(CSWNotification *event) __asm__("FUN_086a49e0");
    void onEvent49(CSWNotification *event) __asm__("FUN_086a4a4c");
    void onVersionEvent(CSWNotification *event) __asm__("FUN_086a4b48");
    void processVersion(CSWNotification *event) __asm__("FUN_086a4ab4");
    void onEvent256(CSWNotification *event) __asm__("FUN_086a4a8c");
    void onEvent272(CSWNotification *event) __asm__("FUN_086a4bac");
    void onEvent512(CSWNotification *event) __asm__("FUN_086a4c44");
    void onEvent3327(CSWNotification *event) __asm__("FUN_086a4cf4");

    CASWDLRequestHandler *m_handler;
    CASWDLRequestReader *m_reader;
    CRBLogFblock *m_fblock;
    int m_connected;
    int m_onOffReady;
    int m_subsystemReady;
};

#endif
