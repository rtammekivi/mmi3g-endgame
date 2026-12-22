/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CFindTripSegmentC1Eiii=0x0821289c _ZN16CFindTripSegmentD1Ev=0x082128e0 _ZN25CAssignRouteToTripSegmentC1EP18CRouteCalculateJobi=0x08212acc _ZN25CAssignRouteToTripSegmentD1Ev=0x08212b08 _ZN10CStartInfoC1Eii=0x08ed65d0 */
#pragma interface
#include "CGrmWayNumberPool.h"
#include "CNavCoordinate.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern const char s_newWay[] __asm__("s_0941ce50");
extern const char s_findFailed[] __asm__("s_0941ce98");
extern const char s_assignFailed[] __asm__("s_0941cef8");
extern const char s_noWay[] __asm__("s_0941cf64");
extern const char s_scoutRetry[] __asm__("s_0941cfa0");
extern const char s_scoutError[] __asm__("s_0941cfe4");
extern const char s_tripChanged[] __asm__("s_0941d01c");

class CTripSegment;
class CRouteCalculateJob;

class CTripVisitor {
public:
    virtual ~CTripVisitor();
};

class CFindTripSegment : public CTripVisitor {
public:
    CFindTripSegment(int trip, int id, int segment);
    ~CFindTripSegment();

    int isFound() const __asm__("FUN_08212944");
    CTripSegment *segment() __asm__("FUN_08212934");

private:
    int m_data[5];
};

class CAssignRouteToTripSegment : public CTripVisitor {
public:
    CAssignRouteToTripSegment(CRouteCalculateJob *calculation, int options);
    ~CAssignRouteToTripSegment();

    int isAssigned() const __asm__("FUN_08212bfc");

private:
    int m_data[4];
};

class CTripAcceptor {
public:
    virtual ~CTripAcceptor();
    virtual void accept(CTripVisitor *visitor);
};

class CStartInfo {
public:
    CStartInfo(int number, int type);
    int id() const __asm__("FUN_08ed6644");

private:
    int m_data[4];
};

struct SScoutResult {
    int isFinished() const __asm__("FUN_0820a0b2");
    int isFailed() const __asm__("FUN_0820a0c2");

    int m_way;
    int m_4;
    int m_reason;
    int m_error;
};

class CScoutParameter {
public:
    SScoutResult *result() __asm__("FUN_0820a0f4");
    int trip() const __asm__("FUN_0821d6d4");
    int segment() const __asm__("FUN_0821d6e8");
    int id() const __asm__("FUN_0821d6fc");
    void discard() __asm__("FUN_0821dcd0");

private:
    int m_data[61];
};

class CScout {
public:
    virtual void initialize();
    virtual void shutdown();
    virtual void start(int data, SScoutResult *result, int option);
    virtual void cancel(int id);
};

CScout *currentScout() __asm__("FUN_0821ddf4");
int resultId(SScoutResult *result) __asm__("FUN_081fd2e0");
int *wayHandle(int number) __asm__("FUN_08ecfe04");
int startWay(int *way, int option, int id) __asm__("FUN_08ecbf70");
int wayOfSegment(CTripSegment *segment) __asm__("FUN_08214880");
int locateWay(int way, const CNavCoordinate *start, const CNavCoordinate *destination, int *offset, int *segment)
    __asm__("FUN_08228fb8");
CGrmWayNumberPool *wayNumberPool() __asm__("FUN_082015b8");
int tripDefinitionNumber(int trip) __asm__("FUN_08ed1120");
void reportResult(CTripAcceptor *target, CTripVisitor *visitor, int options, CRouteCalculateJob *calculation)
    __asm__("FUN_08218810");

class CRouteCalculateJob {
public:
    enum { eFailed, eInitialized, eRunning, eRetry };

    void check() __asm__("FUN_0820a5e4");

private:
    int type() const __asm__("FUN_0820a222");
    int wayNumber() const __asm__("FUN_0820a238");
    int isNoWay(int error) const __asm__("FUN_0820a254");
    int isRetryPossible(int error) const __asm__("FUN_0820a268");
    int isDatabaseChanged() const __asm__("FUN_0820a290");
    void setState(int state) __asm__("FUN_0820a348");
    void finish() __asm__("FUN_0820a3a0");
    void startCalculation() __asm__("FUN_0820a490");
    void startNext() __asm__("FUN_0820a5ac");

    int m_0[2];
    CScoutParameter m_parameter;
    int m_252;
    int m_state;
    int m_last;
    int m_current;
    int m_tripDefinition;
    CNavCoordinate m_start;
    CNavCoordinate m_destination;
    unsigned short m_id;
    int m_segment;
    int m_deviation;
    CTripAcceptor *m_target;
    CTripVisitor *m_visitor;
    int m_options;
    int m_retry;
    int m_failed;
    int m_databaseVersion;
    int m_cancelled;
};

void CRouteCalculateJob::check()
{
    switch (m_state) {
    case eInitialized:
        if (m_cancelled)
            finish();
        break;
    case eRunning:
        if (m_parameter.result()->isFinished()) {
            if (!m_parameter.result()->isFailed()) {
                int number = m_parameter.result()->m_way;
                navTrace(grmTrace, s_newWay, m_parameter.trip(), m_parameter.segment(), m_parameter.id());
                int *way = wayHandle(number);
                if (way) {
                    CStartInfo start(number, type());
                    startWay(way, 0, start.id());
                }
                CAssignRouteToTripSegment assign(this, m_options);
                m_target->accept(&assign);
                if (assign.isAssigned()) {
                    CFindTripSegment find(m_parameter.trip(), m_parameter.id(), m_parameter.segment());
                    m_target->accept(&find);
                    if (find.isFound()) {
                        CTripSegment *segment = find.segment();
                        if (segment) {
                            int offset;
                            locateWay(wayOfSegment(segment), &m_start, &m_destination, &offset, &m_segment);
                        }
                    } else {
                        navTrace(grmWarningTrace, s_findFailed, m_parameter.trip(), m_parameter.segment(),
                                 m_parameter.id());
                    }
                } else {
                    navTrace(grmWarningTrace, s_assignFailed, m_parameter.trip(), m_parameter.segment(),
                             m_parameter.id());
                }
                if (m_options == 1)
                    wayNumberPool()->release(wayNumber());
                m_parameter.discard();
                startNext();
            } else if (isNoWay(m_parameter.result()->m_error)) {
                navTrace(grmTrace, s_noWay, m_parameter.trip(), m_parameter.segment());
                m_failed = 1;
                reportResult(m_target, m_visitor, m_options, this);
                finish();
            } else if (isRetryPossible(m_parameter.result()->m_error)) {
                navTrace(grmWarningTrace, s_scoutRetry, m_parameter.result()->m_reason);
                if (m_parameter.result()->m_error == 48)
                    m_databaseVersion = -1;
                setState(eRetry);
            } else {
                navTrace(grmWarningTrace, s_scoutError);
                finish();
            }
        } else if (tripDefinitionNumber((unsigned char)m_id - 1) != m_tripDefinition) {
            m_cancelled = 1;
            navTrace(grmTrace, s_tripChanged);
            currentScout()->cancel(resultId(m_parameter.result()));
        }
        break;
    case eRetry:
        if (m_cancelled)
            finish();
        else if (isDatabaseChanged())
            startCalculation();
        break;
    }
}
