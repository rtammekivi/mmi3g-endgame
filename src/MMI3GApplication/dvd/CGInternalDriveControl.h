#ifndef CGINTERNALDRIVECONTROL_H
#define CGINTERNALDRIVECONTROL_H

#pragma interface

#include "CGDriveImpl.h"

struct CDriverLoaderInfo {
    int m_mechanicalStatus;
    int m_discStatus;
    int m_doorStatus;
    unsigned char m_numberOfSlots;
    unsigned char m_currentSlot;
    int m_slotStates[10];
    int m_discType;
    int m_60[47];
    int m_temperatureStatus;
    int m_temperature;
    int m_errorCode;
    unsigned m_changeMask;
    unsigned char m_missedEvent;
};

struct CDriverDriveInfo {
    char m_softwareDate[64];
    char m_softwareTime[64];
    char m_softwareVersion[64];
    int m_driveType;
    char m_vendorId[158];
    char m_productId[17];
    char m_productVersion[5];
    unsigned char m_numberOfSlots;
};

struct CDriveInformation {
    CDriveInformation();
    ~CDriveInformation();

    void setProductId(const CHBString &id) { m_productId = id; }
    void setProductVersion(const CHBString &version) { m_productVersion = version; }
    void setSoftwareDate(const CHBString &date) { m_softwareDate = date; }
    void setSoftwareTime(const CHBString &time) { m_softwareTime = time; }
    void setSoftwareVersion(const CHBString &version) { m_softwareVersion = version; }
    void setNumberOfSlots(int count) { m_numberOfSlots = count; }
    void setDriveType(int type) { m_driveType = type; }
    void setVendorId(const CHBString &id) { m_vendorId = id; }

    int m_0[2];
    CHBString m_vendorId;
    CHBString m_productId;
    CHBString m_productVersion;
    int m_20;
    int m_numberOfSlots;
    CHBString m_softwareDate;
    CHBString m_softwareTime;
    CHBString m_softwareVersion;
    int m_driveType;
};

class CHBIODevice {
public:
    CHBIODevice();
    ~CHBIODevice();
    int open(const char *name, int mode) __asm__("FUN_0807ff70");
    int close() __asm__("FUN_0808001c");
    int isOpen() const __asm__("FUN_08082e38");
    int control(unsigned command, void *data, unsigned size, int *result, unsigned timeout) __asm__("FUN_0808028c");

private:
    int m_0[3];
};

class CGInternalDriveEvent {
public:
    CGInternalDriveEvent(int source);
    ~CGInternalDriveEvent();

    int m_0[6];
    CDriverLoaderInfo m_loaderInfo;
    int m_type;
    int m_296[10];
};

class CSGDriveControlStub {
public:
    CSGDriveControlStub();
    virtual ~CSGDriveControlStub();
    virtual void dispatch();
    virtual void registerSignals();
    virtual void requestInit();
    virtual void requestInsert();
    virtual void requestLoad();
    virtual void requestEject();
    virtual void requestSelectSlot(const int &slot);
    virtual void requestCloseDoor();
    virtual void requestLoaderInfo();
    virtual void requestDiagnosticInfo();
    virtual void requestDriveInfo();
    virtual void requestDiscInfo();
    virtual void setDriveSpeed(const int &discType, const int &speed);
    virtual void enableDriveAccess();
    virtual void disableDriveAccess();
    virtual void responseInit();
    virtual void responseLoaderInfo(const int &mechanicalStatus, const int &discStatus, const int &doorStatus,
                                    const CDriveLoaderInfo &info);
    virtual void responseDiagnosticInfo(const int &temperatureStatus, const int &temperature, const int &errorCode);
    virtual void responseDriveInfo(const CDriveInformation &info);
    virtual void responseDiscInfo(const int &discType);
    virtual void responseFatalError(const int &error);

private:
    int m_4[26];
};

class CGInternalDriveListener {
public:
    CGInternalDriveListener();
    virtual ~CGInternalDriveListener();
    virtual void processEvent(const CGInternalDriveEvent &event);
    void connect() __asm__("FUN_083ce178");

private:
    int m_4[3];
};

class CGInternalDriveControl : public CSGDriveControlStub, public CGInternalDriveListener {
public:
    CGInternalDriveControl(int configuration);
    virtual ~CGInternalDriveControl();
    virtual void requestInit();
    virtual void requestSelectSlot(const int &slot);
    virtual void requestDiagnosticInfo();
    virtual void requestDriveInfo();
    virtual void requestDiscInfo();
    virtual void requestLoaderInfo();
    virtual void setDriveSpeed(const int &discType, const int &speed);
    virtual void enableDriveAccess();
    virtual void disableDriveAccess();
    virtual void loaderEvent();
    virtual void deviceEvent();
    virtual void processEvent(const CGInternalDriveEvent &event);
    void setDriveAccess(int access) __asm__("FUN_083ceae8");
    void processLoaderInfo(const CDriverLoaderInfo &info) __asm__("FUN_083cf2e0");

private:
    void openDevice() __asm__("FUN_083ce0d8");
    void startWorker() __asm__("FUN_083cef1c");
    void terminateWorker() __asm__("FUN_083ce05c");

    int m_configuration;
    short m_workerContext;
    CHBIODevice m_device;
    int m_mechanicalStatus;
    int m_discStatus;
    int m_doorStatus;
    CDriveLoaderInfo m_loaderInfo;
    unsigned m_timeout;
};

struct CGInternalDriveConfiguration {
    int m_0;
    CHBString m_deviceName;
    int m_channel;
};

class CGInternalDriveWorker {
public:
    int openDevice() __asm__("FUN_083cfe08");
    void closeDevice() __asm__("FUN_083cfd44");

private:
    int m_0[11];
    CGInternalDriveConfiguration *m_configuration;
    CHBIODevice m_device;
    int m_60[67];
    int m_notificationBuffer;
    unsigned m_timeout;
};

int driveTypeFromDriver(int type) __asm__("FUN_083cf964");
int discTypeFromDriver(int type) __asm__("FUN_083cf998");
int discTypeToDriver(int type) __asm__("FUN_083cf9cc");
int mechanicalStatusFromDriver(int status) __asm__("FUN_083cfa00");
int doorStatusFromDriver(int status) __asm__("FUN_083cfa40");
int discStatusFromDriver(int status) __asm__("FUN_083cfa70");
int slotStateFromDriver(int state) __asm__("FUN_083cfab0");
int temperatureStatusFromDriver(int status) __asm__("FUN_083cfae4");
int errorCodeFromDriver(int code) __asm__("FUN_083cfb14");
int driveSpeedToDriver(int speed) __asm__("FUN_083cfbd8");
const char *changeMaskName(unsigned mask) __asm__("FUN_083cfb4c");

const char *mechanicalStatusName(const int &status) __asm__("FUN_08f70164");
const char *discStatusName(const int &status) __asm__("FUN_08f701d4");
const char *doorStatusName(const int &status) __asm__("FUN_08f70244");
const char *temperatureStatusName(const int &status) __asm__("FUN_08f70280");
const char *errorCodeName(const int &code) __asm__("FUN_08f702d8");
const char *driveTypeName(int type) __asm__("FUN_08f70428");
const char *discTypeName(int type) __asm__("FUN_08f70480");
const char *slotStateName(int state) __asm__("FUN_08f706d4");

#endif
