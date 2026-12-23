#ifndef CGMAPSOFTSCROLLINGCURVEPROFILE_H
#define CGMAPSOFTSCROLLINGCURVEPROFILE_H

#pragma interface

struct CGMapScrollOffset {
    CGMapScrollOffset() {}
    CGMapScrollOffset(double x, double y) : m_x(x), m_y(y) {}
    CGMapScrollOffset &operator=(const CGMapScrollOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    double length() const;
    void setX(double x) { m_x = x; }
    void setY(double y) { m_y = y; }

    double m_x;
    double m_y;
};

class CGMapSoftScrollingCurveProfile {
public:
    CGMapSoftScrollingCurveProfile();
    virtual ~CGMapSoftScrollingCurveProfile();
    virtual const CGMapScrollOffset &getOffset() = 0;
    void setAngle(const double &angle) __asm__("FUN_0935fb3c");
    void setSpeed(const unsigned short &speed) __asm__("FUN_0935fc08");
    void setAcceleration(double acceleration) __asm__("FUN_0935fcfc");
    double angle() const { return m_angle; }
    void setInterval(double interval) { m_interval = interval; }
    void reset()
    {
        m_time = 0;
        m_isFullSpeed = 0;
        m_offset.m_x = 0;
        m_offset.m_y = 0;
    }

protected:
    double m_angle;
    unsigned short m_speed;
    double m_interval;
    double m_acceleration;
    CGMapScrollOffset m_offset;
    double m_time;
    CGMapScrollOffset m_fullOffset;
    int m_isFullSpeed;
    double m_startSpeed;
};

class CGMapSoftScrollingCurveProfileParabola : public CGMapSoftScrollingCurveProfile {
public:
    CGMapSoftScrollingCurveProfileParabola();
    virtual ~CGMapSoftScrollingCurveProfileParabola();
    virtual const CGMapScrollOffset &getOffset() __asm__("FUN_0935f800");
};

#endif
