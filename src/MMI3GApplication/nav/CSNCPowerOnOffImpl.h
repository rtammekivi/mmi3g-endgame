#ifndef CSNCPOWERONOFFIMPL_H
#define CSNCPOWERONOFFIMPL_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"

#pragma interface

struct SPowerRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_raw[9];
};

struct SPowerResult : public SNavCoreMessage {
    int m_error;
    int m_state;
};

class CNavLogger {
public:
    CNavLogger(const CHBString &name, int module);
    ~CNavLogger();
    void log(int level, const char *format, ...) __asm__("FUN_08df1e54");

private:
    int m_0[3];
};

class CPowerOnOffObject {
public:
    CPowerOnOffObject();
    virtual ~CPowerOnOffObject();

private:
    int m_4[4];
};

class CSNCPowerOnOffStub {
public:
    CSNCPowerOnOffStub();
    virtual ~CSNCPowerOnOffStub();
    virtual void v2();
    virtual void v3();
    virtual void setNavCorePoweredDown(const int &isPoweredDown);
    virtual void setUpdateIdleMode(int isIdle);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void requestPowerDown();
    virtual void v12();
    virtual void v13();

private:
    int m_4[30];
};

class CPowerOnOffRingReader {
public:
    CPowerOnOffRingReader();
    virtual ~CPowerOnOffRingReader();
    virtual void readRingSpeicher();
};

class CSNCPowerOnOffImpl : public CPowerOnOffObject, public CSNCPowerOnOffStub, public CPowerOnOffRingReader {
public:
    CSNCPowerOnOffImpl();
    virtual ~CSNCPowerOnOffImpl();
    virtual void requestPowerDownNavCore() __asm__("FUN_081e8d24");
    virtual void requestCancelPowerDown() __asm__("FUN_081e8ce0");
    virtual void requestUpdateIdleMode(const int &isIdle) __asm__("FUN_081e8cb0");
    virtual void requestPowerUp() __asm__("FUN_081e8c8c");
    virtual void requestIsUpdateIdleMode() __asm__("FUN_081e8c68");
    virtual void readRingSpeicher() __asm__("FUN_081e8eb0");

private:
    void setNotification(int isStopped) __asm__("FUN_081e8ec4");
    void sendOrder(int order) __asm__("FUN_081e8b8c");
    void readRing() __asm__("FUN_081e8db0");
    void readIsPoweredDown(const SNavCoreMessage *message) __asm__("FUN_081e8d5c");
    void readRequestPowerDown(const SNavCoreMessage *message) __asm__("FUN_081e8d7c");
    void readIsUpdateIdleMode(const SNavCoreMessage *message) __asm__("FUN_081e8d92");

    int m_channel;
    CNavLogger m_logger;
};

extern CNavCoreRingSpeicher powerRingSpeicher __asm__("d_09a76624");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
