#ifndef CGNAVMAPAPPSTUB_H
#define CGNAVMAPAPPSTUB_H

#pragma interface

#include "CHBStub.h"

struct SNavMapPoint {
    int m_longitude;
    int m_latitude;
};

class CNavMapCorner {
public:
    CNavMapCorner &operator=(const CNavMapCorner &other) __asm__("FUN_0834498c");

private:
    int m_data[8];
};

struct CSGMapAppPayload {
    char m_state[640];
    CNavMapCorner m_topLeft;
    CNavMapCorner m_bottomRight;
    char m_settings[200];
    SNavMapPoint m_point;
    float m_scale;
};

class CSGMapAppResponse : public CHBStubMessage {
public:
    CSGMapAppResponse(const CHBProcess &receiver, int type, unsigned id);

    CSGMapAppPayload m_payload;
};

class CGNavMapAppStub : public CHBStub {
public:
    enum { MapArea = 0x80000000, MapPosition = 0x80000004 };

    void sendMapArea(const CNavMapCorner &topLeft, const CNavMapCorner &bottomRight) __asm__("FUN_08166664");
    void sendMapPosition(const SNavMapPoint &point, const float &scale) __asm__("FUN_0816651c");
};

#endif
