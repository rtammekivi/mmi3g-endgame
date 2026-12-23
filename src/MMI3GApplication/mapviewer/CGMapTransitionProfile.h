#ifndef CGMAPTRANSITIONPROFILE_H
#define CGMAPTRANSITIONPROFILE_H

#pragma interface

class CGMapTransitionProfile {
public:
    CGMapTransitionProfile();
    virtual ~CGMapTransitionProfile();
    virtual float next(unsigned steps) = 0;
    virtual void setTarget(float target) = 0;

    void set(float current, float target, float speed, float offset)
    {
        m_current = current;
        m_target = target;
        m_speed = speed;
        m_offset = offset;
    }
    int isFinished() const { return m_current == m_target; }

protected:
    float m_current;
    float m_target;
    float m_speed;
    float m_offset;
};

class CGMapTransitionProfileLinear : public CGMapTransitionProfile {
public:
    virtual ~CGMapTransitionProfileLinear();
    virtual float next(unsigned steps) __asm__("FUN_0935f52c");
    virtual void setTarget(float target) __asm__("FUN_0935f634");

private:
    void init() __asm__("FUN_0935f46c");

    float m_step;
};

#endif
