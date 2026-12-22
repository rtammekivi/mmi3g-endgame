#ifndef CSCOUTINOUT_H
#define CSCOUTINOUT_H

#pragma interface

#include "CNavCoordinate.h"
#include "STripInfo.h"

struct SScoutResult;

struct SScoutDestination {
    int m_type;
    int m_4[3];
    int m_twidCount;
    int m_20;
    int *m_twids;
    SNavPosition m_position;
    int m_40[10];
};

class CScoutInOut {
public:
    CScoutInOut();

    void setTrip(int trip, int changeCount, int segment) __asm__("FUN_0821d498");
    int initParameters() __asm__("FUN_0821d4b2");
    void dumpTwids(char *trace, const int *twids, int count) __asm__("FUN_0821d500");
    void dump(char *trace) __asm__("FUN_0821d550");
    int initWay(int number) __asm__("FUN_0821d664");
    int wayNumber() const __asm__("FUN_0821d6d4");
    void resolveDestination(int number) __asm__("FUN_0821d710");
    int initStart(const STripInfo &info, int fromTripSegmentIndex, int isResolved) __asm__("FUN_0821d7dc");
    int initDestination(const STripInfo &info, int toTripSegmentIndex, int isResolved) __asm__("FUN_0821d834");
    int acquireStart() __asm__("FUN_0821d8d4");
    int initStartWithGivenPosition(int twid) __asm__("FUN_0821d910");
    int initFromGivenPositionTo(int trip, int changeCount, int twid, int segment, int way) __asm__("FUN_0821d9c4");
    int initStartWithCurrentPosition() __asm__("FUN_0821da9c");
    int initFromCurrentPositionTo(int trip, int changeCount, int segment, int way) __asm__("FUN_0821db08");
    SScoutResult *result() __asm__("FUN_0820a0f4");
    int data() __asm__("FUN_0820a0d2");
    void setRetry(int retry) __asm__("FUN_0821d484");
    void discard() __asm__("FUN_0821dcd0");
    int initFromTo(int trip, int changeCount, int from, int to, int way) __asm__("FUN_0821dbd8");

protected:
    struct SWay {
        SWay();

        int m_number;
        int m_4[10];
    };

    struct SStage {
        int m_number;
        int m_time;
    };

    struct SParameters {
        int m_mode;
        int m_4;
        short m_8;
        short m_10;
        int m_12;
        int m_16;
        int m_20;
        SStage m_stages[16];
        int m_start;
        STripInfo::SSegment m_destination;
        int m_172;
        int m_176;
    };

    SWay m_way;
    SParameters m_parameters;
    int m_224;
    int m_trip;
    int m_segment;
    int m_changeCount;
    int *m_acquired;
    int m_244;
};

#endif
