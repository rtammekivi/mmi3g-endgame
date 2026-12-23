#ifndef CSGDRIVEHANDLERIMPL_H
#define CSGDRIVEHANDLERIMPL_H

#include "CHBString.h"
#include "LoaderInfo.h"

class CHBPOSIXDevice;
class CGPosixDeviceHandler;

struct CLoaderSettings {
    CLoaderSettings();
    ~CLoaderSettings();

    CHBString m_dllPath;
    bool m_simulation;
    int m_pollingInterval;
    unsigned m_retries;
};

struct CDriveSettings {
    CDriveSettings &operator=(const CDriveSettings &settings);

    CHBString m_dllPath;
    bool m_simulation;
    CHBString m_deviceName;
    CHBString m_softwareVersion;
    CHBString m_softwareDate;
    CHBString m_softwareTime;
    int m_pollingInterval;
    unsigned m_retries;
};

struct CInterfaceVersion {
    ~CInterfaceVersion();
    int m_0[2];
};

class CHBService {
public:
    CHBService();
    virtual ~CHBService();

private:
    int m_4[4];
};

class CSGDriveHandlerStubBase {
public:
    CSGDriveHandlerStubBase();
    virtual ~CSGDriveHandlerStubBase();
    virtual void onMessage(void *message);
    virtual CInterfaceVersion interfaceVersion();
    virtual void start(const CDriveSettings &settings);
    virtual void stop();
    virtual void attributeAdded(int id);
    virtual void attributeRemoved(int id);

private:
    char m_4[104];
};

class CHBClient {
public:
    virtual ~CHBClient();
    virtual void onMessage(void *message);

private:
    int m_4[3];
};

class CHBListener {
public:
    virtual ~CHBListener();
    virtual void available();
    virtual void unavailable();
};

class CSPLoaderControlClient : public CHBClient, public CHBListener {
public:
    CSPLoaderControlClient(const char *name);
    virtual ~CSPLoaderControlClient();
    virtual void onMessage(void *message);
    virtual void loaderInfoChanged(const LoaderInfo &info, const int &status);
    virtual void driveInfoChanged(const DriveInfo &info, const int &status);
    virtual void connectionChanged(const int &connection, const int &status);
    virtual void startResult(int result);
    virtual void stopResult(int result);
    virtual void retractResult(int result);
    virtual void ejectResult(int result);
    virtual void loadResult(int result);
    virtual void selectSlotResult(int result);
    virtual void ejectSlotResult(int result);
    virtual void closeDoorResult(int result);
    virtual void setDriveSpeedResult(int result);
    virtual void setTemperatureResult(int result);
    virtual void versionChanged();
    virtual void available();
    virtual void unavailable();

    void start(const CLoaderSettings &settings) __asm__("FUN_08067410");
    void stop() __asm__("FUN_08067444");
    void retract() __asm__("FUN_08069854");
    void eject() __asm__("FUN_08069888");
    void load() __asm__("FUN_080698bc");
    void selectSlot(unsigned char slot) __asm__("FUN_080698f0");
    void ejectSlot(unsigned char slot) __asm__("FUN_08069924");
    void closeDoor() __asm__("FUN_08069958");
    void setDriveSpeed(const int *speed) __asm__("FUN_080699c0");
    void request(unsigned id, bool notify) __asm__("FUN_080736b0");

private:
    void *m_broker;
    int m_24;
};

class CHBRecursiveMutex {
public:
    CHBRecursiveMutex(int recursive, int shared);
    ~CHBRecursiveMutex();

private:
    int m_0[4];
};

class CSGDriveHandlerImpl : public CHBService, public CSGDriveHandlerStubBase, public CSPLoaderControlClient {
public:
    CSGDriveHandlerImpl();
    virtual CInterfaceVersion interfaceVersion();
    virtual ~CSGDriveHandlerImpl();
    virtual void start(const CDriveSettings &settings);
    virtual void stop();
    virtual void loaderInfoChanged(const LoaderInfo &info, const int &status);
    virtual void driveInfoChanged(const DriveInfo &info, const int &status);
    virtual void connectionChanged(const int &connection, const int &status);

    void lock() __asm__("FUN_08067b4c");
    void unlock() __asm__("FUN_08067b68");
    const LoaderInfo &loaderInfo() const __asm__("FUN_0806810c");
    const DriveInfo &driveInfo() const __asm__("FUN_08068120");
    int isConnected() const __asm__("FUN_08068134");
    int driveAccess() const __asm__("FUN_08068148");
    CHBPOSIXDevice *device() const __asm__("FUN_08068170");
    int isDriveInfoReady() const __asm__("FUN_08068182");
    int isLoaderInfoReady() const __asm__("FUN_08068196");

private:
    CGPosixDeviceHandler *m_handler;
    CHBPOSIXDevice *m_device;
    int m_fd;
    LoaderInfo m_loaderInfo;
    int m_loaderInfoReady;
    unsigned m_receivedChanges;
    DriveInfo m_driveInfo;
    int m_driveInfoReady;
    int m_connected;
    int m_driveAccess;
    CHBString m_deviceName;
    CHBString m_dllPath;
    CHBString m_softwareVersion;
    CHBString m_softwareDate;
    CHBString m_softwareTime;
    CHBRecursiveMutex m_mutex;
};

#endif
