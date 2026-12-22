/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapViewCtrl.h"

class CGMapPosInfoParams {
public:
    void setPosition(const CGMapPoint &position) { m_position = position; }
    void setTime(const long long &time) { m_time = time; }
    void setDistance(const int &distance) { m_distance = distance; }
    void setState(const int &state) { m_state = state; }

private:
    int m_reserved[5];
    CGMapPoint m_position;
    long long m_time;
    int m_reservedDistance[6];
    int m_distance;
    int m_state;
};

struct CGMapPosInfoRequest {
    char m_header[52];
    int m_requestId;
    CGMapPosInfoParams m_params;
};

class CGMapPosInfoProxy {
public:
    int requestDistance(const char *client, const CGMapPoint &position, const long long time) __asm__("FUN_08d22414");
    void reportDistance(const int distance, const int state) __asm__("FUN_08d224c0");

private:
    CGMapPosInfoRequest *newRequest(int id) __asm__("FUN_08d2238c");
    void post(CGMapPosInfoRequest *request) __asm__("FUN_08093164");
    void track(unsigned id, int requestId, const char *client) __asm__("FUN_08094130");

    char m_reserved[16];
    int m_requestId;
};

int CGMapPosInfoProxy::requestDistance(const char *client, const CGMapPoint &position, const long long time)
{
    track(0x80000000, ++m_requestId, client);
    CGMapPosInfoRequest *request = newRequest(2);
    CGMapPosInfoParams &params = request->m_params;
    params.setPosition(position);
    params.setTime(time);
    request->m_requestId = m_requestId;
    post(request);
    return m_requestId;
}

void CGMapPosInfoProxy::reportDistance(const int distance, const int state)
{
    CGMapPosInfoRequest *request = newRequest(4);
    CGMapPosInfoParams &params = request->m_params;
    params.setDistance(distance);
    params.setState(state);
    post(request);
}
