/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSendSetAirSuspensionProfile __asm__("d_09cff264");
extern const char nameSendSetAirSuspensionProfile[] __asm__("s_0967e624");

int setProfil(char *element, int value) __asm__("FUN_08875e50");
int commitProfil(char *element, int flags) __asm__("FUN_08c5b6ac");

class CCarSuspensionControlModel {
public:
    char *vierCLProfil() __asm__("FUN_091f3746");
};

class CCarSuspensionControlService;

class CCarSuspensionControlCDEFHandler {
public:
    int fromProfile(int profile) __asm__("FUN_08876004") __attribute__((const));
    void traceRequest(int set, const char *where, int value) __asm__("FUN_08879994");
    void sendSetAirSuspensionProfile(const int &profile) __asm__("FUN_0887604c");

    char m_pad0[16];
    CCarSuspensionControlService *m_service;
    int m_available;
    CCarSuspensionControlModel *m_model;
    int m_vierCLProfilReceived;
};

void CCarSuspensionControlCDEFHandler::sendSetAirSuspensionProfile(const int &profile)
{
    CHBTrace trace(&traceSendSetAirSuspensionProfile);
    traceRequest(1, nameSendSetAirSuspensionProfile, m_vierCLProfilReceived);
    if (m_available == 1 && m_vierCLProfilReceived == 1) {
        setProfil(m_model->vierCLProfil(), fromProfile(profile));
        commitProfil(m_model->vierCLProfil(), 0);
    }
}
