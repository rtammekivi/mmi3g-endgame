#ifndef CGMAPDRAWCONTEXT_H
#define CGMAPDRAWCONTEXT_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CGNamePoint {
public:
    CGNamePoint() : m_x(0), m_y(0) {}
    CGNamePoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGNamePoint() {}
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }
    CGNamePoint operator+(const CGNamePoint &other) const { return CGNamePoint(m_x + other.m_x, m_y + other.m_y); }
    CGNamePoint operator-(const CGNamePoint &other) const { return CGNamePoint(m_x - other.m_x, m_y - other.m_y); }

    int m_x;
    int m_y;
};

class CGNameColor {
public:
    CGNameColor(unsigned value);
    CGNameColor(float red, float green, float blue, float alpha);

protected:
    unsigned m_value;
};

class CGMapNameIcon;
class CGNameRect;
class CGMapDrawTarget;

class CGMapDrawContext {
public:
    virtual void draw0() = 0;
    virtual void draw1() = 0;
    virtual void draw2() = 0;
    virtual void draw3() = 0;
    virtual void draw4() = 0;
    virtual void draw5() = 0;
    virtual void draw6() = 0;
    virtual void draw7() = 0;
    virtual void draw8() = 0;
    virtual void draw9() = 0;
    virtual void draw10() = 0;
    virtual void draw11() = 0;
    virtual void draw12() = 0;
    virtual void draw13() = 0;
    virtual void draw14() = 0;
    virtual void draw15() = 0;
    virtual void draw16() = 0;
    virtual void draw17() = 0;
    virtual void draw18() = 0;
    virtual void draw19() = 0;
    virtual void draw20() = 0;
    virtual void draw21() = 0;
    virtual void draw22() = 0;
    virtual void draw23() = 0;
    virtual void draw24() = 0;
    virtual void draw25() = 0;
    virtual void draw26() = 0;
    virtual void draw27() = 0;
    virtual void draw28() = 0;
    virtual void draw29() = 0;
    virtual void draw30() = 0;
    virtual void draw31() = 0;
    virtual void draw32() = 0;
    virtual void draw33() = 0;
    virtual void draw34() = 0;
    virtual void draw35() = 0;
    virtual CGMapDrawTarget *begin(int layer) = 0;
    virtual void drawImage(CGMapNameIcon *image, const CGNameColor &color, const CGNamePoint &position, float angle,
                           const CGNamePoint &center = CGNamePoint(), const CGNameColor &background = CGNameColor(0),
                           int left = 0, int top = 0, int right = 0, int bottom = 0,
                           const CGNamePoint &offset = CGNamePoint()) = 0;
    virtual void drawPanel(const CGNameColor &fill, const CGNameRect &area, const CGNamePoint &corner, const CGNameColor &border,
                           const CGNameColor &shadow) = 0;
    virtual void end() = 0;
    virtual void draw40() = 0;
    virtual void draw41() = 0;
    virtual void draw42() = 0;
    virtual CGMapDrawTarget *beginAnimation(int x, int y) = 0;
    virtual void addAnimationImage(CGMapNameIcon *image, const CGNameColor &color, int x, int y, int left, int top,
                                   int width, int height, int isOverlay) = 0;
    virtual void endAnimation() = 0;
};

struct CGMapDrawTargetPtr {
    enum { TargetImage = 0, TargetAnimation = 2, TargetNone = 3 };

    void attachImage(CGMapDrawTarget *target, const char *file)
    {
        if (m_target)
            hbAssertFailed(137, file);
        m_isEmpty = target ? TargetImage : TargetNone;
        m_target = target;
    }
    void attachAnimation(CGMapDrawTarget *target, const char *file)
    {
        if (m_target)
            hbAssertFailed(187, file);
        m_isEmpty = target ? TargetAnimation : TargetNone;
        m_target = target;
    }
    void attach(CGMapDrawTarget *target, const char *file)
    {
        if (m_target)
            hbAssertFailed(137, file);
        m_isEmpty = target == 0;
        m_target = target;
    }

    CGMapDrawTarget *m_target;
    int m_isEmpty;
};

#endif
