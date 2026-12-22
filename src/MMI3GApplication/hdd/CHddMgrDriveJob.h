#ifndef CHDDMGRDRIVEJOB_H
#define CHDDMGRDRIVEJOB_H

#pragma interface

#include "CHddMgrResult.h"

struct CHddDeviceTemperature {
    int m_temperature[12];
};

struct CHddDeviceStatus {
    int m_status[8];
};

struct CHddDeviceParameters {
    int m_parameters[24];
};

struct CHddDeviceTiming {
    int m_values[16];
};

struct CHddDeviceIdentity {
    char m_model[44];
    char m_serial[24];
    char m_firmware[76];
};

class CHddDriveState {
public:
    void send() __asm__("FUN_08536804");

    CHddDeviceState m_state;
    CHddDeviceTemperature m_temperature;
    CHddDeviceStatus m_status;
    CHddDeviceParameters m_parameters;
    CHddDeviceStatus m_height;
};

class CHddTimingSettings {
public:
    CHddTimingSettings();
    ~CHddTimingSettings();
    CHddTimingSettings &operator=(const CHddTimingSettings &settings) __asm__("FUN_08539934");

    int m_values[6];
};

class CHddDriveSettings {
public:
    CHddDriveSettings();
    void send() __asm__("FUN_08536ac8");

    int m_settings[40];
    CHddTimingSettings m_timing;
};

class CHddDriveIdentity {
public:
    CHddDriveIdentity();
    ~CHddDriveIdentity();
    CHddDriveIdentity &operator=(const CHddDriveIdentity &identity) __asm__("FUN_08539884");
    void send() __asm__("FUN_08536d80");

    CHBString m_model;
    CHBString m_serial;
    CHBString m_firmware;
};

class CHddMgrDriveJob : public CHBJob {
public:
    bool execute() __asm__("FUN_08536eb4");

private:
    void readState() __asm__("FUN_08536824");
    bool readSettings() __asm__("FUN_08536ae8");
    void readIdentity() __asm__("FUN_08536da0");

    CConnectionHandler *m_connection;
    int m_readSettings;
    int m_readIdentity;
    CTimeoutHandler m_timeout;
};

typedef struct {
    unsigned m_bits[2];
} CSignalSet;

extern "C" int hbSigEmptySet(CSignalSet *set) __asm__("FUN_08049184");
extern "C" int hbThreadSigMask(int how, const CSignalSet *set, CSignalSet *old) __asm__("FUN_0804d2d0");
extern "C" int hbSigIsMember(const CSignalSet *set, int signal) __asm__("FUN_0804c230");
int hbWatchdogLimit() __asm__("FUN_08084014");

#endif
