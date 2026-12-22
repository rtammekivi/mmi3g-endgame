/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const CHBString stationNamePrefix __asm__("d_09cd907c");

class CTunerParameter {
public:
    const CHBString &text() __asm__("FUN_08c57118");

private:
    int m_0[6];
};

class CTunerStationNameFunction {
private:
    int m_0[106];

public:
    CTunerParameter m_name;
};

class CTunerFunctions {
public:
    CTunerStationNameFunction *stationName() __asm__("FUN_084ec2f4");
};

class CInformationListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void stationName(const CHBString &name);
};

class CGInformationActionHandler {
public:
    void updateStationName() __asm__("FUN_083603a4");

private:
    int m_0[2];
    CInformationListener *m_listener;
    int m_12;
    CTunerFunctions *m_functions;
};

void CGInformationActionHandler::updateStationName()
{
    CHBString name(m_functions->stationName()->m_name.text());
    if (name.left(stationNamePrefix.length()) == stationNamePrefix)
        name.erase(name.begin(), stationNamePrefix.length());
    m_listener->stationName(name);
}
