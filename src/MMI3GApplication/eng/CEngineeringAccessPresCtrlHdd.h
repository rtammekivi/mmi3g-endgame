#ifndef CENGINEERINGACCESSPRESCTRLHDD_H
#define CENGINEERINGACCESSPRESCTRLHDD_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CHddSmartAttributes {
public:
    CHddSmartAttributes();

    short m_capability;
    unsigned char m_offlineCapability;
    unsigned char m_offlineStatus;
    short m_offlineTime;
    unsigned char m_selfTestStatus;
    CHBString m_errorLogging;
    long long m_readErrorRate;
    long long m_throughput;
    long long m_spinUpTime;
    long long m_spinUpCount;
    long long m_reallocatedSectorCount;
    long long m_seekErrorRate;
    long long m_seekTimePerformance;
    long long m_powerOnHours;
    long long m_spinRetryCount;
    long long m_powerCycles;
    long long m_powerOffRetractCount;
    long long m_loadCycleCount;
    short m_temperature;
    short m_maxTemperature;
    short m_minTemperature;
    long long m_reallocationEventCount;
    long long m_pendingSectorCount;
    long long m_offlineUncorrectableCount;
    long long m_crcErrorCount;
    long long m_diskShift;
    long long m_loadedHours;
    long long m_loadRetryCount;
    long long m_loadFriction;
    long long m_loadInTime;
    long long m_writeHead;
};

enum {
    SMART_REQUESTER_NONE = 0,
    SMART_REQUESTER_RAW = 1,
    SMART_REQUESTER_TEXT = 2,
    SMART_REQUESTER_FILE = 3
};

enum {
    HDD_REQUEST_MODEL = 3,
    HDD_REQUEST_SERIAL_NUMBER = 4,
    HDD_REQUEST_FIRMWARE_REVISION = 5
};

inline int isRequested(unsigned requests, int request)
{
    return (requests >> request) & 1;
}

union CHddSelfTestRequests {
    unsigned m_all;
    struct {
        bool m_diagnostic : 1;
        bool m_shortTest : 1;
        bool m_extendedTest : 1;
        bool m_abort : 1;
    } m_bits;
};

class CEngineeringAccessPresCtrlHdd : public CEngineeringAccessPresCtrlBase,
    public CSPDiagHddListener,
    public CHddMgrIntListener {
public:
    CEngineeringAccessPresCtrlHdd(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlHdd();
    virtual void unregisterNotifications() __asm__("FUN_08931e98");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08932020");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_089322c0");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_089343a4");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893334c");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08932af4");
    virtual void registerNotifications() __asm__("FUN_08931d5c");
    virtual void processEvent(const CSPDiagHddNotificationEvent &event) __asm__("FUN_08932d88");
    virtual void processEvent(const CHddMgrIntNotificationEvent &event) __asm__("FUN_08934518");

private:
    short readShort(const char *data) __asm__("FUN_08933f0c");
    long long readRawValue(const char *data) __asm__("FUN_08933f2c");
    void appendSmartAttributes(const CHddSmartAttributes &attributes, CHBList<char> &buffer) __asm__("FUN_08933488");
    void parseSmartData(const CHddSmartData &smartData) __asm__("FUN_08933fbc");

    CSPDiagHddProxy *mSPDiagHddProxyPtr;
    CHddMgrIntProxy *mHddMgrIntProxyPtr;
    bool m_selfTestStarted;
    unsigned char m_identificationRequests;
    unsigned char m_smartRequester;
    int m_diagnosticStatus;
    long m_deviceErrorCode;
    CHddSelfTestRequests m_selfTestRequests;
    long m_medium;
    void *m_file;
    CHddSmartAttributes m_smartAttributes;
};

#endif
