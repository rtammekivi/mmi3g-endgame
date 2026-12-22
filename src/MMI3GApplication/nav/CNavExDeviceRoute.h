#ifndef CNAVEXDEVICEROUTE_H
#define CNAVEXDEVICEROUTE_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceRouteClient {
public:
    CNavExDeviceRouteClient();
    virtual ~CNavExDeviceRouteClient();

private:
    int m_4[40];
};

class CNavExDeviceRoute {
public:
    CNavExDeviceRoute(int instance);
    virtual ~CNavExDeviceRoute();
    int requestRouteNewTrip(const CMostHandle &handle, CNavTrip &trip, int &mode, CNavLocationCriteria &destination) __asm__("FUN_08e22f70");
    int requestRI_GetRouteSections(const CMostHandle &handle, int &routeHandle, int &count, int &mode, CNavByteList &types, CNavSegmentId &from, int &includeScope, CNavSegmentId &scope) __asm__("FUN_08e23d64");
    int requestRoute_ChangeRouteOptions(const CMostHandle &handle, unsigned short &routeHandle, unsigned char &mode, CHBString &name, CNavByteList &waypoints, CNavRouteOptions &options) __asm__("FUN_08e23bb0");
    int readRouteOptions(const CMostPayload &payload, CNavByteList &waypoints, CNavRouteOptions &options) __asm__("FUN_08e23b14");
    int requestRP_DeviationSegmentsGet(int &routeHandle, int &start, int &count, int &mode, CNavLocationCriteria &location) __asm__("FUN_08e230c8");
    int requestRP_DeviationCalculate(const CMostHandle &handle, int &routeHandle, int &count, CNavDeviation &deviation) __asm__("FUN_08e231d0");
    int requestGDT_Visibility(const CMostHandle &handle, CNavSegmentId &segment, int &visible) __asm__("FUN_08e2330c");
    void responseRoute_GetTripDefinition(const CMostHandle &handle, int routeHandle, const CNavWritable &trip, int mode, const CNavWritable &destination) __asm__("FUN_08e23480");
    void responseRI_GetRouteSections(const CMostHandle &handle, int routeHandle, int state, const CNavWritable &sections) __asm__("FUN_08e23558");
    void responseRI_RouteSectionChanged(const CMostHandle &handle, int routeHandle, const CNavSegmentId &section, int change) __asm__("FUN_08e2369c");
    void responseRP_DeviationSegmentsGet(const CMostHandle &handle, int routeHandle, int start, const CNavDeviationSegments &segments) __asm__("FUN_08e23778");

private:
    void registerClients() __asm__("FUN_08e23904");

    CNavExDeviceRouteClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
