#ifndef SOTWAYPOINT_H
#define SOTWAYPOINT_H

#pragma interface

class SotPosition {
public:
    SotPosition() __asm__("FUN_08f3e310");
    virtual int isEqual(const SotPosition &other) const;
    virtual int isValid() const;
    virtual void reset();
    void clear() __asm__("FUN_08f35a18");

protected:
    int m_longitude;
    int m_latitude;
};

class SotWayPoint : public SotPosition {
public:
    SotWayPoint() __asm__("FUN_08f35a2c");
    virtual int isEqual(const SotPosition &other) const;
    virtual int isValid() const;
    virtual void reset() __asm__("FUN_08f35ab4");

private:
    int m_wayLength;
    short m_direction;
    short m_speed;
    short m_flags;
};

class SotWayPointBuffer {
public:
    void init(SotWayPoint *points, unsigned int size) __asm__("FUN_08f35c38");

private:
    int m_0;
    SotWayPoint *m_points;
    int m_count;
    int m_capacity;
    int m_first;
};

#endif
