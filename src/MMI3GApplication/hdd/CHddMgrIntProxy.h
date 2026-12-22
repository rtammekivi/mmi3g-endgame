#ifndef CHDDMGRINTPROXY_H
#define CHDDMGRINTPROXY_H

#pragma interface

#include "CHBProxy.h"
#include "CHBRequestProxy.h"
#include "CHBString.h"

struct SHddTemperatures {
    SHddTemperatures &operator=(const SHddTemperatures &value) __asm__("FUN_08539438");

    int m_0[2];
};

struct SHddRequest {
    SHddRequest &operator=(const SHddRequest &value) __asm__("FUN_085393c0");

    int m_0[2];
};

struct SHddVibration {
    SHddVibration &operator=(const SHddVibration &value) __asm__("FUN_085395a8");

    int m_0[73];
};

struct SHddSettings {
    SHddSettings &operator=(const SHddSettings &value) __asm__("FUN_08539a3a");

    int m_0[5];
};

struct SHddIdentity {
    SHddIdentity &operator=(const SHddIdentity &value) __asm__("FUN_0852c6b8");

    int m_0[13];
};

struct SHddPartitions {
    SHddPartitions &operator=(const SHddPartitions &value) __asm__("FUN_08539884");

    int m_0[3];
};

struct SHddErrorLog {
    SHddErrorLog &operator=(const SHddErrorLog &value) __asm__("FUN_08539934");

    int m_0[6];
};

struct SHddAccessLog {
    SHddAccessLog &operator=(const SHddAccessLog &value) __asm__("FUN_085399c0");

    int m_0[7];
};

struct SHddSmartData {
    SHddSmartData &operator=(const SHddSmartData &value) __asm__("FUN_0852c808");

    int m_0[4];
};

struct SHddMessageBody {
    const int &capacity() const { return m_capacity; }
    const int &status() const { return m_status; }
    const int &temperature() const { return m_temperature; }
    const int &powerMode() const { return m_powerMode; }
    const int &headState() const { return m_headState; }
    const int &height() const { return m_height; }
    const int &acoustic() const { return m_acoustic; }
    const int &testResult() const { return m_testResult; }
    const int &debugResult() const { return m_debugResult; }
    const int &firstSector() const { return m_firstSector; }
    const int &lastSector() const { return m_lastSector; }

    int m_driveState;
    int m_driveStatus;
    SHddTemperatures m_temperatures;
    SHddRequest m_request;
    SHddVibration m_vibration;
    int m_isMounted;
    int m_isLocked;
    SHddSettings m_settings;
    int m_capacity;
    int m_status;
    SHddIdentity m_identity;
    SHddPartitions m_partitions;
    int m_temperature;
    SHddErrorLog m_errorLog;
    int m_powerMode;
    int m_headState;
    int m_height;
    int m_acoustic;
    SHddAccessLog m_readLog;
    SHddAccessLog m_writeLog;
    SHddAccessLog m_eventLog;
    int m_testResult;
    int m_debugResult;
    int m_firstSector;
    int m_lastSector;
    SHddSmartData m_smartData;
};

struct CHddMgrIntMessage : public CHBProxyMessage {
    SHddMessageBody m_body;
};

class CHddMgrIntProxy : public CHBProxy {
public:
    void handleMessage(const CHddMgrIntMessage &message) __asm__("FUN_0852c848");

private:
    int m_driveState;
    int m_driveStatus;
    SHddTemperatures m_temperatures;
    SHddRequest m_request;
    SHddVibration m_vibration;
    int m_isMounted;
    int m_isLocked;
    SHddSettings m_settings;
    int m_attributeStates[26];
    int m_capacity;
    int m_status;
    SHddIdentity m_identity;
    SHddPartitions m_partitions;
    int m_temperature;
    SHddErrorLog m_errorLog;
    int m_powerMode;
    int m_headState;
    int m_height;
    int m_acoustic;
    SHddAccessLog m_readLog;
    SHddAccessLog m_writeLog;
    SHddAccessLog m_eventLog;
    int m_testResult;
    int m_debugResult;
    int m_firstSector;
    int m_lastSector;
    SHddSmartData m_smartData;
};

struct SHddRequestBody {
    int m_56;
    CHBString m_text;
    int m_64[7];
    int m_mode;
    int m_value;
};

struct CHddMgrIntRequest : public CHBRequestMessage {
    SHddRequestBody m_body;
};

class CHddMgrIntRequestProxy : public CHBRequestProxy {
public:
    int requestDebug(const void *owner, const int &mode, const CHBString &text, int value) __asm__("FUN_0852c044");

private:
    CHddMgrIntRequest *createRequest(int id) __asm__("FUN_0852bd70");
};

#endif
