#ifndef CNAVEXDEVICEROUTEGUIDANCE_H
#define CNAVEXDEVICEROUTEGUIDANCE_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceRouteGuidanceClient {
public:
    CNavExDeviceRouteGuidanceClient();
    virtual ~CNavExDeviceRouteGuidanceClient();

private:
    int m_4[40];
};

class CNavExDeviceRouteGuidance {
public:
    CNavExDeviceRouteGuidance(int instance);
    virtual ~CNavExDeviceRouteGuidance();
    void responseLR_LaneDescription(unsigned short routeHandle, unsigned char state, const CNavWritable &lanes) __asm__("FUN_08e22bd0");

private:
    void registerClients() __asm__("FUN_08e22c8c");

    CNavExDeviceRouteGuidanceClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
