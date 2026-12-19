/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVierCLProfil __asm__("d_09cff228");
extern const char s_0967e6a0[];

int propByte(const void *element) __asm__("FUN_0809d03c");
const char *suspensionProfileString(int profile) __asm__("FUN_088798f4");

class CCarSuspensionControlModel {
public:
    char *vierCLProfil() __asm__("FUN_091f3746");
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
    virtual void updateAirSuspensionActiveProfile(const int &profile);
};

class CCarSuspensionControlCDEFHandler {
public:
    int toProfile(int value) __asm__("FUN_088762fc");
    void processStatusVierCLProfil(int error) __asm__("FUN_08876340");

    char m_pad0[16];
    CCarSuspensionControlService *m_service;
    char m_pad20[4];
    CCarSuspensionControlModel *m_model;
    int m_vierCLProfilReceived;
};

void CCarSuspensionControlCDEFHandler::processStatusVierCLProfil(int error)
{
    CHBTrace trace(&traceVierCLProfil);
    if (error == 0) {
        m_vierCLProfilReceived = 1;
        if (m_service != 0) {
            int profile = toProfile(propByte(m_model->vierCLProfil() + 0x1a8));
            m_service->updateAirSuspensionActiveProfile(profile);
            int k = 0x104;
            __asm__("" : "+r"(k));
            trace.info(s_0967e6a0, suspensionProfileString(*(int *)((char *)m_service + k)));
        }
    }
}
