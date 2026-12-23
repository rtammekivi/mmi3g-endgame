/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CGCornerPointsC1Ei=0x0929ffdc _ZN14CGCornerPointsD1Ev=0x092a0054 __fpscr_values=0x09a61230 */
struct SGCornerPoint {
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
    float m_z;
};

class CGCornerPoints {
public:
    CGCornerPoints(int count);
    ~CGCornerPoints();
    int count() const { return m_count; }
    SGCornerPoint &operator[](int index) __asm__("FUN_092a007c");

private:
    int m_count;
    int m_capacity;
    SGCornerPoint *m_data;
    SGCornerPoint m_default;
};

struct SGCornerLimits {
    SGCornerLimits() : m_left(0), m_top(0), m_right(0), m_bottom(0) {}

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct SGMapNameProjection;

class CGMapNameFace {
public:
    int project(CGCornerPoints &points, const SGMapNameProjection *projection) const __asm__("FUN_092aefa8");
};

struct SGMapNameSize {
    void setWidth(int width) { m_width = width; }
    void setHeight(int height) { m_height = height; }

    int m_width;
    int m_height;
};

class CGMapNameRect {
public:
    void setPosition(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    void setWidth(int width)
    {
        m_size.setWidth(width);
        normalize();
    }
    void setHeight(int height)
    {
        m_size.setHeight(height);
        normalize();
    }
    void normalize() __asm__("FUN_080bc260");

private:
    int m_x;
    int m_y;
    SGMapNameSize m_size;
};

class CGMapNameLimits {
public:
    int limits(const CGMapNameFace &face, CGMapNameRect &rect) const __asm__("FUN_092a2484");
    const SGMapNameProjection *projection() const { return (const SGMapNameProjection *)m_projection; }

private:
    int m_0[10];
    int m_projection[20];
};

int CGMapNameLimits::limits(const CGMapNameFace &face, CGMapNameRect &rect) const
{
    int isVisible = 0;
    CGCornerPoints points(4);
    if (face.project(points, projection())) {
        SGCornerLimits limits;
        isVisible = 1;
        for (int i = 0; i < points.count(); i++) {
            if (i == 0) {
                limits.m_left = (int)points[0].x();
                limits.m_top = (int)points[0].y();
                limits.m_right = (int)points[0].x();
                limits.m_bottom = (int)points[0].y();
            } else {
                if (points[i].x() < limits.m_left)
                    limits.m_left = (int)points[i].x();
                if (points[i].y() < limits.m_top)
                    limits.m_top = (int)points[i].y();
                if (points[i].x() > limits.m_right)
                    limits.m_right = (int)points[i].x();
                if (points[i].y() > limits.m_bottom)
                    limits.m_bottom = (int)points[i].y();
            }
        }
        rect.setPosition(limits.m_left, limits.m_top);
        rect.setWidth(limits.m_right - limits.m_left);
        rect.setHeight(limits.m_bottom - limits.m_top);
    }
    return isVisible;
}

struct SGMapNamePoint {
    int m_x;
    int m_y;
};

class CGMapRedrawer {
public:
    int faceLimits(const SGMapNameProjection *projection, const CGMapNameFace &face, SGMapNamePoint &topLeft, SGMapNamePoint &bottomRight) const
        __asm__("FUN_092a00b4");
};

int CGMapRedrawer::faceLimits(const SGMapNameProjection *projection, const CGMapNameFace &face, SGMapNamePoint &topLeft, SGMapNamePoint &bottomRight) const
{
    int isVisible = 0;
    CGCornerPoints points(4);
    if (face.project(points, projection)) {
        isVisible = 1;
        for (int i = 0; i < points.count(); i++) {
            if (i == 0) {
                topLeft.m_x = (int)points[0].x();
                topLeft.m_y = (int)points[0].y();
                bottomRight.m_x = (int)points[0].x();
                bottomRight.m_y = (int)points[0].y();
            } else {
                if (points[i].x() < topLeft.m_x)
                    topLeft.m_x = (int)points[i].x();
                if (points[i].y() < topLeft.m_y)
                    topLeft.m_y = (int)points[i].y();
                if (points[i].x() > bottomRight.m_x)
                    bottomRight.m_x = (int)points[i].x();
                if (points[i].y() > bottomRight.m_y)
                    bottomRight.m_y = (int)points[i].y();
            }
        }
    }
    return isVisible;
}
