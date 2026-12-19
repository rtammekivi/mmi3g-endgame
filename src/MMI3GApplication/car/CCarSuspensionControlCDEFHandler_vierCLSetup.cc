/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVierCLSetup __asm__("d_09cff210");
extern const char s_0967e700[];

int propInt(const void *element) __asm__("FUN_0809e6ec");
int propByte(const void *element) __asm__("FUN_0809d03c");

class CCarSuspensionControlModel {
public:
    char *vierCLSetup() __asm__("FUN_091f376e");
};

class CCarSuspensionControlService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void updateAirSuspensionActualNiveau(const int &value);
    virtual void updateAirSuspensionTargetNiveau(const int &value);
    virtual void updateAirSuspensionLiftVehicle(int value);
    virtual void updateAirSuspensionSinkVehicle(int value);
    virtual void updateAirSuspensionLoadingMode(int value);
    virtual void updateAirSuspensionTrailerMode(int value);
    virtual void updateAirSuspensionCarJackMode(int value);
};

class CCarSuspensionControlCDEFHandler {
public:
    int toSetupValue(int value) __asm__("FUN_088765cc");
    void processStatusVierCLSetup(int error) __asm__("FUN_08876608");

    char m_pad0[16];
    CCarSuspensionControlService *m_service;
    char m_pad20[4];
    CCarSuspensionControlModel *m_model;
    char m_pad28[8];
    int m_vierCLSetupReceived;
};

void CCarSuspensionControlCDEFHandler::processStatusVierCLSetup(int error)
{
    CHBTrace trace(&traceVierCLSetup);
    if (error == 0) {
        m_vierCLSetupReceived = 1;
        if (m_service != 0) {
            char *rec = m_model->vierCLSetup();
            if (trace.isEnabled(64)) {
                int a = propByte(rec + 0x224);
                int b = propByte(rec + 0x20c);
                int c = propInt(rec + 0x1d0);
                int d = propInt(rec + 0x1e4);
                int e = propInt(rec + 0x1f8);
                trace.debug(s_0967e700, a, b, c, d, e);
            }
            int carJack = propInt(rec + 0x1bc);
            m_service->updateAirSuspensionCarJackMode(carJack);
            int trailer = propInt(rec + 0x1a8);
            m_service->updateAirSuspensionTrailerMode(trailer);
            int actual = toSetupValue(propByte(rec + 0x224));
            m_service->updateAirSuspensionActualNiveau(actual);
            int target = toSetupValue(propByte(rec + 0x20c));
            m_service->updateAirSuspensionTargetNiveau(target);
            int lift = propInt(rec + 0x1d0);
            m_service->updateAirSuspensionLiftVehicle(lift);
            int sink = propInt(rec + 0x1e4);
            m_service->updateAirSuspensionSinkVehicle(sink);
            int loading = propInt(rec + 0x1f8);
            m_service->updateAirSuspensionLoadingMode(loading);
        }
    }
}
