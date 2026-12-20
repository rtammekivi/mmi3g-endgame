/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CCarKombiHandlerC2EPv=0x08865c50 _ZN20CCarKombiCDEFHandlerC1EPv=0x0886049c _ZTV20CCarKombiCDEFHandler=0x09672838 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfe590");
int createModel(int a, void *handler, int c) __asm__("FUN_087ea540");
char *resolveA(int model) __asm__("FUN_091f38fe");
char *resolveB(int model) __asm__("FUN_091f3912");
char *resolveC(int model) __asm__("FUN_091f3926");
char *resolveD(int model) __asm__("FUN_091f393a");
char *resolveE(int model) __asm__("FUN_091f394e");
char *resolveF(int model) __asm__("FUN_091f3962");
char *resolveG(int model) __asm__("FUN_091f3976");
char *resolveH(int model) __asm__("FUN_091f398a");
char *resolveI(int model) __asm__("FUN_091f399e");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarKombiHandler {
public:
    CCarKombiHandler(void *owner);
    virtual ~CCarKombiHandler();
    char m_pad[20];
};

class CCarKombiCDEFHandler : public CCarKombiHandler {
public:
    CCarKombiCDEFHandler(void *owner);
    virtual ~CCarKombiCDEFHandler();
    int m_model;
    int m_received[8];
};

CCarKombiCDEFHandler::CCarKombiCDEFHandler(void *owner) : CCarKombiHandler(owner), m_model(createModel(1, this, 0))
{
    m_received[0] = 0;
    m_received[1] = 0;
    m_received[2] = 0;
    m_received[3] = 0;
    m_received[4] = 0;
    m_received[5] = 0;
    m_received[6] = 0;
    m_received[7] = 0;
    CHBTrace trace(&traceCtor);
    addListener(resolveA(m_model), this);
    addListener(resolveB(m_model), this);
    addListener(resolveC(m_model), this);
    addListener(resolveD(m_model), this);
    addListener(resolveE(m_model), this);
    addListener(resolveF(m_model), this);
    addListener(resolveG(m_model), this);
    addListener(resolveH(m_model), this);
    addListener(resolveI(m_model), this);
}
