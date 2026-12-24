/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CTourTimeC1Ev=0x08213d3c __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CNavTrace.h"

extern const CNavTraceChannel tourTrace __asm__("d_09b0dac8");
extern const CNavTraceChannel tourWarningTrace __asm__("d_09b0dad8");
extern const CNavTraceChannel tourErrorTrace __asm__("d_09b0dae8");
extern const char s_initIteration[] __asm__("s_0942424c");
extern const char s_noPoints[] __asm__("s_09424284");
extern const char s_displayInfo[] __asm__("s_09424330");
extern const char s_calculationFailed[] __asm__("s_0942436c");
extern const char s_noTour[] __asm__("s_094243b4");
extern const char s_iterateStarted[] __asm__("s_094242c0");
extern const char s_iterateFinished[] __asm__("s_094242f4");

struct CTourTime {
    CTourTime();

    int m_values[7];
};

class CWayId {
public:
    void set(int way, int segment) __asm__("FUN_0820838c");
    void clear() __asm__("FUN_08208248");

private:
    int m_values[3];
};

struct CTourPoint {
    int m_way;
    int m_segment;
};

class CGtmTourAccess {
public:
    virtual int isAvailable();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual unsigned int getPoints(int tour, CTourPoint **points);
};

CGtmTourAccess *getTourAccess() __asm__("FUN_08230edc");

class ICalcResultReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int send(void *result);
};

class CTourManeuver {
public:
    virtual void v0();
    virtual void v1();
    virtual void setTime(const CTourTime &time);

    void setValid(int isValid) __asm__("FUN_0821bf68");
    void setFollowing(int hasFollowing) __asm__("FUN_0821bf8c");
    void setLength(int length) __asm__("FUN_0821bf7a");
    void init(char type, int distance, const CWayId &previous, const CWayId &next, const CWayId &current, int lane,
              int hasStarted) __asm__("FUN_08222ac0");
};

class CTourTarget {
public:
    void setPositions(const int *positions, const int &offset) __asm__("FUN_08222240");
    void setManeuver(CTourManeuver *maneuver) __asm__("FUN_082221b0");
    void *getResult() __asm__("FUN_0821bf9e");
};

struct CTourInput {
    int m_header[1046];
    int m_firstPoint;
    int m_positions[18];
    int m_tour;
};

class CMRDCalcGuidedTour {
public:
    int calculateMapRouteDisplayInfo(CTourInput *input, ICalcResultReceiver *receiver) __asm__("FUN_0822e020");
    int hasFailed(int state) __asm__("FUN_0822dc18");
    void iterateThroughPoints(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access) __asm__("FUN_0822df44");
    void readPoints(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access) __asm__("FUN_0822ddf8");
    void calculatePoint(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access) __asm__("FUN_0822dd14");

private:
    int m_values[2];
    int m_state;
    CTourManeuver *m_maneuver;
    CTourTarget *m_target;
    CWayId m_previous;
    CWayId m_current;
    CWayId m_next;
    CTourPoint *m_points;
    unsigned int m_pointCount;
    unsigned int m_index;
    int m_distance;
    int m_isLast;
};

void CMRDCalcGuidedTour::iterateThroughPoints(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access)
{
    navTrace(tourTrace, s_iterateStarted);
    readPoints(input, receiver, access);
    while (!m_state) {
        m_index++;
        m_previous = m_current;
        m_current = m_next;
        if (m_index < m_pointCount) {
            m_next.set(m_points[m_index].m_way, m_points[m_index].m_segment);
        } else {
            m_isLast = 1;
            m_next.clear();
        }
        calculatePoint(input, receiver, access);
    }
    navTrace(tourTrace, s_iterateFinished, m_index, m_pointCount);
}

void CMRDCalcGuidedTour::calculatePoint(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access)
{
    m_maneuver->setTime(CTourTime());
    if (m_isLast) {
        m_maneuver->setValid(1);
        m_maneuver->setFollowing(0);
        m_state = 1;
    }
    m_maneuver->setFollowing(m_isLast ^ 1);
    m_maneuver->setLength(m_distance);
    m_maneuver->setValid(m_isLast);
    m_maneuver->init(5, m_index + input->m_firstPoint - 1, m_current, m_next, m_previous, 0, 0);
    m_target->setManeuver(m_maneuver);
    m_distance = 0;
    if (receiver->send(m_target->getResult()) == -1)
        m_state = 3;
}

void CMRDCalcGuidedTour::readPoints(CTourInput *input, ICalcResultReceiver *receiver, CGtmTourAccess *access)
{
    m_pointCount = access->getPoints(input->m_tour, &m_points);
    if (m_pointCount) {
        if (!input->m_firstPoint) {
            m_index++;
            m_distance = 1;
            m_current.set(m_points[0].m_way, m_points[0].m_segment);
            if (m_pointCount > 1) {
                m_next.set(m_points[1].m_way, m_points[1].m_segment);
            } else {
                m_next = m_current;
                m_isLast = 1;
            }
        } else {
            m_index = input->m_firstPoint;
            if (m_index < m_pointCount) {
                m_previous.clear();
                m_current.clear();
                m_next.clear();
                if (m_index)
                    m_current.set(m_points[m_index].m_way, m_points[m_index].m_segment);
                if (m_index < m_pointCount - 1)
                    m_next.set(m_points[m_index + 1].m_way, m_points[m_index + 1].m_segment);
                else
                    m_isLast = 1;
            }
        }
        navTrace(tourTrace, s_initIteration, m_index, m_pointCount);
        calculatePoint(input, receiver, access);
    } else {
        navTrace(tourWarningTrace, s_noPoints);
    }
}

int CMRDCalcGuidedTour::calculateMapRouteDisplayInfo(CTourInput *input, ICalcResultReceiver *const receiver)
{
    navTrace(tourTrace, s_displayInfo);
    int isCalculated = 0;
    if (getTourAccess()->isAvailable()) {
        m_target->setPositions(input->m_positions, 0);
        m_state = 0;
        m_maneuver->setTime(CTourTime());
        iterateThroughPoints(input, receiver, getTourAccess());
        if (hasFailed(m_state))
            navTrace(tourErrorTrace, s_calculationFailed);
        else
            isCalculated = 1;
    } else {
        navTrace(tourErrorTrace, s_noTour, input->m_tour);
    }
    return isCalculated;
}
