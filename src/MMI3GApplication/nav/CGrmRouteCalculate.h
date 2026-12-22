#ifndef CGRMROUTECALCULATE_H
#define CGRMROUTECALCULATE_H

#include "CNavCoordinate.h"

#pragma interface

class CGrmWayNumberPool;
class CGrmRouteCalculate;
class CTripVisitor;

struct SScoutResult {
    int isFinished() const __asm__("FUN_0820a0b2");
    int isFailed() const __asm__("FUN_0820a0c2");
    void setFinished() __asm__("FUN_0820a0a0");

    int m_way;
    int m_4;
    int m_error;
    int m_status;
};

class CScoutParameter {
public:
    void setValid(int valid) __asm__("FUN_08209e48");
    SScoutResult *result() __asm__("FUN_0820a0f4");
    int data() __asm__("FUN_0820a0d2");
    int isValid() const __asm__("FUN_0820a104");
    void setRetry(int retry) __asm__("FUN_0821d484");
    void trace(void *trace) __asm__("FUN_0821d550");
    int setResultWay(int way, int first) __asm__("FUN_0821d430");
    int initDeviation(int trip, int tripDefinition, int deviation, int segment, int way) __asm__("FUN_0821d9c4");
    int initSegment(int trip, int tripDefinition, int previous, int segment, int way) __asm__("FUN_0821dbd8");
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

class CGrmRouteCalculate {
public:
    enum { eFailed, eInitialized, eRunning, eRetry };

    int start(CTripVisitor *visitor, int options, int deviation, unsigned short id, int way) __asm__("FUN_08209d80");
    int initNext() __asm__("FUN_08209e08");
    int isLast() const __asm__("FUN_08209ea4");
    int isRoutePossible(int trip, int segment) const __asm__("FUN_08209ec4");
    int initNextCalculation() __asm__("FUN_08209f28");
    bool isDatabaseChanged() const __asm__("FUN_0820a290");
    void cancel() __asm__("FUN_0820a3ec");
    void startCalculation() __asm__("FUN_0820a490");
    int initialize(CTripVisitor *visitor, int options, unsigned short id, int deviation, int first, int last, int segment,
                   const CNavCoordinate &start, const CNavCoordinate &destination) __asm__("FUN_0820a9d0");

private:
    void setCurrent(int segment) __asm__("FUN_0820a1f8");
    void setState(int state) __asm__("FUN_0820a348");
    void finish() __asm__("FUN_0820a3a0");

    int m_0;
    CGrmWayNumberPool *m_pool;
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
    void *m_target;
    CTripVisitor *m_visitor;
    int m_options;
    int m_retry;
    int m_failed;
    int m_databaseVersion;
    int m_cancelled;
    int m_way;
};

#endif
