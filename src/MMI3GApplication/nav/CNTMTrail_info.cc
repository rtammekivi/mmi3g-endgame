/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CTrailInfoC1Ev=0x0822a308 */
#include "CNTMTrail.h"

class CTrailInfo {
public:
    CTrailInfo();

    int m_0[227];
    int m_wayPointCount;
    unsigned short m_id;
    int m_isTrail;
};

CTrailInfo trailInfo(CNTMTrail &trail) __asm__("FUN_0820d23c");

CTrailInfo trailInfo(CNTMTrail &trail)
{
    CTrailInfo info;
    info.m_id = trail.m_id;
    info.m_wayPointCount = trail.wayPointCount();
    info.m_isTrail = 1;
    return info;
}

class CGrmMostMsg {
public:
    void sendError() __asm__("FUN_08207370");
    void send() __asm__("FUN_08207488");
};

class CVicinityOrder {
public:
    void reply() __asm__("FUN_0820d75c");

private:
    int isSuccessful() const __asm__("FUN_081fd5b4");
    void finish() __asm__("FUN_0820d918");

    int m_0[6];
    CGrmMostMsg m_message;
};

void CVicinityOrder::reply()
{
    if (isSuccessful())
        m_message.send();
    else
        m_message.sendError();
    finish();
}
