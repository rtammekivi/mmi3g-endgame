#ifndef CNAVEXDEVICEMAPROUTEDISPLAY_H
#define CNAVEXDEVICEMAPROUTEDISPLAY_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceMapRouteDisplayClient {
public:
    CNavExDeviceMapRouteDisplayClient();
    virtual ~CNavExDeviceMapRouteDisplayClient();

private:
    int m_4[40];
};

class CNavExDeviceMapRouteDisplay {
public:
    CNavExDeviceMapRouteDisplay(int instance);
    virtual ~CNavExDeviceMapRouteDisplay();
    int requestMRD_GetSegments(const CMostHandle &handle, CNavSegmentId &from, int &routeHandle, int &count, int &mode, CNavByteList &types, int &includeScope, CNavSegmentId &scope) __asm__("FUN_08e24aec");
    void responseMRD_GetSegments(const CMostHandle &handle, int state, const CNavWritable &segments) __asm__("FUN_08e246f8");
    void responseMRD_GetSegments(const CMostHandle &handle, int state, const CNavDataBuffer &segments) __asm__("FUN_08e247c8");

private:
    void registerClients() __asm__("FUN_08e248e8");

    CNavExDeviceMapRouteDisplayClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
