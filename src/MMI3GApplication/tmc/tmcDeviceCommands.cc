/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN15CTmcCountryNameC1Ev=0x080f165c _ZN15CTmcCountryNameD1Ev=0x080f16a4 */
#include "CHBString.h"

#pragma interface

class CTmcCountryName {
public:
    CTmcCountryName();
    ~CTmcCountryName();

    unsigned short m_code;
    CHBString m_name;
};

class CTmcDeviceControl {
public:
    virtual ~CTmcDeviceControl();
    virtual void connect();
    virtual void disconnect();
    virtual void setState(const int &state);
    virtual void setCurrentCountry(unsigned short country);
};

extern CTmcDeviceControl *theTmcDeviceControl __asm__("d_09a6c784");

int setTmcDeviceState(int state) __asm__("FUN_080d36cc");
int setTmcDeviceCountry() __asm__("FUN_080d3728");

int setTmcDeviceState(int state)
{
    if (state == -1) {
        theTmcDeviceControl->setState(-1);
    } else if (state == 0) {
        theTmcDeviceControl->setState(0);
    } else if (state == 1) {
        theTmcDeviceControl->setState(1);
    }
    return 0;
}

int setTmcDeviceCountry()
{
    CTmcCountryName country;
    country.m_code = 0x4445;
    theTmcDeviceControl->setCurrentCountry(country.m_code);
    return 0;
}

struct CTmcDeviceRegistry {
    int m_first;
    int m_last;
};

extern unsigned long long tmcDeviceInstances __asm__("d_09a61774");
extern CTmcDeviceRegistry tmcDeviceRegistry __asm__("d_09a64004");

void initTmcDeviceRegistry() __asm__("FUN_080d18f0");

void initTmcDeviceRegistry()
{
    if (++tmcDeviceInstances == 1) {
        tmcDeviceRegistry.m_first = 0;
        tmcDeviceRegistry.m_last = 0;
    }
}
