/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN9CWayQueryC1Eiii=0x0821289c _ZN9CWayQueryD1Ev=0x082128e0 _ZN9CRouteJobC1ERS_=0x081ffe50 */
#include "CGrmRouteGuidance.h"
#include "CHRINode.h"
#include "navTrace.h"

class CRouteScoutJob;

class CRouteCalcTask {
public:
    void cancel() __asm__("FUN_0820aea0");

    int m_0[2];
    CRouteScoutJob *m_scout;
};

class CRouteJob {
public:
    CRouteJob(CRouteJob &other);
    ~CRouteJob();
    int isEmpty() const __asm__("FUN_081fd5c8");
    CRouteCalcTask *get() const __asm__("FUN_081fd5dc");

private:
    CRouteCalcTask *m_task;
};

struct SRouteVia {
    char m_0[30];
    char m_name[34];
};

class CTripSegment {
public:
    const void *way() const __asm__("FUN_08214880");
    int distanceToEnd() const __asm__("FUN_08214868");
};

class CWayQuery {
public:
    CWayQuery(int trip, int state, int orderNumber);
    ~CWayQuery();
    CTripSegment *segment() __asm__("FUN_08212934");

private:
    int m_values[6];
};

class CGrmRoutePreparation {
public:
    virtual ~CGrmRoutePreparation();
    virtual void visit(CWayQuery *query);
};

class CRouteParameters {
public:
    int getVia(int id, SRouteVia *via) __asm__("FUN_0820186c");
};

class CGuidanceReporter {
public:
    void start(int timestamp, unsigned options, int way) __asm__("FUN_082084b0");
    void stop(int timestamp) __asm__("FUN_08208570");
};

extern char guidanceTrace[] __asm__("d_09b0dac8");
extern char guidanceErrorTrace[] __asm__("d_09b0dad8");
extern const char s_calculationRunning[] __asm__("s_0941b3e0");
extern const char s_useVia[] __asm__("s_0941b420");
extern const char s_patchWay[] __asm__("s_0941b454");
extern const char s_start[] __asm__("s_0941b490");
extern const char s_stop[] __asm__("s_0941b4f0");

int routeId(const CRouteScoutJob *job) __asm__("FUN_0820aaf4");
int currentTable() __asm__("FUN_08ed0ae4");
CRouteParameters *routeParameters() __asm__("FUN_082015b8");
int addVia(int table, const SRouteVia *via) __asm__("FUN_08ed089c");
int getTripState(int trip) __asm__("FUN_08ed1120");
int isCurrentWay(const void *way) __asm__("FUN_08228d38");
void *routeWay(int number) __asm__("FUN_08ecfe04");
void calculateWay(void *way) __asm__("FUN_08ecc7cc");
int journeyId() __asm__("FUN_08ed611c");
int readOption(int number, int *option) __asm__("FUN_08ecca38");
int readUnblockInfo(int number, SUnblockInfo *info) __asm__("FUN_08ecc958");
int setOption(int number, int option) __asm__("FUN_08ecc9e0");
CGuidanceReporter *guidanceReporter() __asm__("FUN_08208448");

CRouteJob CGrmRouteGuidance::check(CRouteJob job)
{
    int request = eIdle;
    unsigned short timestamp = 0;
    unsigned short routeHandle = 0;
    unsigned char orderNumber;
    unsigned short options = 0;
    orderNumber = 0;
    if (!m_semaphore.enterFailed()) {
        request = m_request;
        timestamp = m_timestamp;
        routeHandle = m_routeHandle;
        orderNumber = m_orderNumber;
        options = m_options;
        m_request = eIdle;
        m_semaphore.leave();
    }
    int isDone = 0;
    if (request == eStartRequested && !job.isEmpty() && routeId(job.get()->m_scout) == routeHandle) {
        navTrace(guidanceErrorTrace, s_calculationRunning, routeHandle);
        job.get()->cancel();
        if (m_semaphore.enter()) {
            if (m_request == eIdle && m_timestamp == timestamp)
                m_request = request;
            m_semaphore.leave();
        }
        isDone = 1;
    }
    if (!isDone) {
        switch (request) {
        case eStartRequested: {
            int way = -1;
            if (isPoint()) {
                int table = currentTable();
                SRouteVia via;
                if (table != -1 && routeParameters()->getVia(m_routeHandle, &via)) {
                    addVia(table, &via);
                    navTrace(guidanceTrace, s_useVia, via.m_name);
                }
            } else {
                int trip = (unsigned char)routeHandle - 1;
                int state = getTripState(trip);
                CWayQuery query(trip, state, orderNumber);
                m_preparation->visit(&query);
                CTripSegment *segment = query.segment();
                if (segment && !isCurrentWay(segment->way())) {
                    way = segment->distanceToEnd();
                    if (way != -1) {
                        calculateWay(routeWay(way));
                        navTrace(guidanceTrace, s_patchWay, way, journeyId());
                    }
                }
                for (int i = 0; i < 16; i++) {
                    int number = i + 4;
                    int option;
                    SUnblockInfo info;
                    if (!readOption(number, &option) && !readUnblockInfo(number, &info) && info.hasTrip()) {
                        if (info.m_trip == trip && info.m_changeCount == state) {
                            if (option)
                                setOption(number, 0);
                            calculateWay(routeWay(number));
                        } else if (option != 1)
                            setOption(number, 1);
                    }
                }
            }
            navTrace(guidanceTrace, s_start, routeHandle, orderNumber, timestamp, options, way);
            guidanceReporter()->start(timestamp, options, way);
            break;
        }
        case eStopRequested:
            navTrace(guidanceTrace, s_stop);
            guidanceReporter()->stop(timestamp);
            break;
        }
    }
    return job;
}
