/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CCarHandlerC2EPv=0x08879aa0 _ZN32CCarSuspensionControlCDEFHandlerC1EPv=0x08876a1c _ZTV32CCarSuspensionControlCDEFHandler=0x0967e5c4 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cff270");
int createModel(int a, void *handler, int c) __asm__("FUN_087ea540");
char *resolveProfil(int model) __asm__("FUN_091f3746");
char *resolveConfig(int model) __asm__("FUN_091f375a");
char *resolveSetup(int model) __asm__("FUN_091f376e");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarHandler {
public:
    CCarHandler(void *owner);
    virtual ~CCarHandler();
    char m_pad[20];
};

class CCarSuspensionControlCDEFHandler : public CCarHandler {
public:
    CCarSuspensionControlCDEFHandler(void *owner);
    virtual ~CCarSuspensionControlCDEFHandler();
    int m_model;
    int m_receivedProfil;
    int m_receivedConfig;
    int m_receivedSetup;
};

CCarSuspensionControlCDEFHandler::CCarSuspensionControlCDEFHandler(void *owner)
    : CCarHandler(owner), m_model(createModel(1, this, 0)), m_receivedProfil(0), m_receivedConfig(0), m_receivedSetup(0)
{
    CHBTrace trace(&traceCtor);
    addListener(resolveProfil(m_model), this);
    addListener(resolveConfig(m_model), this);
    addListener(resolveSetup(m_model), this);
}
