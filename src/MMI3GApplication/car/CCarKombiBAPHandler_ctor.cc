/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CCarKombiHandlerC2EPv=0x08865c50 _ZN12CCarKombiSetC1Ei=0x0807dc60 _ZN19CCarKombiBAPHandlerC1EPv=0x08864784 _ZTV19CCarKombiBAPHandler=0x0967394c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfe6cc");
int createModel(int a, void *handler, int c) __asm__("FUN_0884d544");
char *resolveA(int model) __asm__("FUN_091e457e");
char *resolveB(int model) __asm__("FUN_091e45a6");
char *resolveC(int model) __asm__("FUN_091e45e2");
char *resolveD(int model) __asm__("FUN_091e460a");
char *resolveE(int model) __asm__("FUN_091e4632");
char *resolveF(int model) __asm__("FUN_091e4646");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarKombiHandler {
public:
    CCarKombiHandler(void *owner);
    virtual ~CCarKombiHandler();
    char m_pad[20];
};

class CCarKombiSet {
public:
    CCarKombiSet(int n);
    char m_data[24];
};

class CCarKombiBAPHandler : public CCarKombiHandler {
public:
    CCarKombiBAPHandler(void *owner);
    virtual ~CCarKombiBAPHandler();
    int m_model;
    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_x;
    int m_y;
    CCarKombiSet m_set;
    int m_e;
    int m_f;
    int m_g;
    int m_h;
};

CCarKombiBAPHandler::CCarKombiBAPHandler(void *owner)
    : CCarKombiHandler(owner), m_model(createModel(1, this, 0)), m_a(0), m_b(0), m_c(0), m_d(0), m_set(7), m_e(0),
      m_f(0), m_g(0), m_h(0)
{
    CHBTrace trace(&traceCtor);
    addListener(resolveA(m_model), this);
    addListener(resolveB(m_model), this);
    addListener(resolveC(m_model), this);
    addListener(resolveD(m_model), this);
    addListener(resolveE(m_model), this);
    addListener(resolveF(m_model), this);
}
