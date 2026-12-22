/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CTmcCountryNameC1Ev=0x080f165c _ZN15CTmcCountryNameD1Ev=0x080f16a4 _ZN13CTmcEventListC1ERKS_=0x080d69a4 _ZN13CTmcTableListC1ERKS_=0x080d737c _ZN20CTmcMessageDirectoryC1ERKS_=0x080d64d0 _ZN14CTmcSourceListC1ERKS_=0x080d65cc _ZN19CTmcDeviceParameterC1ERKS_=0x0810df24 */
#include "CHBString.h"

#pragma interface

class CTmcEventList {
public:
    CTmcEventList(const CTmcEventList &other);
    CTmcEventList &operator=(const CTmcEventList &other) __asm__("FUN_080d6a64");

private:
    int m_0[5];
};

class CTmcTableList {
public:
    CTmcTableList(const CTmcTableList &other);
    CTmcTableList &operator=(const CTmcTableList &other) __asm__("FUN_080d7410");

private:
    int m_0[5];
};

class CTmcMessageDirectory {
public:
    CTmcMessageDirectory(const CTmcMessageDirectory &other);
    CTmcMessageDirectory &operator=(const CTmcMessageDirectory &other) __asm__("FUN_080d6afc");

private:
    int m_0[4];
};

class CTmcSourceList {
public:
    CTmcSourceList(const CTmcSourceList &other);
    CTmcSourceList &operator=(const CTmcSourceList &other) __asm__("FUN_080d6b68");

private:
    int m_0[6];
};

struct CTmcTableIdentifier {
    char m_0[16];
};

class CTmcDeviceParameter {
public:
    CTmcDeviceParameter(const CTmcDeviceParameter &other);
    CTmcDeviceParameter &operator=(const CTmcDeviceParameter &other) __asm__("FUN_080d76f4");

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    short m_country;
    CHBString m_countryName;
    CHBString m_provider;
    CHBString m_service;
    CTmcEventList m_events;
    CTmcTableList m_tables;
    CTmcMessageDirectory m_directory;
    CTmcSourceList m_sources;
    CTmcTableIdentifier m_identifier;
    int m_128;
    short m_132;
    short m_134;
    int m_136;
    int m_140;
    int m_144;
    CHBString m_text;
};

CTmcDeviceParameter::CTmcDeviceParameter(const CTmcDeviceParameter &other)
    : m_0(other.m_0), m_4(other.m_4), m_8(other.m_8), m_12(other.m_12), m_country(other.m_country),
      m_countryName(other.m_countryName), m_provider(other.m_provider), m_service(other.m_service),
      m_events(other.m_events), m_tables(other.m_tables), m_directory(other.m_directory), m_sources(other.m_sources),
      m_identifier(other.m_identifier), m_128(other.m_128), m_132(other.m_132), m_134(other.m_134),
      m_136(other.m_136), m_140(other.m_140), m_144(other.m_144), m_text(other.m_text)
{
}

CTmcDeviceParameter &CTmcDeviceParameter::operator=(const CTmcDeviceParameter &other)
{
    m_0 = other.m_0;
    m_4 = other.m_4;
    m_8 = other.m_8;
    m_12 = other.m_12;
    m_country = other.m_country;
    m_countryName = other.m_countryName;
    m_provider = other.m_provider;
    m_service = other.m_service;
    m_events = other.m_events;
    m_tables = other.m_tables;
    m_directory = other.m_directory;
    m_sources = other.m_sources;
    m_identifier = other.m_identifier;
    m_128 = other.m_128;
    m_132 = other.m_132;
    m_134 = other.m_134;
    m_136 = other.m_136;
    m_140 = other.m_140;
    m_144 = other.m_144;
    m_text = other.m_text;
    return *this;
}

class CTmcDeviceMessage {
public:
    virtual ~CTmcDeviceMessage();
    CTmcDeviceMessage &operator=(const CTmcDeviceMessage &other) __asm__("FUN_080d7450");

private:
    int m_4;
    CTmcEventList m_events;
    CTmcTableList m_tables;
    CTmcMessageDirectory m_directory;
    CTmcSourceList m_sources;
    CTmcTableIdentifier m_identifier;
    int m_104;
    short m_108;
    short m_110;
    int m_112;
    int m_116;
    int m_120;
    CHBString m_text;
};

CTmcDeviceMessage &CTmcDeviceMessage::operator=(const CTmcDeviceMessage &other)
{
    m_4 = other.m_4;
    m_events = other.m_events;
    m_tables = other.m_tables;
    m_directory = other.m_directory;
    m_sources = other.m_sources;
    m_identifier = other.m_identifier;
    m_104 = other.m_104;
    m_108 = other.m_108;
    m_110 = other.m_110;
    m_112 = other.m_112;
    m_116 = other.m_116;
    m_120 = other.m_120;
    m_text = other.m_text;
    return *this;
}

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
