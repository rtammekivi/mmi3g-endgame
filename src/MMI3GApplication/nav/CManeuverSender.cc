/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel maneuverTrace __asm__("d_09b9e814");
extern const char s_noPrevious[] __asm__("s_09422ef8");
extern const char s_noCurrent[] __asm__("s_09422f24");

class CManeuver {
public:
    int isValid() __asm__("FUN_082229b0");
    int getRoad() __asm__("FUN_0821e95c");
    void setPreviousRoad(int road) __asm__("FUN_0821f4d4");
    void setValid(int isValid) __asm__("FUN_0821bf68");
    void setFollowing(int hasFollowing) __asm__("FUN_0821bf8c");
    void append(CManeuver *next) __asm__("FUN_08224050");
    void clearLinks() __asm__("FUN_082226e0");
};

struct CGuidanceResult;

class CGuidanceData {
public:
    void updateSegment(CManeuver *maneuver, int way, int event) __asm__("FUN_082220a8");
    CGuidanceResult *getResult() __asm__("FUN_0821bf9e");
};

class IGuidanceReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int send(CGuidanceResult *result);
};

struct CManeuverRequest {
    int m_values[1040];
    int m_event;
};

class CManeuverSender {
public:
    void sendTurns(const CManeuverRequest *request, IGuidanceReceiver *receiver, int way, CManeuver *next)
        __asm__("FUN_0822430c");
    int send(IGuidanceReceiver *receiver, int way, int event, int isPrevious) __asm__("FUN_082241e8");
    CManeuver *getCurrent() __asm__("FUN_082240b4");
    CManeuver *getFollowing() __asm__("FUN_082240cc");

private:
    int m_values[2020];
    short m_sentCount;
    int m_state;
    int m_skipCount;
    int m_maximum;
    CGuidanceData m_data;
};

int CManeuverSender::send(IGuidanceReceiver *receiver, int way, int event, int isPrevious)
{
    if (m_skipCount > 0) {
        m_skipCount--;
        return 1;
    }
    if (isPrevious) {
        if (getFollowing()->isValid()) {
            m_data.updateSegment(getFollowing(), way, event);
        } else {
            navTrace(maneuverTrace, s_noPrevious);
            return 0;
        }
    } else {
        if (getCurrent()->isValid()) {
            m_data.updateSegment(getCurrent(), way, event);
        } else {
            navTrace(maneuverTrace, s_noCurrent);
            return 0;
        }
    }
    switch (receiver->send(m_data.getResult())) {
    case -1:
        m_state = 3;
        break;
    case 0:
        m_sentCount++;
        if (m_sentCount >= m_maximum)
            m_state = 1;
        break;
    }
    return 1;
}

void CManeuverSender::sendTurns(const CManeuverRequest *request, IGuidanceReceiver *receiver, int way, CManeuver *next)
{
    if (getFollowing()->isValid()) {
        if (getCurrent()->isValid()) {
            getFollowing()->setPreviousRoad(getCurrent()->getRoad());
            getFollowing()->setValid(0);
            getFollowing()->setFollowing(1);
        } else {
            getFollowing()->setValid(1);
            getFollowing()->setFollowing(0);
        }
        send(receiver, way, request->m_event, 1);
        getFollowing()->clearLinks();
    }
    if (getCurrent()->isValid()) {
        getCurrent()->append(next);
        getCurrent()->setValid(1);
        getCurrent()->setFollowing(0);
        if (m_maximum > m_sentCount)
            send(receiver, way, request->m_event, 0);
        getCurrent()->clearLinks();
    }
}
