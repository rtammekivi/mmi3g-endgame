#ifndef CNAVEXLOGDEVMAPROUTEDISPLAY_H
#define CNAVEXLOGDEVMAPROUTEDISPLAY_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevMapRouteDisplayClient {
public:
    CNavExLogdevMapRouteDisplayClient();
    virtual ~CNavExLogdevMapRouteDisplayClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevMapRouteDisplay {
public:
    CNavExLogdevMapRouteDisplay(int instance);
    virtual ~CNavExLogdevMapRouteDisplay();
    void responseMRD_GetSegments(int session, int &state, CNavMapSegments &segments) __asm__("FUN_08e2db08");
    void responseMRD_GetSegments(int session, int &state, CNavDataBuffer &segments) __asm__("FUN_08e2dbc4");
    void responseMRD_SegmentChanged(CNavDataBuffer &segments) __asm__("FUN_08e2dc60");
    int requestMRD_GetSegments(const CNavSegmentId &from, int routeHandle, int count, int mode, const CNavByteList &types, int includeScope, const CNavSegmentId &scope) __asm__("FUN_08e2de88");

private:
    void registerClients() __asm__("FUN_08e2dd08");

    CNavExLogdevMapRouteDisplayClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
