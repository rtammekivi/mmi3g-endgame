#ifndef CNAVEXLOGDEVPOSITIONING_H
#define CNAVEXLOGDEVPOSITIONING_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevPositioningClient {
public:
    CNavExLogdevPositioningClient();
    virtual ~CNavExLogdevPositioningClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevPositioning {
public:
    CNavExLogdevPositioning(int instance);
    virtual ~CNavExLogdevPositioning();
    void setPos_Position(const CNavPosition &position) __asm__("FUN_08e2d2d4");
    int responsePos_PositionInfo(CNavPositionInfo &position) __asm__("FUN_08e2d4dc");
    int responsePos_Position(CNavPosition &position) __asm__("FUN_08e2d60c");
    int responsePos_VicinityDescription(CNavLocationCriteria &country, CNavLocationCriteria &city, CNavLocationCriteria &street) __asm__("FUN_08e2d74c");

private:
    CNavExLogdevPositioningClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
    int m_session;
};

#endif
