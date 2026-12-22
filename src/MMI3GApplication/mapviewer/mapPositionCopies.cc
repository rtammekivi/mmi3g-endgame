/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15SGMapPixelRangeC1Ev=0x08d33118 */

struct SGWorldPoint {
    SGWorldPoint &operator=(const SGWorldPoint &point)
    {
        m_x = point.m_x;
        m_y = point.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

class CGMapTargetPosition {
public:
    void set(const CGMapTargetPosition &position) __asm__("FUN_08d30ae8");

private:
    SGWorldPoint m_point;
    int m_altitude;
    int m_heading;
    short m_quality;
    float m_scale;
};

void CGMapTargetPosition::set(const CGMapTargetPosition &position)
{
    m_point = position.m_point;
    m_altitude = position.m_altitude;
    m_heading = position.m_heading;
    m_quality = position.m_quality;
    m_scale = position.m_scale;
}

class CGMapCameraAngles {
public:
    CGMapCameraAngles &operator=(const CGMapCameraAngles &angles) __asm__("FUN_08d31550");

private:
    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

CGMapCameraAngles &CGMapCameraAngles::operator=(const CGMapCameraAngles &angles)
{
    if (&angles != this) {
        m_angle = angles.m_angle;
        m_tilt = angles.m_tilt;
        m_nearPlane = angles.m_nearPlane;
        m_farPlane = angles.m_farPlane;
        m_range = angles.m_range;
        m_scale = angles.m_scale;
    }
    return *this;
}

class CGMapScrollTarget {
public:
    virtual void target0();
    virtual void target1();
    virtual void target2();
    virtual void target3();
    virtual void target4();
    virtual void target5();
    virtual void target6();
    virtual void moved();
    void setTarget(const SGWorldPoint &point, const int &duration) __asm__("FUN_08d21f38");

private:
    void computeSteps() __asm__("FUN_08d21d8c");

    char m_start[32];
    SGWorldPoint m_target;
    int m_duration;
    int m_speed;
    int m_step;
};

void CGMapScrollTarget::setTarget(const SGWorldPoint &point, const int &duration)
{
    m_target = point;
    m_duration = duration;
    m_step = 0;
    computeSteps();
    moved();
}

struct SGMapPixelRange {
    SGMapPixelRange();

    int m_first;
    int m_last;
};

SGMapPixelRange::SGMapPixelRange() : m_first(0), m_last(0)
{
}
