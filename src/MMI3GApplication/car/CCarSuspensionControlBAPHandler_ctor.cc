/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CCarHandlerC2EPv=0x08879aa0 _ZN31CCarSuspensionControlBAPHandlerC1EPv=0x08879440 _ZTV31CCarSuspensionControlBAPHandler=0x0967ebf4 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cff2dc");
int createSuspensionModel(int a, void *handler, int c) __asm__("FUN_0884d544");
int createDrivingModel(int a, void *handler, int c) __asm__("FUN_08874308");
char *resolveSuspensionA(int model) __asm__("FUN_091e466e");
char *resolveSuspensionB(int model) __asm__("FUN_091e4740");
char *resolveDriving(int model) __asm__("FUN_091f79ec");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarHandler {
public:
    CCarHandler(void *owner);
    virtual ~CCarHandler();
    char m_pad[20];
};

class CCarSuspensionControlBAPHandler : public CCarHandler {
public:
    CCarSuspensionControlBAPHandler(void *owner);
    virtual ~CCarSuspensionControlBAPHandler();
    int m_model;
    int m_drivingModel;
    int m_a;
    int m_b;
    bool m_flag;
};

CCarSuspensionControlBAPHandler::CCarSuspensionControlBAPHandler(void *owner)
    : CCarHandler(owner), m_model(createSuspensionModel(1, this, 0)), m_drivingModel(createDrivingModel(1, this, 0)), m_a(0), m_b(0),
      m_flag(false)
{
    CHBTrace trace(&traceCtor);
    addListener(resolveSuspensionA(m_model), this);
    addListener(resolveSuspensionB(m_model), this);
    addListener(resolveDriving(m_drivingModel), this);
}
