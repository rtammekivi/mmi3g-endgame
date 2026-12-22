#ifndef CHBLOGDEVREMOTEACCESS_H
#define CHBLOGDEVREMOTEACCESS_H

#include "CEngineeringAccessProxies.h"

class CRemoteAccessByte {
public:
    bool isInitialized() __asm__("FUN_0809e27e");
    bool isUpToDate() __asm__("FUN_0809e23c");
    char get() __asm__("FUN_0809d03c");

private:
    int m_data[6];
};

class CRemoteAccessString {
public:
    bool isInitialized() __asm__("FUN_0809e27e");
    bool isUpToDate() __asm__("FUN_0809e23c");
    const CHBString &get() __asm__("FUN_08c57118");

private:
    int m_data[12];
};

class CRemoteAccessRecord {
public:
    void addListener(CHBLogDevRemoteAccessListener *listener) __asm__("FUN_08c6dc20");
    void removeListener(CHBLogDevRemoteAccessListener *listener) __asm__("FUN_08c6e32c");
    int get() __asm__("FUN_08c6d43a");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

class CRemoteAccessVersion : public CRemoteAccessRecord {
public:
    char m_pad0[424];
    CRemoteAccessByte m_major;
    CRemoteAccessByte m_minor;
    CRemoteAccessByte m_build;
};

class CRemoteAccessDeviceInfo : public CRemoteAccessRecord {
public:
    char m_pad0[428];
    CRemoteAccessString m_name;
    CRemoteAccessString m_variance;
};

class CRemoteAccessSiriusMode : public CRemoteAccessRecord {
public:
    int setMode(unsigned char mode) __asm__("FUN_08949ad4");
};

class CHBLogDevRemoteAccess {
public:
    CRemoteAccessDeviceInfo *deviceInfo() __asm__("FUN_092168ba");
    CRemoteAccessVersion *version() __asm__("FUN_092168ce");
    CRemoteAccessRecord *status() __asm__("FUN_092168e2");
    CRemoteAccessRecord *fanSpeed() __asm__("FUN_092168f6");
    CRemoteAccessRecord *fotTemperature() __asm__("FUN_0921690a");
    CRemoteAccessRecord *amplifierTemperature() __asm__("FUN_0921691e");
    CRemoteAccessRecord *fotTemperatureMax() __asm__("FUN_09216932");
    CRemoteAccessRecord *amplifierTemperatureMax() __asm__("FUN_09216946");
    CRemoteAccessRecord *vcc() __asm__("FUN_0921695a");
    CRemoteAccessRecord *antennaCurrent1() __asm__("FUN_0921696e");
    CRemoteAccessRecord *antennaCurrent2() __asm__("FUN_09216982");
    CRemoteAccessRecord *dabAntennaCurrent1() __asm__("FUN_09216996");
    CRemoteAccessRecord *dabAntennaCurrent2() __asm__("FUN_092169aa");
    CRemoteAccessRecord *daVersion() __asm__("FUN_092169be");
    CRemoteAccessRecord *atmegaVersion() __asm__("FUN_092169d2");
    CRemoteAccessVersion *inicVersion() __asm__("FUN_092169e6");
    CRemoteAccessVersion *dabVersion() __asm__("FUN_092169fa");
    CRemoteAccessSiriusMode *siriusMode() __asm__("FUN_09216a0e");
    void removeClient(CHBLogDevRemoteAccessListener *listener) __asm__("FUN_08c6f068");
};

#endif
