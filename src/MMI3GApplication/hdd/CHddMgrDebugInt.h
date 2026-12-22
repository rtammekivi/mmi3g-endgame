#ifndef CHDDMGRDEBUGINT_H
#define CHDDMGRDEBUGINT_H

#pragma interface

#include "CHBTrace.h"
#include "CHddMgrJob.h"

enum EHddMgrResult { HDDMGR_OK = 512, HDDMGR_FAILED = 516 };

struct CHddMgrResultInfo {
    int m_command;
    int m_error;
    int m_data;
    int m_payload[6];
    CHddMgrRequester m_requester;
};

class CHddMgrMode {
public:
    int isDebug() const { return m_debug; }

private:
    int m_debug;
};

class CHddMgrDebugIntBase {
public:
    CHddMgrDebugIntBase();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setDebugMode(int on);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void responseDebugMode(const int &result, const int &error);
    virtual void responseSwitchToState(const int &result, const int &error);
    virtual void responseSetDriveStatus(const int &result, const int &error);
    virtual void responseSetTemperature(const int &result, const int &error);
    virtual void responseSetHeight(const int &result, const int &error);

protected:
    int getJob() __asm__("FUN_0806fb00");
    void setJob(int job) __asm__("FUN_0806f7f0");

    char m_4[104];
    CHddMgrMode m_mode;
    int m_112;
};

class CHddMgrDebugInt : public CHddMgrDebugIntBase {
public:
    CHddMgrDebugInt();
    void handleResult(const CHddMgrResultInfo &info) __asm__("FUN_08532e18");
    void requestDebugMode(const int &on) __asm__("FUN_08532f48");
    void requestSwitchToState(const int &state, const unsigned &delay) __asm__("FUN_08533034");
    void requestDbgSetDrvStatus() __asm__("FUN_08533160");
    void requestDbgSetTemperature(const int &temperature) __asm__("FUN_08533220");
    void requestDbgSetHeight(const int &height) __asm__("FUN_08533338");

private:
    int m_connected;
    int m_heightSet;
    int m_height;
    CHddMgrInt_Access *m_access;
};

#endif
