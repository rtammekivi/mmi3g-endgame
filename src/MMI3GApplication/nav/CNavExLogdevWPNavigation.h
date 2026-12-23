#ifndef CNAVEXLOGDEVWPNAVIGATION_H
#define CNAVEXLOGDEVWPNAVIGATION_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevWPNavigationClient {
public:
    CNavExLogdevWPNavigationClient();
    virtual ~CNavExLogdevWPNavigationClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevWPNavigation {
public:
    CNavExLogdevWPNavigation(int instance);
    virtual ~CNavExLogdevWPNavigation();
    void requestWP_TrackpointDataGet(int start, int count, int fields, const CNavWritable &filter) __asm__("FUN_08e2755c");
    void requestWP_AddTrack(int position, int count, const CNavWaypointList &track) __asm__("FUN_08e27814");
    int responseWP_TrackpointDataGet(int &state, CNavWaypointList &list) __asm__("FUN_08e279a4");
    int responseWP_WaypointInfo(CHBString &name, CNavWaypointDescription &description) __asm__("FUN_08e27e38");
    void requestWP_TrackpointDataClean(int start, int count, int fields, const CNavWritable &filter) __asm__("FUN_08e27730");
    void requestWP_TrackpointNavigationDataGet(int start, int count, int fields, int sorting, const CNavWritable &filter) __asm__("FUN_08e27640");
    void requestWP_AddWaypoint(int position, const CNavWritable &waypoint) __asm__("FUN_08e278e4");
    int responseWP_TrackpointNavigationDataGet(int &state, CNavWaypointList &list) __asm__("FUN_08e27b9c");
    int responseWP_TrackpointGuidanceDataGet(int &state, CNavWaypointList &list) __asm__("FUN_08e27c5c");

private:
    CNavExLogdevWPNavigationClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
