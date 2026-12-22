/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CWayStreamIteratorC1Eii=0x0822ab78 _ZN18CWayStreamIteratorD1Ev=0x0822a778 */
#include "CNavTrace.h"

extern const CNavTraceChannel calcWayTrace __asm__("d_09b9e7b4");
extern const CNavTraceChannel calculationTrace __asm__("d_09b9e7a4");

extern const char s_prepareFailed[] __asm__("s_094245f4");
extern const char s_emptyResult[] __asm__("s_09424630");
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
    void clear() __asm__("FUN_08222e2c");
    void finish() __asm__("FUN_08222d94");
    void restart() __asm__("FUN_08222d76");
};

class CVectorInfo {
public:
    int getState() __asm__("FUN_08212c1c");
};

class CWayStreamIterator {
public:
    CWayStreamIterator(int way, int mode);
    ~CWayStreamIterator();
    CWayStreamIterator &operator++() __asm__("FUN_0822ac30");
    CWayStreamIterator &operator--() __asm__("FUN_0822ad98");
    void seekTo(int index) __asm__("FUN_0822aa54");

private:
    int m_values[1620];
};

struct CWayRange {
    int m_values[247];
};

struct CWayRequest {
    int m_values[1040];
    int m_way;
    int m_values2[4];
    int m_first;
    int m_offset;
    int m_values3[14];
    int m_isContinuous;
};

class CMRDCalcWay {
public:
    bool calculateMapRouteDisplayInfo(const CWayRequest *request, ICalcResultReceiver *receiver)
        __asm__("FUN_0822e670");
    int prepareCalculation(const CWayRequest *request, CWayStreamIterator *iterator, CWayRange *range)
        __asm__("FUN_0822e1cc");
    void calculate(const CWayRequest *request, ICalcResultReceiver *receiver, CWayStreamIterator *iterator,
                   CWayRange *range) __asm__("FUN_0822e404");
    bool sendResults(ICalcResultReceiver *receiver, int way, CVectorInfo *vectors, int isAvailable)
        __asm__("FUN_0822e2c0");

private:
    int m_values[2];
    int m_state;
    CRouteManeuver *m_maneuver;
    CRouteTarget *m_target;
    int m_wayCount;
    int m_first;
    int m_isForward;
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

bool CMRDCalcWay::calculateMapRouteDisplayInfo(const CWayRequest *request, ICalcResultReceiver *receiver)
{
    CWayStreamIterator iterator(request->m_way, 0);
    CWayRange range;
    if (!prepareCalculation(request, &iterator, &range)) {
        navTrace(calculationTrace, s_prepareFailed);
        return false;
    }
    int index = m_isForward ? m_wayCount - request->m_offset : request->m_offset;
    if (m_wayCount < request->m_offset) {
        receiver->clear();
        m_state = 1;
        navTrace(calculationTrace, s_emptyResult);
    } else {
        iterator.seekTo(index);
        m_first = request->m_first;
        if (request->m_isContinuous) {
            do {
                calculate(request, receiver, &iterator, &range);
                if (m_state == 3) {
                    receiver->finish();
                    receiver->restart();
                    if (m_isForward)
                        ++iterator;
                    else
                        --iterator;
                    m_state = 0;
                }
            } while (!m_state);
        } else {
            calculate(request, receiver, &iterator, &range);
        }
    }
    return m_state == 1 || m_state == 3;
}
