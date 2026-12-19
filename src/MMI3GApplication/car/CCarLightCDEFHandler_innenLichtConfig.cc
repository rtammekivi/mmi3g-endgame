/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20IntLightCapabilitiesC1ERKS_=0x09159e30 _ZN20IntLightCapabilitiesD1Ev=0x09159e44 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInnenLichtConfig __asm__("d_09cfe9b8");

int propByte(const void *element) __asm__("FUN_0809d03c");

class IntLightCapabilities {
public:
    IntLightCapabilities(const IntLightCapabilities &other);
    ~IntLightCapabilities();

    int cabinLightStandard;
    int cabinLightHighway;
    int cabinLightCity;
    int cabinLightCockpit;
    int cabinLightFond;
    int cabinLightAddOn1;
    int cabinLightAddOn2;
    int cabinLightOFF;
};

void notifyIntLightCapabilities(IntLightCapabilities caps) __asm__("FUN_0886adb8");

class CCarLightModel {
public:
    char *innenLichtConfig() __asm__("FUN_091f37e6");
};

class CCarLightService {
public:
    void setAttributeValid(int attribute) __asm__("FUN_0915a310");

    char m_pad0[108];
    IntLightCapabilities m_intLightCapabilities;
};

class CCarLightCDEFHandler {
public:
    void processStatusInnenLichtConfig(int error) __asm__("FUN_08867bb8");

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    int m_innenLichtConfigReceived;
};

void CCarLightCDEFHandler::processStatusInnenLichtConfig(int error)
{
    CHBTrace trace(&traceInnenLichtConfig);
    if (error == 0) {
        unsigned char profiles = propByte(m_model->innenLichtConfig() + 0x1a8);
        if (profiles > 6)
            return;
        m_innenLichtConfigReceived = 1;
        if (m_service != 0) {
            IntLightCapabilities *caps = &m_service->m_intLightCapabilities;
            caps->cabinLightStandard = profiles == 1 ? 2 : 0;
            caps->cabinLightHighway = profiles > 1 ? 2 : 0;
            caps->cabinLightCity = profiles > 1 ? 2 : 0;
            caps->cabinLightCockpit = profiles > 2 ? 2 : 0;
            caps->cabinLightFond = profiles > 3 ? 2 : 0;
            caps->cabinLightAddOn1 = profiles > 4 ? 2 : 0;
            caps->cabinLightAddOn2 = profiles > 5 ? 2 : 0;
            caps->cabinLightOFF = profiles > 1 ? 2 : 0;
            m_service->setAttributeValid(0xc000000d);
            notifyIntLightCapabilities(*caps);
        }
    }
}
