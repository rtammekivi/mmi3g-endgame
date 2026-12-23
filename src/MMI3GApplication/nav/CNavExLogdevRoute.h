#ifndef CNAVEXLOGDEVROUTE_H
#define CNAVEXLOGDEVROUTE_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevRouteClient {
public:
    CNavExLogdevRouteClient();
    virtual ~CNavExLogdevRouteClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevRoute {
public:
    CNavExLogdevRoute(int instance);
    virtual ~CNavExLogdevRoute();
    void requestRouteNewTrip(const CNavWritable &trip, int mode, const CNavWritable &destination) __asm__("FUN_08e2bc38");
    void requestGDT_Visibility(const CNavSegmentId &segment, const int &visible) __asm__("FUN_08e2bd08");
    int responseRI_GetRouteSections(int session, int &routeHandle, int &state, CNavRouteSections &sections, int isLast) __asm__("FUN_08e2bdd0");
    int responseRI_RouteSectionChanged(unsigned &routeHandle, CNavSegmentId &section, unsigned &change) __asm__("FUN_08e2bef8");
    int responseRG_NextManeuverDescriptor(unsigned char &state, unsigned char &count, CNavManeuverDescriptor &descriptor) __asm__("FUN_08e2c060");
    int responseRG_NextManeuverDescriptorEx(unsigned char &state, unsigned char &count, CNavManeuverDescriptor &descriptor) __asm__("FUN_08e2c110");
    int fetchSensorReplay_ActiveTripDefinition(int &tripId, CNavTripDefinition &trip) __asm__("FUN_08e2c1c0");
    int sendDeviationCalculate(int routeHandle, const CNavDataBuffer &deviation) __asm__("FUN_08e2c29c");
    int requestRP_DeviationCalculateUnblockAll(int routeHandle) __asm__("FUN_08e2c4c4");
    int requestRP_DeviationCalculateJamAhead(int routeHandle, int length) __asm__("FUN_08e2c588");
    int requestRP_DeviationCalculateWithHRInfo(int routeHandle, int isAvoided, int length, const CNavSegmentId &from, const CNavSegmentId &to) __asm__("FUN_08e2c360");
    int sendDeviations(int routeHandle, const CNavDeviationList &list) __asm__("FUN_08e2c30c");
    int requestRP_DeviationCalculateWithHRInfo(int routeHandle, int isAvoided, int length, const CNavSegmentId &from) __asm__("FUN_08e2c468");
    int requestGDT_Delete(const CNavIntList &trips) __asm__("FUN_08e2c7d0");
    int requestRoute_ChangeRouteOptions(int routeHandle, int mode, const CHBString &name, const CNavByteList &waypoints, const CNavWritable &options) __asm__("FUN_08e2c8bc");
    int requestRI_GetRouteSections(int routeHandle, int count, int mode, const CNavByteList &types, const CNavSegmentId &from, int includeScope, const CNavSegmentId &scope) __asm__("FUN_08e2ca1c");
    bool responseRP_DeviationSegmentsGet(CNavTextList &segments) __asm__("FUN_08e2cc08");

private:
    void registerClients() __asm__("FUN_08e2c650");

    CNavExLogdevRouteClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
