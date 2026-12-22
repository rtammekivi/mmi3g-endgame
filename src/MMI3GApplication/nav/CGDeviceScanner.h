#ifndef CGDEVICESCANNER_H
#define CGDEVICESCANNER_H

#pragma interface

#include "CHBNetworkMasterShadow.h"

class CHBNetworkMasterDiagStub {
public:
    void updateConfiguration(int state) __asm__("FUN_08dd676c");
    void updateDevices() __asm__("FUN_08dd67da");
    void updateRescan() __asm__("FUN_08dd67fc");
};

class CGApplicationMonitor {
public:
    CGApplicationMonitor(class CGDeviceScanner *scanner, CHBNetworkMasterDiagStub *diagnostics,
                         const CHBMOSTServiceAddressList *services, CHBNetServiceWrapper *netService);
    virtual ~CGApplicationMonitor();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void stop() __asm__("FUN_08de1a44");
    void restart(const CHBContextIdList &devices) __asm__("FUN_08de281c");
    void update(const CHBContextIdList &devices) __asm__("FUN_08de2624");

private:
    int m_4[44];
};

class CHBMOSTServiceList : public CHBMOSTServiceAddressList {
public:
    CHBMOSTServiceList(int allowDuplicates);
    ~CHBMOSTServiceList();
};

struct CHBScannedDevice {
    int requests;
    unsigned conflicts;
    unsigned short deviceId;
};

template <> CHBList<CHBScannedDevice>::CHBList(int capacity);
template <> CHBList<CHBScannedDevice>::~CHBList();
template <> CHBScannedDevice &CHBList<CHBScannedDevice>::operator[](int index) __asm__("FUN_08ddbe60");
template <> const CHBScannedDevice &CHBList<CHBScannedDevice>::operator[](int index) const __asm__("FUN_08ddc214");
template <> void CHBList<CHBScannedDevice>::append(const CHBScannedDevice &device) __asm__("FUN_08dde010");

struct CHBRegistryResponse {
    int m_0[6];
    int functionId;
    unsigned id;
};

class CGDeviceScanner : public CHBTimerListener, public CHBMostEventListener {
public:
    CGDeviceScanner(CHBMOSTInformation *information, CHBNetworkMasterDiagStub *diagnostics,
                    CHBNetServiceWrapper *netService, CHBMOSTServiceBrokerProxy *broker);
    virtual ~CGDeviceScanner();

    unsigned short deviceId(int position) const __asm__("FUN_08ddc24c");
    unsigned short positionAddress(unsigned short deviceId) const __asm__("FUN_08ddc29c");
    void onNetBlockMsg(const CHBMostChipMessage &message) __asm__("FUN_08dddcb8");
    void processInternalMostCommand(const CHBMostChipMessage &message) __asm__("FUN_08ddd3b8");
    void processEvent(const CHBMostChipEvent &event) __asm__("FUN_08ddd6cc");
    void setDeviceConfigurationInvalid() __asm__("FUN_08ddd018");
    void triggerConfigurationNotOk() __asm__("FUN_08ddd368");

private:
    enum State {
        STATE_OFF,
        STATE_ON,
        STATE_CONFLICT,
        STATE_WAITFORCONFLICT,
        STATE_VALIDATING,
        STATE_COMPLETE,
        STATE_WAIT_AFTER_NCE
    };

    enum Conflict { CONFLICT_NONE, CONFLICT_UNINITIALIZED, CONFLICT_MULTIPLE, CONFLICT_DIFFERENT };

    enum {
        MAX_POSITIONS = 0x100,
        MAX_CONFLICTS = 3,
        MAX_RESCANS = 20
    };

    int isNetworkOn() const
    {
        return m_state == STATE_ON || m_state == STATE_VALIDATING || m_state == STATE_WAIT_AFTER_NCE ||
               m_state == STATE_COMPLETE;
    }

