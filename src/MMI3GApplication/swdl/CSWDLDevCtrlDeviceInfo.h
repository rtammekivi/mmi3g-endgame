#ifndef CSWDLDEVCTRLDEVICEINFO_H
#define CSWDLDEVCTRLDEVICEINFO_H

#pragma interface

#include "CSWDLDevCtrl.h"

class CSWDLDevCtrlDeviceInfo;

class CSwdlDeviceInfoStateBase {
public:
    virtual ~CSwdlDeviceInfoStateBase();
};

class CSwdlDeviceInfoState : public CSwdlDeviceInfoStateBase {
public:
    CSwdlDeviceInfoState(CSWDLDevCtrlDeviceInfo *controller);
    int m_4[11];
};

class CSwdlDeviceInfoState2 : public CSwdlDeviceInfoStateBase {
public:
    CSwdlDeviceInfoState2(CSWDLDevCtrlDeviceInfo *controller);
    int m_4[32];
};

class CSwdlDeviceInfoState3 : public CSwdlDeviceInfoStateBase {
public:
    CSwdlDeviceInfoState3(CSWDLDevCtrlDeviceInfo *controller);
    int m_4[2];
};

class CSwdlDeviceInfoState4 : public CSwdlDeviceInfoStateBase {
public:
    CSwdlDeviceInfoState4(CSWDLDevCtrlDeviceInfo *controller);
    int m_4[3];
};

class CSPHSwdlDeviceInfoStub {
public:
    virtual ~CSPHSwdlDeviceInfoStub();
    virtual void v2();
    virtual void requestGetMode();
    virtual void v4();
    virtual void requestSetMode(const int &mode);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    void setMode(const int &mode) __asm__("FUN_086326e8");
    void setDownloadProgress(const CHBString &text) __asm__("FUN_08632650");

    int m_4[28];
    int m_mode;
};

class CSWDLDevCtrlDeviceInfoClient {
public:
    virtual ~CSWDLDevCtrlDeviceInfoClient();
    virtual void onDownloadEvent(const CSwdlVersionEvent &event);
    void detach() __asm__("FUN_0860a250");

    int m_4[3];
};

class CSwdlHmiEventData {
public:
    CSwdlHmiEventData(int id, int, int, const CHBString &from, const CHBString &to, int, int);
    ~CSwdlHmiEventData();

    int m_0[11];
};

struct CSwdlHmiEvent {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();
};

CSwdlHmiEvent *createHmiEvent(const CSwdlHmiEventData &data) __asm__("FUN_08612d84");
CHBString eventText(const CSwdlDownloadState &event) __asm__("FUN_08609ed0");

class CSWDLDevCtrlDeviceInfo : public CSWDLDevCtrlBase,
                               public CSPHSwdlDeviceInfoStub,
                               public CSWDLDevCtrlDeviceInfoClient {
public:
    virtual ~CSWDLDevCtrlDeviceInfo();
    virtual void requestGetMode();
    virtual void requestSetMode(const int &mode);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void onDownloadEvent(const CSwdlVersionEvent &event);

private:
    CSwdlDeviceInfoStateBase *m_state;
};

#endif
