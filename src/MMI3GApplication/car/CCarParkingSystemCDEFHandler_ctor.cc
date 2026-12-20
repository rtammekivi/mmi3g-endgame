/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CCarSignalHandlerC2EPv=0x08872484 _ZN28CCarParkingSystemCDEFHandlerC1EPvP27CCarParkingSystemBAPHandler=0x0886e2f4 _ZTV28CCarParkingSystemCDEFHandler=0x09678fb0 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfede4");
int createParkingModel(int a, void *handler, int c) __asm__("FUN_087ea540");
int createLightModel(int a, void *handler, int c) __asm__("FUN_0884d544");
char *resolveA(int model) __asm__("FUN_091f384a");
char *resolveB(int model) __asm__("FUN_091f385e");
char *resolveC(int model) __asm__("FUN_091f3872");
char *resolveD(int model) __asm__("FUN_091f3886");
char *resolveE(int model) __asm__("FUN_091f389a");
char *resolveLight(int model) __asm__("FUN_091e4728");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarSignalHandler {
public:
    CCarSignalHandler(void *owner);
    virtual ~CCarSignalHandler();
    char m_pad[20];
};

class CCarParkingSystemBAPHandler;

class CCarParkingSystemCDEFHandler : public CCarSignalHandler {
public:
    CCarParkingSystemCDEFHandler(void *owner, CCarParkingSystemBAPHandler *bap);
    virtual ~CCarParkingSystemCDEFHandler();
    int m_model;
    int m_lightModel;
    int m_received[6];
    CCarParkingSystemBAPHandler *m_bap;
    int m_state;
};

CCarParkingSystemCDEFHandler::CCarParkingSystemCDEFHandler(void *owner, CCarParkingSystemBAPHandler *bap)
    : CCarSignalHandler(owner), m_model(createParkingModel(1, this, 0)), m_lightModel(createLightModel(1, this, 0))
{
    m_received[0] = 0;
    m_received[1] = 0;
    m_received[2] = 0;
    m_received[3] = 0;
    m_received[4] = 0;
    m_received[5] = 0;
    m_bap = bap;
    m_state = 0;
    CHBTrace trace(&traceCtor);
    addListener(resolveA(m_model), this);
    addListener(resolveB(m_model), this);
    addListener(resolveC(m_model), this);
    addListener(resolveD(m_model), this);
    addListener(resolveE(m_model), this);
    addListener(resolveLight(m_lightModel), this);
}