    int isConflictPossible() const
    {
        return m_state == STATE_ON || m_state == STATE_COMPLETE || m_state == STATE_VALIDATING ||
               m_state == STATE_WAIT_AFTER_NCE;
    }

    int isRescanPossible() const
    {
        return m_state == STATE_ON || m_state == STATE_VALIDATING || m_state == STATE_COMPLETE ||
               m_state == STATE_WAIT_AFTER_NCE;
    }

    void startTimers(int isRequested) __asm__("FUN_08ddbb24");
    void stopTimers() __asm__("FUN_08ddbadc");
    void setConfigurationOk() __asm__("FUN_08ddbba4");
    void allocateChannels() __asm__("FUN_08ddbbec");
    int checkForConflict(const CHBMostChipMessage &message) __asm__("FUN_08ddbe98");
    void resetDevices(int isAll) __asm__("FUN_08ddc058");
    void requestDevices() __asm__("FUN_08ddc0ec");
    void onRescanTimeout() __asm__("FUN_08ddc1ac");
    void sendConfiguration(int state, const CHBMOSTServiceAddressList &services) __asm__("FUN_08ddc308");
    void registryChanged(int isValid, const CHBMOSTServiceAddressList &added, const CHBMOSTServiceAddressList &removed)
        __asm__("FUN_08ddc8e0");
    void onAllocTableResult(const CHBMessageStream &data) __asm__("FUN_08ddca14");
    void deviceScanFinished() __asm__("FUN_08ddcb10");
    void onValidationTimeout() __asm__("FUN_08ddcc60");
    void startValidation() __asm__("FUN_08ddccc8");
    void startScan() __asm__("FUN_08ddcd44");
    void onAnswerFromIgnoredDevice(const CHBMostChipMessage &message) __asm__("FUN_08ddcdbc");
    void onConflictDelayTimeout() __asm__("FUN_08ddd0f4");
    void onConflict(int conflict) __asm__("FUN_08ddd270");
    void onMprChanged(unsigned char count, unsigned char previous) __asm__("FUN_08ddd480");
    void onNetworkNotReady() __asm__("FUN_08ddd588");
    void onNetOn(const unsigned char *data) __asm__("FUN_08ddd614");
    void collectDevices(CHBContextIdList &devices) __asm__("FUN_08ddd79c");
    void processResponse(const CHBRegistryResponse &response) __asm__("FUN_08ddd884");
    void registerDevice(unsigned short deviceId, unsigned char instanceId, const CHBList<unsigned short> &fblockKeys,
                        unsigned short error) __asm__("FUN_08ddd9e8");
    void onFBlockIDStatus(const CHBMostChipMessage &message, const CHBMessageStream &data) __asm__("FUN_08dddb10");
    void createDevices() __asm__("FUN_08dde02c");

    CHBMOSTServiceBrokerProxy *m_broker;
    int m_rescanInterval;
    int m_isTimerPending;
    int m_scanDelay;
    int m_rescans;
    int m_isScanStarted;
    int m_mode;
    int m_isConfigurationOk;
    int m_isInvalid;
    int m_68;
    int m_isAllocationPending;
    unsigned char m_nodeCount;
    int m_state;
    CHBMOSTInformation *m_information;
    CHBNetworkMasterDiagStub *m_diagnostics;
    CHBNetServiceWrapper *m_netService;
    CHBTimer m_rescanTimer;
    CHBTimer m_validationTimer;
    CHBTimer m_conflictTimer;
    CHBTimer m_conflictDelayTimer;
    CHBTimer m_scanTimer;
    CHBList<CHBScannedDevice> m_devices;
    CHBList<unsigned short> m_deviceIds;
    int m_isRegistryValid;
    int m_isRegistryEmpty;
    unsigned char m_boundary;
    CGApplicationMonitor *m_monitor;
    int m_isMonitorRestart;
    int m_isAllocationChanged;
};

#endif
