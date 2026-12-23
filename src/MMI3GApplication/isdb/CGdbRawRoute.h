#ifndef CGDBRAWROUTE_H
#define CGDBRAWROUTE_H

#include "CGdbRouteTileList.h"
#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;

struct TGdbRoutePoint {
    int isSet() const { return m_x || m_y; }
    int operator==(const TGdbRoutePoint &other) const { return m_x == other.m_x && m_y == other.m_y; }

    int m_x;
    int m_y;
};

struct TGdbRoutePosition {
    TGdbRoutePoint m_point;
    TGdbRoutePoint m_matched;
};

struct TGdbRouteBox {
    void clear()
    {
        m_left = 0;
        m_bottom = 0;
        m_right = 0;
        m_top = 0;
    }

    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

struct TGdbRawRouteVector {
    int operator==(const TGdbRawRouteVector &other) const
    {
        return m_x == other.m_x && m_y == other.m_y && m_twid == other.m_twid;
    }

    unsigned m_twid;
    int m_x;
    int m_y;
};

class CGdbRawRouteData {
public:
    CGdbRawRouteData(int capacity, int vectorOffset, int flagOffset);
    ~CGdbRawRouteData();

    TGdbRawRouteVector *getVectors() { return (TGdbRawRouteVector *)((char *)this + m_vectorOffset); }
    const TGdbRawRouteVector *getVectors() const { return (const TGdbRawRouteVector *)((const char *)this + m_vectorOffset); }
    const TGdbRawRouteVector &getVector(int index) const { return getVectors()[index]; }
    int getCapacity() const { return m_capacity; }
    int getVectorAmount() const { return m_vectorAmount; }
    void setVectorAmount(int vectorAmount) { m_vectorAmount = vectorAmount; }
    void setVector(int index, const TGdbRawRouteVector &vector)
    {
        getVectors()[index] = vector;
        m_areLengthsValid = 0;
    }
    void addVector(const TGdbRawRouteVector &vector)
    {
        if (m_vectorAmount < m_capacity) {
            ((TGdbRawRouteVector *)(m_vectorOffset + (char *)this))[m_vectorAmount] = vector;
            m_vectorAmount++;
            m_areLengthsValid = 0;
        }
    }
    void setLengthsInvalid() { m_areLengthsValid = 0; }
    int getState() const { return m_state; }
    void setId(int id) { m_0 = id; }
    void setState(int state) { m_state = state; }
    void setWayIndex(char index) { m_12 = index; }
    void setRouteType(char type) { m_13 = type; }
    int getStartId() const { return m_startId; }
    int getDestinationId() const { return m_destinationId; }
    int getDestinationIndex() const { return m_destinationIndex; }
    const TGdbRoutePoint &getStart() const { return m_start; }
    const TGdbRoutePoint &getEntry() const { return m_entry; }
    const TGdbRoutePoint &getDestination() const { return m_destination; }
    const TGdbRoutePoint &getExit() const { return m_exit; }
    const TGdbRoutePosition &getStartPosition() const { return (const TGdbRoutePosition &)m_start; }
    const TGdbRoutePosition &getEntryPosition() const { return (const TGdbRoutePosition &)m_entry; }
    const TGdbRoutePosition &getDestinationPosition() const { return (const TGdbRoutePosition &)m_destination; }
    const TGdbRoutePosition &getExitPosition() const { return (const TGdbRoutePosition &)m_exit; }
    int areLengthsValid() const { return m_areLengthsValid; }
    const TGdbRouteBox *getBoxes() const { return (const TGdbRouteBox *)((const char *)this + m_flagOffset); }
    TGdbRawRouteVector &getWritableVector(int index) { return getVectors()[index]; }
    void getBox(int rawPos, TGdbRouteBox &box)
    {
        if (!m_areLengthsValid)
            calculateLengths();
        int index = rawPos >> 7;
        box = getBoxes()[index];
    }
    int getId() const { return m_id; }
    int getLayer() const __asm__("FUN_08c90252");
    void set24(int value) __asm__("FUN_08cbcb7c");
    void calculateLengths() __asm__("FUN_08ca90ec");
    void setStart(int id, const TGdbRoutePoint &point) __asm__("FUN_08ca94e0");
    void setEntry(const TGdbRoutePoint &point) __asm__("FUN_08ca9534");
    void setDestination(int index, int id, const TGdbRoutePoint &point) __asm__("FUN_08ca9596");
    void setExit(const TGdbRoutePoint &point) __asm__("FUN_08ca95fa");

