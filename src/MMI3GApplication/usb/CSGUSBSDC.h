#ifndef CSGUSBSDC_H
#define CSGUSBSDC_H

#pragma interface

#include "CHBTrace.h"
#include "CHBJobThread.h"
#include "CMostServiceImpl.h"
#include "CMediaLauncher.h"

struct CUsbSdcDetection {
    CUsbSdcDetection();
    ~CUsbSdcDetection();

    unsigned char m_running;
    int m_deviceType;
};

class CUsbSdcDetectionList {
public:
    int count() const { return m_count; }
    CUsbSdcDetection &at(int index) __asm__("FUN_089c0a8c");
    void add(const CUsbSdcDetection &detection) __asm__("FUN_089c0e2c");

private:
    int m_count;
    int m_4[2];
};

class CUsbSdcKnownDeviceList {
public:
    int count() const { return m_count; }
    CUsbSdcDevice &at(int index) __asm__("FUN_089c0a54");
    void add(const CUsbSdcDevice &device) __asm__("FUN_089c0ca8");
    void remove(int first, int last) __asm__("FUN_089c0ac4");

private:
    int m_count;
    int m_4[2];
};

class CMediaLauncherInfoList {
public:
    int count() const { return m_count; }
    const CMediaLauncherInfo &at(int index) const __asm__("FUN_089c0a1c");

private:
    int m_count;
    int m_4[2];
};

struct CMediaLauncherMessage {
    int m_0[5];
    CMediaLauncherEvent m_event;
};

class CSGUSBSDCStub {
public:
    CSGUSBSDCStub();
    virtual ~CSGUSBSDCStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void responseConnected(int connected);
    virtual void s6();
    virtual void s7();
    virtual void requestUnplug(int device);
    virtual void requestSwitchPower(int device, int power);
    virtual void requestPowerState(int device);
    virtual void responseUnplug(const int &result);
    virtual void updateDevice(const int &added, const int &deviceType, const int &subType, const CHBString &mountPath, const int &errorCode, const int &error, const unsigned char &slot, const unsigned char &upstreamPort, const unsigned char &upstreamDevice, const int &writeProtected);
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    void setUnavailable(unsigned id) __asm__("FUN_089c24a8");
    void sendAttribute(unsigned id) __asm__("FUN_089c28f4");

    CUsbSdcDetectionList &detections() { return m_detections; }

protected:
    int m_4[26];
    CUsbSdcDetectionList m_detections;
    int m_78[3];
    CUsbSdcKnownDeviceList m_devices;
    int m_90[20];
};

class CUsbDeviceListener {
public:
    CUsbDeviceListener();
    virtual ~CUsbDeviceListener();
    virtual void onDevice();

private:
    int m_4[3];
};

class CUsbPowerListener {
public:
    CUsbPowerListener();
    virtual ~CUsbPowerListener();
    virtual void onPower();

private:
    int m_4[3];
};

void startDevices(CUsbDeviceListener *listener) __asm__("FUN_089bf90c");
void startPower(CUsbPowerListener *listener) __asm__("FUN_089bf928");

class CSGUSBSDC : public CHBObject, public CSGUSBSDCStub, public CUsbDeviceListener, public CUsbPowerListener {
public:
    CSGUSBSDC();
    virtual ~CSGUSBSDC();
    virtual void onDevice();
    virtual void onPower();
    virtual void requestUnplug(int device);
    virtual void requestSwitchPower(int device, int power);
    virtual void requestPowerState(int device);
    void processMediaLauncher(const CMediaLauncherMessage &message) __asm__("FUN_089c0e58");
    void traceInfo(const CMediaLauncherInfo &info) __asm__("FUN_089c0054");
    CSGUSBSDC *self() __asm__("FUN_089bf8fc") __attribute__((const));

private:
    unsigned short m_worker;
    unsigned short m_powerMonitor;
    CHBJobThread m_unplugJobs;
    CHBJobId m_unplugJob;
    CHBJobThread m_switchPowerJobs;
    CHBJobId m_switchPowerJob;
    CHBJobThread m_powerStateJobs;
    CHBJobId m_powerStateJob;
    CHBString m_deviceName;
    int m_deviceId;
    int m_connected;
    int m_launcherConnected;
    int m_powerConnected;
};

#endif
