#ifndef CGDRIVEIMPL_H
#define CGDRIVEIMPL_H

#pragma interface

#include "CGMappingTable.h"
#include "CHBString.h"
#include "CHBTrace.h"

class CGDriveImpl;

static inline int isEqual(int a, int b)
{
    return a == b;
}

static inline int isDifferent(int a, int b)
{
    return a != b;
}

struct CDriveSlotList {
    const int &operator[](int slot) const __asm__("FUN_083c9e78");
    int &operator[](int slot) __asm__("FUN_083cf190");
    void append(const int &state) __asm__("FUN_083cf2c4");
    void resize(int count, const int &fill) __asm__("FUN_083cf098");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CDriveLoaderInfo {
    CDriveLoaderInfo();
    ~CDriveLoaderInfo();
    CDriveLoaderInfo &operator=(const CDriveLoaderInfo &other) __asm__("FUN_08f6fa80");

    int slot() const { return m_slot; }
    void setSlot(int slot) { m_slot = slot; }
    const CDriveSlotList &slots() const { return m_slots; }

    int m_0;
    int m_slot;
    CDriveSlotList m_slots;
    int m_24[4];
};

struct CDriveStateInfo {
    CDriveStateInfo();
    ~CDriveStateInfo();
    CDriveStateInfo &operator=(const CDriveStateInfo &other) __asm__("FUN_08f6f92c");

    int state() const { return m_state; }

    int m_0;
    int m_state;
    int m_temperature;
};

class CGDriveIf {
public:
    CGDriveIf(CGDriveImpl *drive);
    virtual ~CGDriveIf();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void setSlotInformation(const CDriveSlotList &slots);
    void requestSelect(const int &slot) __asm__("FUN_083cab0c");
    void requestAbort() __asm__("FUN_083caba8");
    void setDriveSpeed(const int &discType, const int &speed, const int &value) __asm__("FUN_083cac20");
    void updateDriveState(const CDriveStateInfo &info) __asm__("FUN_083cae2c");
    void updateSlotInformation(const CDriveSlotList &slots) __asm__("FUN_083cb2c4");
    void notifyEject(const int &reason) __asm__("FUN_083cb0c4");
    void notifyAbort(const int &reason) __asm__("FUN_083cb144");
    void notifyInsert(const int &reason) __asm__("FUN_083cb1c4");
    void notifySelect(const int &reason) __asm__("FUN_083cb244");
    void notifyError(const int &type, const int &reason) __asm__("FUN_083cb028");
    void updateDriveEnabled(const int &enabled) __asm__("FUN_083cafc4");

    const CDriveStateInfo &driveState() const { return m_driveState; }
    const int &driveEnabled() const { return m_driveEnabled; }
    const int &driveEnabledStatus() const { return m_driveEnabledStatus; }
    const int &slotInformationStatus() const { return m_slotInformationStatus; }
    const int &pickupStatus() const { return m_pickupStatus; }
    const int &pickupSlot() const { return m_pickupSlot; }

    int m_4[39];
    int m_driveEnabled;
    int m_164[4];
    CDriveStateInfo m_driveState;
    int m_192[2];
    int m_pickupSlot;
    int m_204[6];
    int m_driveEnabledStatus;
    int m_slotInformationStatus;
    int m_236;
    int m_pickupStatus;
    int m_244[2];
    CGDriveImpl *m_drive;
};

class CGDriveControlProxy {
public:
    CGDriveControlProxy(CGDriveImpl *drive, const CHBString &name);
    virtual ~CGDriveControlProxy();
    void requestLoaderInfo() __asm__("FUN_083c9610");
    void insert() __asm__("FUN_083cc2ec");
    void load() __asm__("FUN_083cc320");
    void eject() __asm__("FUN_083cc354");
    void select(int slot) __asm__("FUN_083cc388");
    void responseFatalError(const int &error) __asm__("FUN_083cdb98");
    void responseLoaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus,
                            const CDriveLoaderInfo &info) __asm__("FUN_083cdc54");

private:
    int m_4[6];
    CGDriveImpl *m_drive;
};

