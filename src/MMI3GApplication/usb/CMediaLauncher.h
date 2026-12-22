#ifndef CMEDIALAUNCHER_H
#define CMEDIALAUNCHER_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

enum EMediaLauncherSync {
    MEDIA_LAUNCHER_SYNC = 5
};

struct CMediaLauncherRequest {
    char m_0[8];
    unsigned char m_bus;
    unsigned char m_device;
    char m_a[218];
    char m_name[148];
};

struct CUsbSdcDevice {
    CUsbSdcDevice();
    ~CUsbSdcDevice();

    int m_deviceType;
    int m_subType;
    unsigned char m_port;
    unsigned char m_device;
    int m_c[5];
    CHBString m_mountPath;
    CHBString m_24;
    CHBString m_28;
    int m_errorCode;
    int m_error;
    unsigned char m_slot;
    unsigned char m_upstreamPort;
    unsigned char m_upstreamDevice;
    int m_writeProtected;
};

class CMediaLauncherInfo {
public:
    CMediaLauncherInfo();
    CMediaLauncherInfo(const int &type);
    CMediaLauncherInfo(const EMediaLauncherSync &sync);
    CMediaLauncherInfo(const int &event, const int &slot, const int &type, const CMediaLauncherRequest &request);
    CMediaLauncherInfo(const int &event, const int &slot, const int &type, const int &reason, const int &code, const unsigned char &slotNumber, const unsigned char &upstreamPort, const unsigned char &upstreamDevice);
    ~CMediaLauncherInfo();
    CMediaLauncherInfo(const CMediaLauncherInfo &other);
    void copyTo(CUsbSdcDevice &device) const __asm__("FUN_089c3e78");
    CMediaLauncherInfo &operator=(const CMediaLauncherInfo &other) __asm__("FUN_089c3db4");
    int isAdded() const { return m_event == 1 || m_event == 3; }
    int isRemoved() const { return m_event == 2 || m_event == 4; }
    void setError(int error) { m_error = error; }

    int m_status;
    int m_event;
    int m_deviceType;
    int m_subType;
    unsigned char m_port;
    unsigned char m_device;
    int m_14;
    int m_18;
    CHBString m_1c;
    CHBString m_20;
    CHBString m_24;
    CHBString m_mountPath;
    CHBString m_2c;
    CHBString m_30;
    int m_errorCode;
    int m_error;
    unsigned char m_slot;
    unsigned char m_upstreamPort;
    unsigned char m_upstreamDevice;
    int m_writeProtected;
};

class CMediaLauncherInfoList;

class CMediaLauncherEvent {
public:
    CMediaLauncherEvent();
    CMediaLauncherEvent(const CMediaLauncherInfo &info);
    ~CMediaLauncherEvent();
    void add(const CMediaLauncherInfo &info) __asm__("FUN_089c47f0");
    void send() __asm__("FUN_089c4090");
    const CMediaLauncherInfoList &infos() const __asm__("FUN_089c443c");

private:
    int m_0[20];
};

class CMediaLauncherUnplugJob {
public:
    int unplug() __asm__("FUN_089c40b0");

private:
    int isStopped() const { return m_stopped != 0; }

    int m_0[5];
    volatile int m_stopped;
    int m_18[3];
    CHBString m_name;
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual int run() = 0;

private:
    int m_4[10];
};

struct CFileSet {
    int m_bits[8];
};

class CMediaLauncherWorker : public CHBWorkerThread {
public:
    CMediaLauncherWorker();
    virtual ~CMediaLauncherWorker();
    virtual int run() __asm__("FUN_089c4e9c");

private:
    void requestNotifications() __asm__("FUN_089c48d0");
    void parse(const char *text) __asm__("FUN_089c4d70");
    int parseLine(const CHBString &line, CMediaLauncherInfo &info) __asm__("FUN_089c4a70");
    static int splitLine(const CHBString &line, int &event, int &slot, int &type, CHBString &device, CHBString &path, int &reason, int &code, unsigned char &slotNumber, unsigned char &upstreamPort, unsigned char &upstreamDevice, unsigned char &number, unsigned char &bus) __asm__("FUN_089c51ec");

    int m_file;
    CFileSet m_files;
    int m_running;
    int m_84;
};

#endif
