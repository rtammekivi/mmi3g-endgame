#ifndef CNAVTRIPSEGMENTLIST_H
#define CNAVTRIPSEGMENTLIST_H

#include "CNavRISegmentInfoList.h"

#pragma interface

class CNavTripSegment : public CNavStreamObject {
public:
    enum { VALUES = 256 };

    CNavTripSegment();
    virtual ~CNavTripSegment();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e31d14");
    CNavTripSegment &operator=(const CNavTripSegment &other) __asm__("FUN_08e31ba0");
    bool setValues(int count, const int *values) __asm__("FUN_08e31b34");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e31bec");

private:
    CNavLocationDescription m_location;
    int m_kind;
    int m_count;
    int m_values[VALUES];
};

class CNavTripSegmentList : public CNavStreamObject {
public:
    enum { MAXIMUM = 256 };

    CNavTripSegmentList();
    virtual ~CNavTripSegmentList();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e31fc8");
    int count() const { return m_segments.count(); }
    void clear() __asm__("FUN_08e32248");
    const CNavTripSegment &at(int index) const __asm__("FUN_08e32040");
    CNavTripSegment &operator[](int index) __asm__("FUN_08e32594");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e3247c");

private:
    CNavTripSegment m_default;
    CHBList<CNavTripSegment> m_segments;
};

class CNavTrip : public CNavStreamObject {
public:
    CNavTrip();
    virtual ~CNavTrip();
    virtual bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e34c3c");
    int readFromStream(const CMostPayload &payload, int hasId) __asm__("FUN_08e34b28");

private:
    int m_id;
    CNavTripSegmentList m_segments;
    int m_isResolved;
    CNavLocationDescription m_location;
};

#endif
