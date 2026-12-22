#ifndef CNAVWAYPOINTFILTER_H
#define CNAVWAYPOINTFILTER_H

#include "navStreamObject.h"

#pragma interface

class CNavWayPointFilter {
public:
    enum { FIRST_ID = 0x8000, IDS = 16, VALUES = 32 };

    CNavWayPointFilter();
    virtual ~CNavWayPointFilter();
    void clear() __asm__("FUN_08e30a50");
    bool setValue(unsigned id, int value) __asm__("FUN_08e30b08");
    bool getValue(unsigned id, int &value) const __asm__("FUN_08e30c3c");
    const int &operator[](int index) __asm__("FUN_08e30cbc");
    unsigned ids() const { return m_ids; }
    int count() const __asm__("FUN_08e30aec");
    int valueAt(int index) const __asm__("FUN_08e30d50");
    bool readFromStream(const CMostPayload &payload) __asm__("FUN_08e30dcc");
    bool store(CNavDataBuffer &buffer) __asm__("FUN_08e30eac");
    bool write(CNavDataBuffer &buffer) const __asm__("FUN_08e30f2c");

private:
    void distribute() __asm__("FUN_08e30b88");

    unsigned m_ids;
    int m_count;
    int m_other;
    int m_value8000;
    int m_value4000;
    int m_value2000;
    int m_value1000;
    int m_value800;
    int m_value400;
    int m_values[VALUES];
};

#endif
