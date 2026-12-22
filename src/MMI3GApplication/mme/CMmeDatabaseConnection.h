#ifndef CMMEDATABASECONNECTION_H
#define CMMEDATABASECONNECTION_H

#pragma interface

#include "CDMSFacade.h"
#include "CGMmeDevCtrl.h"
#include "CMmeEvent.h"

class CMmeConnectTimer {
public:
    CMmeConnectTimer();
    ~CMmeConnectTimer();
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

struct CDmsResult {
    int isOk() const { return m_error == 0; }
    int m_error;
};

class CMmeDatabaseConnection {
public:
    virtual ~CMmeDatabaseConnection();
    virtual void onResult(int request, const CDmsResult &result) __asm__("FUN_083e2a2c");
    void setConnected(int isConnected) __asm__("FUN_083e2e8c");
    void onEvent(const CMmeEventMessage &message) __asm__("FUN_083e2c3c");
    void connect() __asm__("FUN_083e24c8");
    void disconnect() __asm__("FUN_083e244c");

private:
    enum EState { DISCONNECTED, CONNECTING, ATTACHING, CONNECTED, DISCONNECTING };

    void attach() __asm__("FUN_083e26d4");
    void activateTables() __asm__("FUN_083e27a4");
    void notifyTablesChanged(const CDmsStringList &tables) __asm__("FUN_08f95828");

    CDmsAdminService *m_service;
    int m_8[4];
    CGMmeDevCtrl *m_devCtrl;
    CDmsStringList m_sources;
    CDmsStringList m_names;
    int m_index;
    unsigned m_retries;
    int m_state;
    CMmeConnectTimer m_timer;
};

#endif
