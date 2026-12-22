/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN16CFindTripSegmentC1Eiii=0x0821289c _ZN16CFindTripSegmentD1Ev=0x082128e0 _ZN17CAssignWayToRouteC1Eiiii=0x082129a4 _ZN17CAssignWayToRouteD1Ev=0x082129ec atomic_clr_value=0x08049e6c atomic_set_value=0x0804b36c */
#pragma interface
#include "CGrmDbmJob.h"
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern unsigned systemState __asm__("d_09d11b3c");
extern const char s_initFailed[] __asm__("s_0941d768");
extern const char s_assigned[] __asm__("s_0941d7a0");
extern const char s_notUsed[] __asm__("s_0941d804");
extern const char s_wayInvalid[] __asm__("s_0941d85c");
extern const char s_systemBusy[] __asm__("s_0941d52c");
extern const char s_systemIdle[] __asm__("s_0941d56c");

extern "C" unsigned atomic_clr_value(unsigned *value, unsigned bits);
extern "C" unsigned atomic_set_value(unsigned *value, unsigned bits);

class CTripSegment;
class CWay;

class CTripVisitor {
public:
    virtual ~CTripVisitor();
};

class CFindTripSegment : public CTripVisitor {
public:
    CFindTripSegment(int trip, int segment, int id);
    ~CFindTripSegment();

    CTripSegment *segment() __asm__("FUN_08212934");

private:
    int m_data[5];
};

class CAssignWayToRoute : public CTripVisitor {
public:
    CAssignWayToRoute(int trip, int segment, int id, int way);
    ~CAssignWayToRoute();

    int isAssigned() __asm__("FUN_08212abc");

private:
    int m_data[6];
};

class CTripAcceptor {
public:
    virtual ~CTripAcceptor();
    virtual void accept(CTripVisitor *visitor);
};

struct SDestinationNumber {
    int m_number;
    int m_4[3];
};

struct SDestinationList {
    void clear() __asm__("FUN_08ecb414");
    void append(int number) __asm__("FUN_08ecb4a0");

    int m_data[15];
};

int wayOfSegment(CTripSegment *segment) __asm__("FUN_08214880");
int corridorOfWay(int way) __asm__("FUN_082289e4");
int destinationOfSegment(CTripSegment *segment, SDestinationNumber *number) __asm__("FUN_08212d14");
CGrmWayNumberPool *wayNumberPool() __asm__("FUN_082015b8");
int wayHandle(int number) __asm__("FUN_08ecfe04");
int wayState(int handle) __asm__("FUN_08ecc760");

typedef void (*JobCallback)(int status, int error, void *job);

int startCorridorSearch(int corridor, SDestinationList *destinations, int way, JobCallback callback, void *job)
    __asm__("FUN_08ebd1bc");
int startFullScout(SDestinationList *destinations, JobCallback callback, void *job) __asm__("FUN_08ebd2c0");
int stopScout() __asm__("FUN_08ebca54");

class CGrmDbmJobCorridor : public CGrmDbmJob {
public:
    int initJob() __asm__("FUN_0820c0ec");
    void startJob() __asm__("FUN_0820c04c");
    void finishJob() __asm__("FUN_0820c22c");

private:
    void setReady(int ready) __asm__("FUN_0820c760");

    CTripAcceptor *m_trip;
    int m_corridor;
    int m_wayHandle;
    int m_way;
    int m_id;
    int m_tripNumber;
    int m_segment;
    SDestinationList m_destinations;
};

void CGrmDbmJobCorridor::startJob()
{
    setJobType(0);
    int status = startCorridorSearch(m_corridor, &m_destinations, m_wayHandle, jobCallback, this);
    if (status == Pending)
        setJobReturnStatus(2, -1);
    else if (status < 0)
        setJobReturnStatus(5, -1);
}

int CGrmDbmJobCorridor::initJob()
{
    int initialized = 0;
    CFindTripSegment finder(m_tripNumber, m_segment, m_id);
    m_trip->accept(&finder);
    CTripSegment *segment = finder.segment();
    if (segment) {
        m_corridor = corridorOfWay(wayOfSegment(segment));
        if (m_corridor) {
            m_way = wayNumberPool()->acquire();
            if (m_way != -1) {
                m_wayHandle = wayHandle(m_way);
                if (m_wayHandle)
                    initialized = 1;
            }
        }
        m_destinations.clear();
        SDestinationNumber destination;
        if (destinationOfSegment(segment, &destination))
            m_destinations.append(destination.m_number);
    }
    if (!initialized) {
        setReady(0);
        navTrace(grmErrorTrace, s_initFailed, m_tripNumber, m_id, m_segment);
    }
    return initialized;
}

void CGrmDbmJobCorridor::finishJob()
{
    CAssignWayToRoute assigner(m_tripNumber, m_segment, m_id, m_way);
    int state = wayState(wayHandle(m_way));
    if (state == 1) {
        m_trip->accept(&assigner);
        if (assigner.isAssigned()) {
            navTrace(grmTrace, s_assigned, m_way, m_tripNumber, m_id, m_segment);
            m_way = -1;
        } else {
            navTrace(grmErrorTrace, s_notUsed, m_way, m_tripNumber, m_id, m_segment);
        }
    } else {
        navTrace(grmErrorTrace, s_wayInvalid, m_way, state);
    }
}

static inline short isBitSet(unsigned *state, unsigned bit)
{
    return (atomic_set_value(state, 0) & bit) != 0;
}

static inline int clearBit(unsigned *state, unsigned bit, unsigned minimum)
{
    return atomic_clr_value(state, bit) >= minimum;
}

class CGrmFullScout : public CGrmDbmJob {
public:
    void startJob() __asm__("FUN_0820b8a4");
    void finalCleanUp() __asm__("FUN_0820b97c");

private:
    SDestinationList m_destinations;
    int m_96[11];
    int m_systemBusy;
};

void CGrmFullScout::startJob()
{
    stopScout();
    int cleared = clearBit(&systemState, 128, 0);
    m_systemBusy = cleared;
    navTrace(grmTrace, s_systemBusy);
    setJobType(2);
    int status = startFullScout(&m_destinations, jobCallback, this);
    if (status == Pending)
        setJobReturnStatus(2, -1);
    else if (status < 0)
        setJobReturnStatus(5, -1);
}


void CGrmFullScout::finalCleanUp()
{
    if (m_systemBusy) {
        if (!isBitSet(&systemState, 32)) {
            atomic_set_value(&systemState, 128);
            navTrace(grmTrace, s_systemIdle);
        }
    }
    m_systemBusy = 0;
}
