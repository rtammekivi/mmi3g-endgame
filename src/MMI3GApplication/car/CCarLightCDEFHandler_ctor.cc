/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CCarLightHandlerC2EPv=0x0886af88 _ZN20CCarLightCDEFHandlerC1EPv=0x08868484 _ZTV20CCarLightCDEFHandler=0x09675fe8 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfea78");
int createModel(int a, void *handler, int c) __asm__("FUN_087ea540");
char *resolveA(int model) __asm__("FUN_091f37e6");
char *resolveB(int model) __asm__("FUN_091f37fa");
char *resolveC(int model) __asm__("FUN_091f380e");
char *resolveD(int model) __asm__("FUN_091f3822");
char *resolveE(int model) __asm__("FUN_091f3836");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarLightHandler {
public:
    CCarLightHandler(void *owner);
    virtual ~CCarLightHandler();
    char m_pad[20];
};

class CCarLightCDEFHandler : public CCarLightHandler {
public:
    CCarLightCDEFHandler(void *owner);
    virtual ~CCarLightCDEFHandler();
    int m_model;
    int m_received[5];
};

CCarLightCDEFHandler::CCarLightCDEFHandler(void *owner) : CCarLightHandler(owner), m_model(createModel(1, this, 0))
{
    m_received[0] = 0;
    m_received[1] = 0;
    m_received[2] = 0;
    m_received[3] = 0;
    m_received[4] = 0;
    CHBTrace trace(&traceCtor);
    addListener(resolveA(m_model), this);
    addListener(resolveB(m_model), this);
    addListener(resolveC(m_model), this);
    addListener(resolveD(m_model), this);
    addListener(resolveE(m_model), this);
}