class CGDriveFsmHandler {
public:
    CGDriveFsmHandler(CGDriveImpl *drive);
    virtual ~CGDriveFsmHandler();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void processCommand() __asm__("FUN_083ccc28");
    void retract(int finish) __asm__("FUN_083cca24");

private:
    enum { Insert, Load, Eject, Select, Retract };

    void checkFinished() __asm__("FUN_083cc5cc");
    void load(int finish) __asm__("FUN_083cc690");
    void insert(int finish) __asm__("FUN_083cc6fc");
    void select(unsigned char slot, int finish) __asm__("FUN_083cc760");
    void eject(int finish) __asm__("FUN_083cc7dc");
    int canRetract(short slot) __asm__("FUN_083cca90");
    int canInsert(short slot) __asm__("FUN_083ccadc");
    void changeSlot() __asm__("FUN_083ccb48");

    CGDriveImpl *m_drive;
    short m_slot;
    int m_finished;
    int m_request;
};

class CGDriveDevFSM {
public:
    CGDriveDevFSM(CGDriveFsmHandler *handler);
    virtual ~CGDriveDevFSM();
    void initialize() __asm__("FUN_083cb5d8");
    void rcvdReinitialization() __asm__("FUN_083cb7f4");
    void reset() __asm__("FUN_083cba48");
    void validSlot() __asm__("FUN_083cbbe0");
    void driveCmd(const int &slot) __asm__("FUN_083cbcfc");
    void diagnosticInfo(const int &temperatureStatus, const int &errorCode) __asm__("FUN_083cbe6c");

private:
    CGDriveFsmHandler *m_handler;
    int m_states[11];
    int m_state;
    int m_inTrigger;
};

class CGDriveImpl {
public:
    enum { Abort = 2, Insert, Eject, Select };
    enum { CurrentSlot = -2 };

    CGDriveImpl(int id);
    virtual ~CGDriveImpl();
    void reset() __asm__("FUN_083c98f0");
    void reopen() __asm__("FUN_083c9e30");
    void updateSlotInformation(const CDriveSlotList &slots) __asm__("FUN_083c96e0");
    void updatePickup(const int &state, const int &slot) __asm__("FUN_083c9974");
    void updateLoader(const int &status, const int &slot) __asm__("FUN_083c99c4");
    int filterMappingState(int current, int next) __asm__("FUN_083c9a14");
    int isSlotValid(int slot) __asm__("FUN_083c9a78");
    void setDriveSpeed(const int &discType, const int &speed, const int &value) __asm__("FUN_083c9bfc");
    void dispatchDiagnosticInfo(const int &temperatureStatus, int temperature, const int &errorCode)
        __asm__("FUN_083c9d50");
    void dispatchDriveCmd(const int &command, const int &reason, const int &slot, const int &loadToPickup,
                          const int &allowInsert) __asm__("FUN_083c9eac");
    void processMappingState(const int &state, const CDriveSlotList &slots, int slot) __asm__("FUN_083ca250");
    void retryLoaderInfo() __asm__("FUN_083ca514");
    void dispatchLoaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus,
                            const CDriveLoaderInfo &info) __asm__("FUN_083ca5d0");

    int isLoaderInfoReceived() const { return m_loaderInfoReceived; }

    int m_id;
    CGDriveIf m_interface;
    CGDriveControlProxy m_proxy;
    CGDriveFsmHandler m_handler;
    CGDriveDevFSM m_fsm;
    int m_pickupState;
    int m_command;
    int m_requestedSlot;
    int m_loadToPickup;
    int m_allowInsert;
    CDriveLoaderInfo m_loaderInfo;
    int m_discStatus;
    int m_numberOfSlots;
    int m_request;
    int m_error;
    CGMappingTable m_mappingTable;
    volatile int m_loaderInfoReceived;
    int m_mechanicalStatus;
    int m_mappingState;
    int m_commandState;
    char m_retries;
    int m_doorStatus;
    int m_doorOpened;
};

const char *driveCommandName(int command) __asm__("FUN_08f70738");

#endif
