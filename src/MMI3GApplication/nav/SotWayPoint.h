#ifndef SOTWAYPOINT_H
#define SOTWAYPOINT_H

#pragma interface

struct SNavPoint;
struct SNavPosition;

class SotPosition {
public:
    SotPosition() __asm__("FUN_08f3e310");
    virtual int isEqual(const SotPosition &other) const;
    virtual int isValid() const;
    virtual void reset();
    void clear() __asm__("FUN_08f35a18");
    int longitude() const __asm__("FUN_08f359f8");
    int latitude() const __asm__("FUN_08f35a08");
    void setLongitude(int longitude) __asm__("FUN_08f3a328");
    void setLatitude(int latitude) __asm__("FUN_08f3a338");
    void getPoint(SNavPoint *point) const __asm__("FUN_08f3e32c");

protected:
    int m_longitude;
    int m_latitude;
};

class SotWayPoint : public SotPosition {
public:
    SotWayPoint() __asm__("FUN_08f35a2c");
    SotWayPoint &operator=(const SotWayPoint &other) __asm__("FUN_08f35a64");
    SotWayPoint &operator=(const SNavPosition &position) __asm__("FUN_08f40850");
    virtual int isEqual(const SotPosition &other) const;
    virtual int isValid() const;
    virtual void reset() __asm__("FUN_08f35ab4");
    int time() const __asm__("FUN_08f35afc");
    void setTime(int time) __asm__("FUN_08f41118");
    int distance() const __asm__("FUN_08f35b1e");
    void setDirection(int direction) __asm__("FUN_08f458ec");
    void setDistance(int distance) __asm__("FUN_08f35b0c");
    int direction() const __asm__("FUN_08f39424");
    int isMarked() const __asm__("FUN_08f35ae8");
    void setMarked() __asm__("FUN_08f400a8");
    void clearMarked() __asm__("FUN_08f38f04");
    int isSelected() const __asm__("FUN_08f38f1c");
    void setSelected() __asm__("FUN_08f38c98");
    void clearSelected() __asm__("FUN_08f38cae");
    int isLengthReduced() const __asm__("FUN_08f3f26c");
    int isTimeReduced() const __asm__("FUN_08f3fc40");
    void setLengthReduced() __asm__("FUN_08f3f282");
    void setTimeReduced() __asm__("FUN_08f456dc");
    int isPinned() const __asm__("FUN_08f39894");
    void clearPinned() __asm__("FUN_08f38f34");
    int isOnRoad() const __asm__("FUN_08f393f0");
    int isOffRoad() const __asm__("FUN_08f3940a");
    int isExtracted() const __asm__("FUN_08f381f8");
    void setExtracted() __asm__("FUN_08f38212");

private:
    int m_time;
    short m_direction;
    short m_distance;
    short m_flags;
};

class SotWayPointList {
public:
    void init(SotWayPoint *points, unsigned int size) __asm__("FUN_08f35c38");
    void init(void *state) __asm__("FUN_08f35d04");
    void load(const void *state) __asm__("FUN_08f35d2e");
    void save(void *state) const __asm__("FUN_08f35d5c");
    void clear() __asm__("FUN_08f35c60");
    int isEmpty() const __asm__("FUN_08f360d8");
    int count() const __asm__("FUN_08f35d4c");
    int capacity() const __asm__("FUN_08f35d1e");
    SotWayPoint *at(int index) __asm__("FUN_08f360ec");
    SotWayPoint *first() __asm__("FUN_08f38a88");
    SotWayPoint *last() __asm__("FUN_08f36118");
    int append(const SotWayPoint *point) __asm__("FUN_08f36a54");
    void set(int index, const SotWayPoint *point) __asm__("FUN_08f45be8");
    int insert(int index, const SotWayPoint *point) __asm__("FUN_08f3a190");
    int remove(int index) __asm__("FUN_08f39150");
    void rewind() __asm__("FUN_08f38e48");
    SotWayPoint *next() __asm__("FUN_08f38e5a");
    SotWayPoint *previous() __asm__("FUN_08f3f2bc");
    void rewindToEnd() __asm__("FUN_08f3f2a8");
    int setPosition(int index) __asm__("FUN_08f408b8");
    int isFull() const __asm__("FUN_08f400de");
    int freeCount() const __asm__("FUN_08f408e4");
    int usedCount() const __asm__("FUN_08f37208");
    int position() const __asm__("FUN_08f398ac");
    int isNearlyFull() const __asm__("FUN_08f3721e");

private:
    int m_0;
    SotWayPoint *m_points;
    int m_count;
    int m_capacity;
    int m_position;
};

#endif
