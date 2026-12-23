#ifndef CNAVINTERSECTIONS_H
#define CNAVINTERSECTIONS_H

#pragma interface
#include "CHBString.h"

class CNavRoadSegmentId {
public:
    CNavRoadSegmentId();
    CNavRoadSegmentId(const CNavRoadSegmentId &other);
    virtual ~CNavRoadSegmentId();
    CNavRoadSegmentId &operator=(const CNavRoadSegmentId &other) __asm__("FUN_081b03bc");
    bool operator==(const CNavRoadSegmentId &other) const __asm__("FUN_081b029c");
    void set(int tile, int segment, int level, int offset) __asm__("FUN_081b047c");
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");
    void get(int &tile, int &segment, int &level, int &offset) const __asm__("FUN_081b045c");

private:
    int m_data[4];
};

class CNavIntersection {
public:
    int m_type;
    int m_isUnnamed;
    int m_8;
    CNavRoadSegmentId m_id;
    CNavRoadSegmentId m_nextId;

    CNavIntersection();
    ~CNavIntersection();
    CNavIntersection &operator=(const CNavIntersection &other) __asm__("FUN_0833be90");
    int distance() const { return m_60[3]; }
    int m_time;
    int m_direction;

private:
    int m_60[30];

public:
    CHBString m_areaName;
    CHBString m_maneuverName;
    CHBString m_roadName;

private:
    int m_192[12];

public:
    CHBString m_signs;

private:
    int m_244[31];
};

class CNavIntersectionsBase {
public:
    explicit CNavIntersectionsBase(int capacity);

protected:
    int m_count;
    int m_capacity;
};

class CNavIntersections : public CNavIntersectionsBase {
public:
    CNavIntersections();
    explicit CNavIntersections(int capacity);
    CNavIntersections(const CNavIntersections &other);
    ~CNavIntersections();
    CNavIntersections &operator=(const CNavIntersections &other) __asm__("FUN_08100aec");
    void append(const CNavIntersection &intersection) __asm__("FUN_08164530");
    void removeLast() __asm__("FUN_08162c78");
    const CNavIntersection &operator[](int index) const __asm__("FUN_08162d44");
    const CNavIntersection &at(int index) const __asm__("FUN_08132548");
    const CNavIntersection &last() const __asm__("FUN_08162e0c");
    int count() const { return m_count; }

private:
    CNavIntersection *m_elements;
    CNavIntersection m_default;
};

#endif
