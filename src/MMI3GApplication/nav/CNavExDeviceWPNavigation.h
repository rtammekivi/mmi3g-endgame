#ifndef CNAVEXDEVICEWPNAVIGATION_H
#define CNAVEXDEVICEWPNAVIGATION_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceWPNavigationClient {
public:
    CNavExDeviceWPNavigationClient();
    virtual ~CNavExDeviceWPNavigationClient();

private:
    int m_4[40];
};

class CNavExDeviceWPNavigation {
public:
    CNavExDeviceWPNavigation(int instance);
    virtual ~CNavExDeviceWPNavigation();
    int requestWP_TrackpointDataGet(const CMostHandle &handle, int &start, int &count, int &sorting, CNavWaypointFilter &filter) __asm__("FUN_08e1fa28");
    int requestWP_TrackpointNavigationDataGet(const CMostHandle &handle, int &start, int &count, unsigned short &fields, int &sorting, CNavWaypointFilter &filter) __asm__("FUN_08e1fb10");
    int requestWP_AddTrack(const CMostHandle &handle, unsigned short &position, unsigned short &count, CNavWaypointList &track) __asm__("FUN_08e1fcf0");
    int requestWP_AddWaypoint(const CMostHandle &handle, unsigned short &position, CNavLocationCriteria &location) __asm__("FUN_08e1fdc8");
    void responseWP_TrackpointDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list) __asm__("FUN_08e1fe94");
    void responseWP_TrackpointLatest(const CMostHandle &handle, const CNavWritable &destination) __asm__("FUN_08e20218");
    void responseWP_WaypointInfo(const CMostHandle &handle, const CHBString &name, const CNavWritable &description) __asm__("FUN_08e2037c");
    int requestWP_TrackpointDataClean(const CMostHandle &handle, int &start, int &count, int &sorting, CNavWaypointFilter &filter) __asm__("FUN_08e1fc08");
    void responseWP_TrackpointNavigationDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list) __asm__("FUN_08e200a0");
    void responseWP_TrackpointGuidanceDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list) __asm__("FUN_08e2015c");
    void responseWP_NextWaypointInfo(const CMostHandle &handle, const CHBString &name, const CNavWritable &description) __asm__("FUN_08e2044c");

private:
    void registerClients() __asm__("FUN_08e2051c");

    CNavExDeviceWPNavigationClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
