/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel calcWayTrace __asm__("d_09b9e7b4");
extern const char s_noPosition[] __asm__("s_09424498");
extern const char s_noBlockedVector[] __asm__("s_094244bc");
extern const char s_noVector[] __asm__("s_094244fc");

class CRouteManeuver;

class CRouteFlags {
public:
    int isSet(int flag) __asm__("FUN_08202600");

private:
    int m_values[4];
};

struct CRouteResult {
    int m_values[1458];
    CRouteFlags m_flags;
};

class CRouteTarget {
public:
    void update(CRouteManeuver *maneuver, int way, int event) __asm__("FUN_082220a8");
    CRouteFlags *getRequest() __asm__("FUN_0822e11c");
    CRouteResult *getResult() __asm__("FUN_0821bf9e");
};

class ICalcResultReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int send(CRouteResult *result);

    void reset() __asm__("FUN_08222e10");
};

class CVectorInfo {
public:
    int getState() __asm__("FUN_08212c1c");
};

class CMRDCalcWay {
public:
    bool sendResults(ICalcResultReceiver *receiver, int way, CVectorInfo *vectors, int isAvailable)
        __asm__("FUN_0822e2c0");

private:
    int m_values[2];
    int m_state;
    CRouteManeuver *m_maneuver;
    CRouteTarget *m_target;
};

bool CMRDCalcWay::sendResults(ICalcResultReceiver *receiver, int way, CVectorInfo *vectors, int isAvailable)
{
    if (isAvailable) {
        m_target->update(m_maneuver, way, (int)vectors);
        if (m_target->getRequest()->isSet(135) &&
            (m_target->getResult()->m_flags.isSet(135) || m_target->getResult()->m_flags.isSet(143))) {
            if (receiver->send(m_target->getResult()) == -1)
                m_state = 3;
        } else {
            navTrace(calcWayTrace, s_noPosition);
        }
    } else {
        receiver->reset();
        if (vectors->getState() == 2) {
            navTrace(calcWayTrace, s_noBlockedVector);
            m_state = 1;
        } else {
            navTrace(calcWayTrace, s_noVector);
            m_state = 2;
        }
    }
    return m_state == 0;
}