    int m_0;
    int m_id;
    int m_state;
    char m_12;
    char m_13;
    int m_16;
    int m_isObsolete;
    int m_24;
    int m_destinationIndex;
    int m_startId;
    int m_destinationId;
    TGdbRoutePoint m_start;
    int m_48;
    int m_52;
    TGdbRoutePoint m_entry;
    int m_64;
    int m_68;
    TGdbRoutePoint m_destination;
    int m_80;
    int m_84;
    TGdbRoutePoint m_exit;
    int m_96;
    int m_100;
    int m_104;
    int m_vectorAmount;
    int m_capacity;
    int m_vectorOffset;
    int m_areLengthsValid;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_flagOffset;
};

int getDistanceToVector(int x1, int y1, int x2, int y2, int *x, int *y) __asm__("FUN_08ca8e58");

class CGdbConvRoutePointer : public CHeapObjectPointer {
public:
    CGdbConvRoutePointer();
    CGdbConvRoutePointer(CHeapObject *route);
};

class CGdbRouteTileListPointer : public CHeapObjectPointer {
public:
    CGdbRouteTileListPointer() {}
    CGdbRouteTileListPointer(CHeapObjectBasePointer &pointer) : CHeapObjectPointer(pointer) {}
    CGdbRouteTileListPointer(const CGdbRouteTileListPointer &other) : CHeapObjectPointer(other) {}
};

class CGdbRawRoute : public CHeapObject {
public:
    CGdbRawRoute(unsigned numberOfVectors, unsigned short numberOfLevels);
    virtual ~CGdbRawRoute();
    virtual int getTimestamp() __asm__("FUN_08cbc1a4");
    virtual void getDescription(char *description) __asm__("FUN_08cbc180");
    virtual void destroy() __asm__("FUN_08cbc270");

    static int getFlagSize(int numberOfVectors)
    {
        int blocks = ((numberOfVectors - 1) >> 7) + 1;
        return blocks * 16;
    }

    static CGdbRawRoute *create(int numberOfVectors, CGdb *gdb) __asm__("FUN_08cbbef4");
    void copyFrom(const CGdbRawRoute &value) __asm__("FUN_08cbc0a0");
    int getLastPosition(int &x, int &y) __asm__("FUN_08cb8a5c");
    void findLastPosition(int x, int y, unsigned twid, int index, int isKept, int isNearest) __asm__("FUN_08cbc35c");
    void setLastPosition(int index, int x, int y)
    {
        m_hasLastPosition = 1;
        m_lastPositionIndex = index;
        m_lastPosition.m_x = x;
        m_lastPosition.m_y = y;
    }
    void freeAllConvRoutes() __asm__("FUN_08cbc1a8");
    void addUserLock() __asm__("FUN_08cbc27c");
    void releaseUserLock() __asm__("FUN_08cbc2bc");
    void checkEntryAndExitConsistency() __asm__("FUN_08cbc5c8");
    int getEqualVectorAmount(const CGdbRawRoute &other) const __asm__("FUN_08cbc8c4");
    void setConvRoute(unsigned short levelIndex, const CGdbConvRoutePointer &route) __asm__("FUN_08cbc984");
    const CGdbConvRoutePointer &getConvRoute(unsigned short levelIndex) const __asm__("FUN_08cbca2c");
    CGdbRouteTileListPointer getTileList(CGdb *gdb) __asm__("FUN_08cbcae8");

    CGdbRawRouteData m_data;
    int m_hasLastPosition;
    int m_lastPositionIndex;
    TGdbRoutePoint m_lastPosition;
    int m_nextSearchIndex;
    CHeapObjectBasePointer m_tileList;
    int m_userLockCounter;
    CGdbConvRoutePointer *m_convRoutes;
    unsigned m_numberOfLevels;
};

class CGdbRawRoutePointer : public CHeapObjectPointer {
public:
    CGdbRawRoutePointer();
    CGdbRawRoutePointer(const CGdbRawRoutePointer &other);

    CGdbRawRoutePointer &operator=(const CGdbRawRoutePointer &other) __asm__("FUN_08cbbe0c");
    CGdbRawRoute *operator->() const { return (CGdbRawRoute *)m_object; }
};

#endif
