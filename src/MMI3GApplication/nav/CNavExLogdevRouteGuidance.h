#ifndef CNAVEXLOGDEVROUTEGUIDANCE_H
#define CNAVEXLOGDEVROUTEGUIDANCE_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevRouteGuidanceClient {
public:
    CNavExLogdevRouteGuidanceClient();
    virtual ~CNavExLogdevRouteGuidanceClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevRouteGuidance {
public:
    CNavExLogdevRouteGuidance(int instance);
    virtual ~CNavExLogdevRouteGuidance();
    int responseRG_SignPostDescription(unsigned short &routeHandle, CNavSignPost &signPost) __asm__("FUN_08e2b620");
    int responseLR_LaneDescription(unsigned char &routeHandle, unsigned char &state, CNavLanes &lanes) __asm__("FUN_08e2b86c");

private:
    void registerClients() __asm__("FUN_08e2b200");

    CNavExLogdevRouteGuidanceClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
