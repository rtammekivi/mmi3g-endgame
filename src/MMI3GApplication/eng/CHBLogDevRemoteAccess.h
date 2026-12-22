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

class CRemoteAccessSignedByte {
public:
    bool isInitialized() __asm__("FUN_0809e27e");
    bool isUpToDate() __asm__("FUN_0809e23c");
    unsigned char get() __asm__("FUN_0809d178");

private:
    int m_data[6];
};

class CRemoteAccessWord {
public:
    bool isInitialized() __asm__("FUN_0809e27e");
    bool isUpToDate() __asm__("FUN_0809e23c");
    short get() __asm__("FUN_0809d2a8");

private:
    int m_data[6];
};

class CRemoteAccessStream {
public:
    virtual ~CRemoteAccessStream();
    virtual int size() const;
    virtual int capacity() const;
    virtual int write(const char *data, int size);
    virtual int read(char *data, int size) const;
};

class CRemoteAccessRaw {
public:
    bool isInitialized() __asm__("FUN_0809e27e");
    bool isUpToDate() __asm__("FUN_0809e23c");
    const CRemoteAccessStream &get() __asm__("FUN_0809baa4");

private:
    int m_data[6];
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

class CRemoteAccessTemperature : public CRemoteAccessRecord {
public:
    char m_pad0[424];
    CRemoteAccessSignedByte m_value;
};

class CRemoteAccessLevel : public CRemoteAccessRecord {
public:
    char m_pad0[424];
    CRemoteAccessWord m_value;
};

class CRemoteAccessRawVersion : public CRemoteAccessRecord {
public:
    char m_pad0[424];
    CRemoteAccessRaw m_value;
};

class CRemoteAccessSiriusMode : public CRemoteAccessRecord {
public:
    char m_pad0[424];
    CRemoteAccessByte m_mode;
    int setMode(unsigned char mode) __asm__("FUN_08949ad4");
};

class CHBLogDevRemoteAccessNotificationEvent {
public:
    char m_pad0[20];
    int m_state;
    char m_pad24[2];
    unsigned short m_functionId;
};

class CHBLogDevRemoteAccess {
public:
    static CHBLogDevRemoteAccess *create(unsigned char instance, CHBLogDevRemoteAccessListener *listener, int flags)
        __asm__("FUN_088f6fa0");
    CRemoteAccessDeviceInfo *deviceInfo() __asm__("FUN_092168ba");
    CRemoteAccessVersion *version() __asm__("FUN_092168ce");
    CRemoteAccessRecord *status() __asm__("FUN_092168e2");
    CRemoteAccessLevel *fanSpeed() __asm__("FUN_092168f6");
    CRemoteAccessTemperature *fotTemperature() __asm__("FUN_0921690a");
    CRemoteAccessTemperature *amplifierTemperature() __asm__("FUN_0921691e");
    CRemoteAccessTemperature *fotTemperatureMax() __asm__("FUN_09216932");
    CRemoteAccessTemperature *amplifierTemperatureMax() __asm__("FUN_09216946");
    CRemoteAccessLevel *vcc() __asm__("FUN_0921695a");
    CRemoteAccessLevel *antennaCurrent1() __asm__("FUN_0921696e");
    CRemoteAccessLevel *antennaCurrent2() __asm__("FUN_09216982");
    CRemoteAccessLevel *dabAntennaCurrent1() __asm__("FUN_09216996");
    CRemoteAccessLevel *dabAntennaCurrent2() __asm__("FUN_092169aa");
    CRemoteAccessRawVersion *daVersion() __asm__("FUN_092169be");
    CRemoteAccessRawVersion *atmegaVersion() __asm__("FUN_092169d2");
    CRemoteAccessVersion *inicVersion() __asm__("FUN_092169e6");
    CRemoteAccessVersion *dabVersion() __asm__("FUN_092169fa");
    CRemoteAccessSiriusMode *siriusMode() __asm__("FUN_09216a0e");
    void removeClient(CHBLogDevRemoteAccessListener *listener) __asm__("FUN_08c6f068");
};

#endif
