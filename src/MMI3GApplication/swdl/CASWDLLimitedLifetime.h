#ifndef CASWDLLIMITEDLIFETIME_H
#define CASWDLLIMITEDLIFETIME_H

#pragma interface

#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSPHPersistenceClientBase.h"
#include "CSwdlTimerHandler.h"

class CSwdlEngineeringAttribute {
public:
    void setEngineering(int engineering) __asm__("FUN_0862f628");
};

class CSwdlStub {
public:
    void metaInfoChecked(int valid) __asm__("FUN_08616d68");

    char m_0[40];
    CSwdlEngineeringAttribute m_engineering;
};

class CASWDLLimitedLifetime : public CSPHPersistenceClientBase, public CSwdlTimerHandler {
public:
    enum { NameSpace = 3, CountdownKey = 0x120000, VersionKey = 0x120001, Unlimited = 0xa0d1 };

    CASWDLLimitedLifetime(CSwdlStub *stub);
    virtual ~CASWDLLimitedLifetime();
    virtual void responseWriteInt(int nameSpace, long long key, const int &error) __asm__("FUN_0863aec4");
    virtual void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_0863b254");
    virtual void responseWriteString(int nameSpace, long long key, const int &error) __asm__("FUN_0863a5cc");
    virtual void responseReadString(int nameSpace, long long key, const CHBString &value, const int &error)
        __asm__("FUN_0863b17c");
    virtual void onTimer(int timer) __asm__("FUN_0863a6b0");
    void checkMetaInfo() __asm__("FUN_0863ab08");
    int setExpectedVersion(const CHBString &version) __asm__("FUN_0863a89c");

private:
    void versionWritten(int success) __asm__("FUN_0863a4f8");
    CHBString currentVersion() __asm__("FUN_0863a854");
    unsigned countdown() __asm__("FUN_0863a9e0");
    void writeCountdown(unsigned value) __asm__("FUN_0863aa18");
    int isMetaInfoEngineering() __asm__("FUN_0863aa8c");
    int isMetaInfoSigned() __asm__("FUN_0863aabc");
    int mapVersionString(const CHBString &version) __asm__("FUN_0863ac38");
    void updateEngineering() __asm__("FUN_0863adfc");
    void lifetimeExpired() __asm__("FUN_0863afd0");
    void gotInfoFromPersistence() __asm__("FUN_0863afec");
    void write(int nameSpace, long long key, int value) __asm__("FUN_08588fe0");
    void write(int nameSpace, long long key, const CHBString &value) __asm__("FUN_0860a070");

    CSwdlTimer m_readTimer;
    CSwdlTimer m_writeIntTimer;
    CSwdlTimer m_writeStringTimer;
    CSwdlStub *m_stub;
    unsigned m_countdown;
    unsigned m_newCountdown;
    int m_countdownRead;
    CHBString m_newVersion;
    CHBString m_expectedVersion;
    CHBString m_currentVersion;
    int m_versionRead;
    int m_7c;
    int m_resultPending;
};

#endif
