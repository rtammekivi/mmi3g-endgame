#ifndef CNAVEXDEVICESTATUSCONTROL_H
#define CNAVEXDEVICESTATUSCONTROL_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceStatusControlClient {
public:
    CNavExDeviceStatusControlClient();
    virtual ~CNavExDeviceStatusControlClient();

private:
    int m_4[40];
};

class CNavExDeviceStatusControl {
public:
    CNavExDeviceStatusControl(int instance);
    virtual ~CNavExDeviceStatusControl();
    int setNav_DateTime(CNavDateTime &dateTime) __asm__("FUN_08e21480");
    int setNav_VersionInfo(CNavSoftwareVersion &version) __asm__("FUN_08e21590");
    int requestNav_PreloadDatabase(CNavLocationCriteria &criteria, int &mode) __asm__("FUN_08e21638");
    void responseNav_UserInterfaceLanguage(const CNavLanguage &language, int state) __asm__("FUN_08e21798");
    void responseNav_DatabaseLanguage(const CNavLanguage &language, int state) __asm__("FUN_08e21900");
    void responseNav_DiskInfo(const CMostHandle &handle, const CNavDiskList &disks, int id) __asm__("FUN_08e21afc");
    void responseNav_AllDiskInfos(const CNavDiskList &disks) __asm__("FUN_08e21c34");
    void responseNav_DateTime(const CNavDateTime &dateTime) __asm__("FUN_08e21cb4");

private:
    void registerClients() __asm__("FUN_08e21ed8");

    CNavExDeviceStatusControlClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
