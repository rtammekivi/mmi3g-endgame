/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CCarSignalHandlerC2EPv=0x08872484 _ZN27CCarParkingSystemBAPHandlerC1EPvP28CCarParkingSystemCDEFHandler=0x088719b4 _ZTV27CCarParkingSystemBAPHandler=0x0967a2ec */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfef88");
int parkingId(void *self) __asm__("FUN_0886eab4");
int createParkingModel(int a, int id, int c) __asm__("FUN_0884d544");
int createLightModel(int a, int id, int c) __asm__("FUN_087ea540");
char *resolveA(int model) __asm__("FUN_091e44b6");
char *resolveB(int model) __asm__("FUN_091e44de");
char *resolveC(int model) __asm__("FUN_091e4728");
void addListener(char *target, void *listener) __asm__("FUN_08c6dc20");

class CCarSignalHandler {
public:
    CCarSignalHandler(void *owner);
    virtual ~CCarSignalHandler();
    char m_pad[20];
};

class CCarParkingSystemCDEFHandler;

class CCarParkingSystemBAPHandler : public CCarSignalHandler {
public:
    CCarParkingSystemBAPHandler(void *owner, CCarParkingSystemCDEFHandler *cdef);
    virtual ~CCarParkingSystemBAPHandler();
    int m_model;
    int m_lightModel;
    int m_a;
    int m_b;
    int m_c;
    CCarParkingSystemCDEFHandler *m_cdef;
    bool m_flagA;
    bool m_flagB;
    int m_d;
};

CCarParkingSystemBAPHandler::CCarParkingSystemBAPHandler(void *owner, CCarParkingSystemCDEFHandler *cdef)
    : CCarSignalHandler(owner)
{
    int id = parkingId(this);
    m_model = createParkingModel(1, id, 0);
    m_lightModel = createLightModel(1, id, 0);
    m_a = 0;
    m_b = 0;
    m_c = 0;
    m_cdef = cdef;
    m_flagA = false;
    m_flagB = false;
    m_d = 0;
    CHBTrace trace(&traceCtor);
    addListener(resolveA(m_model), this);
    addListener(resolveB(m_model), this);
    addListener(resolveC(m_model), this);
}
