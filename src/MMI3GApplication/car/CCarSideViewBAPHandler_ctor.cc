/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CCarSignalHandlerC2EPv=0x08872484 _ZN22CCarSideViewBAPHandlerC1EPv=0x0886c75c _ZTV22CCarSideViewBAPHandler=0x09678678 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfed00");
int sideViewId(void *self) __asm__("FUN_0886bde0");
int createModel(int a, int id, int c) __asm__("FUN_0884d544");
char *resolveSideView(int model) __asm__("FUN_091e4506");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarSignalHandler {
public:
    CCarSignalHandler(void *owner);
    virtual ~CCarSignalHandler();
    char m_pad[20];
};

class CCarSideViewBAPHandler : public CCarSignalHandler {
public:
    CCarSideViewBAPHandler(void *owner);
    virtual ~CCarSideViewBAPHandler();
    int m_model;
    int m_received;
    bool m_flag;
};

CCarSideViewBAPHandler::CCarSideViewBAPHandler(void *owner)
    : CCarSignalHandler(owner), m_model(createModel(1, sideViewId(this), 0)), m_received(0), m_flag(false)
{
    CHBTrace trace(&traceCtor);
    addListener(resolveSideView(m_model), this);
}
