/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-follow-jumps */
/* asmtree-syms: _ZN20CMemCalcRoutePointerC1EP23CGrmPrepareMemCalcRoute=0x081fd4a0 _ZN20CMemCalcRoutePointerC1ERS_=0x081ffe50 _ZN20CMemCalcRoutePointerD1Ev=0x081fd4b0 _ZN14CNavCoordinateC1Ev=0x0820827c */
#pragma interface
#include "CGrmCommunication.h"
#include "CGrmRouteCalculate.h"
#include "CMemCalcRoutePointer.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern char grmWarningTrace[] __asm__("d_09b0dae8");
extern void *engineTiming __asm__("d_09874e68");
extern const char s_start[] __asm__("s_09419d78");
extern const char s_cancelAll[] __asm__("s_09419da4");
extern const char s_cancel[] __asm__("s_09419dec");
extern const char s_inProgress[] __asm__("s_09419e30");
extern const char s_nothingToCancel[] __asm__("s_09419e88");
extern const char s_end[] __asm__("s_09419ee4");
extern const char s_calculate[] __asm__("s_09419f0c");
extern const char s_guidedRoute[] __asm__("s_09419f54");
extern const char s_acquireFailed[] __asm__("s_09419fb4");
extern const char s_dbmJobFailed[] __asm__("s_09419fec");
extern const char s_scoutJobFailed[] __asm__("s_0941a028");
extern const char s_corridorJobFailed[] __asm__("s_0941a064");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
int tripDefinitionNumber(int trip) __asm__("FUN_08ed1120");
int tripSegmentCount(int trip) __asm__("FUN_08ed1098");
int currentTrip() __asm__("FUN_08ed0fb8");
int routeId(const CGrmRouteCalculate *calculation) __asm__("FUN_0820aaf4");

class CCalculateOptions {
public:
    enum { eAllSegments = 0x4000, eCorridor = 0x8000 };

    int value() const __asm__("FUN_081fd6a8");
    int isSet(int option) const __asm__("FUN_081fd6ba");

private:
    unsigned short m_options;
};

class CGrmDbmJobDestList {
public:
    int setTrip(int trip, int changeCount, int first, int last) __asm__("FUN_0820ba40");
};

class CGrmDbmJobCorridorBase {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual int prepare(int trip, int changeCount, int first);
};

class CGrmPrepareMemCalcRoute {
public:
    void cancel() __asm__("FUN_0820aea0");
    void start() __asm__("FUN_0820afc4");
    void setPrevious(CMemCalcRoutePointer previous) __asm__("FUN_0820b074");

    int m_0;
    CGrmDbmJobDestList *m_dbmJob;
    CGrmRouteCalculate *m_scoutJob;
    CGrmDbmJobCorridorBase *m_corridorJob;
};

class CRouteManager {
public:
    int getRouteCalculate(int orderNumber, int orderType, const SGrmSender &sender, unsigned short route,
                          const CCalculateOptions &options) __asm__("FUN_08200038");

private:
    int m_0[37799];
    CGrmCommunication *m_communication;
    int m_151200[410];
    CMemCalcRouteFactory m_factory;
    CMemCalcRoutePointer m_calculation;
};

int CRouteManager::getRouteCalculate(int orderNumber, int, const SGrmSender &sender, unsigned short route,
                                     const CCalculateOptions &options)
{
    traceTiming(engineTiming, s_start);
    CMemCalcRoutePointer previous;
    if (!m_calculation.isEmpty()) {
        int id = routeId(m_calculation.get()->m_scoutJob);
        if (route == 0) {
            navTrace(grmTrace, s_cancelAll, id);
            m_calculation.get()->cancel();
            m_communication->sendDeviationSegments(orderNumber, sender, id);
            return 1;
        }
        if (id == route) {
            navTrace(grmTrace, s_cancel, route);
            m_calculation.get()->cancel();
            previous = m_calculation;
        } else {
            previous = m_calculation;
            navTrace(grmErrorTrace, s_inProgress, id);
        }
    } else if (route == 0) {
        navTrace(grmTrace, s_nothingToCancel);
        traceTiming(engineTiming, s_end);
        m_communication->sendDeviationSegments(orderNumber, sender, 0);
        return 1;
    }
    navTrace(grmTrace, s_calculate, route, options.value());
    int trip = (unsigned char)(route - 1);
    int changeCount = tripDefinitionNumber(trip);
    int count = tripSegmentCount(trip);
    int last = 0;
    if (!options.isSet(CCalculateOptions::eAllSegments))
        last = (unsigned char)(count - 1);
    int isCorridor = options.isSet(CCalculateOptions::eCorridor);
    int isGuided = m_communication->isRGActive(0);
    if (isGuided && currentTrip() == trip) {
        navTrace(grmErrorTrace, s_guidedRoute);
        traceTiming(engineTiming, s_end);
        return 0;
    }
    m_calculation = m_factory.create(isGuided, isCorridor, 0);
    int isEmpty = m_calculation.isEmpty();
    if (isEmpty) {
        m_calculation = previous;
        navTrace(grmWarningTrace, s_acquireFailed);
        traceTiming(engineTiming, s_end);
        return 0;
    }
    int isStarted = 1;
    if (!m_calculation.get()->m_dbmJob->setTrip(trip, changeCount, 0, last)) {
        navTrace(grmWarningTrace, s_dbmJobFailed);
        isStarted = 0;
    } else if (m_calculation.get()->m_scoutJob->initialize((CTripVisitor *)4, 2, route, 4, 0, last, isEmpty, CNavCoordinate(),
                                                           CNavCoordinate()) != 1) {
        navTrace(grmWarningTrace, s_scoutJobFailed);
        isStarted = 0;
    } else if (!m_calculation.get()->m_corridorJob->prepare(trip, changeCount, 0)) {
        navTrace(grmWarningTrace, s_corridorJobFailed);
        isStarted = 0;
    }
    if (!isStarted) {
        m_calculation.reset(0);
        if (!previous.isEmpty())
            m_calculation = previous;
    } else {
        m_calculation.get()->setPrevious(previous);
        m_calculation.get()->start();
        if (isStarted)
            m_communication->sendDeviationSegments(orderNumber, sender, route);
    }
    traceTiming(engineTiming, s_end);
    return isStarted;
}
