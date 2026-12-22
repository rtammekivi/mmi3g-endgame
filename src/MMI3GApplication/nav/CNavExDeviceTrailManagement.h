#ifndef CNAVEXDEVICETRAILMANAGEMENT_H
#define CNAVEXDEVICETRAILMANAGEMENT_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceTrailManagementClient {
public:
    CNavExDeviceTrailManagementClient();
    virtual ~CNavExDeviceTrailManagementClient();

private:
    int m_4[40];
};

class CNavExDeviceTrailManagement {
public:
    CNavExDeviceTrailManagement(int instance);
    virtual ~CNavExDeviceTrailManagement();
    int requestWP_TrailStore(const CMostHandle &handle, int &start, int &count, unsigned short &fields, CNavWaypointFilter &filter, CNavTrailName &name, CNavSegmentId &segment) __asm__("FUN_08e2096c");
    int requestHRI_TrailStoreMetaInfo(const CMostHandle &handle, CNavSegmentId &segment, CNavTrailName &name) __asm__("FUN_08e20a74");
    int requestHRI_TrailVisibility(const CMostHandle &handle, CNavSegmentId &segment, int &visible) __asm__("FUN_08e20b40");
    int requestHRI_TrailDelete(const CMostHandle &handle, CNavSegmentId &segment) __asm__("FUN_08e20c0c");

private:
    void registerClients() __asm__("FUN_08e20f70");

    CNavExDeviceTrailManagementClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
