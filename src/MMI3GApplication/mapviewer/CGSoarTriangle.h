#ifndef CGSOARTRIANGLE_H
#define CGSOARTRIANGLE_H

struct CGSoarVertex {
    CGSoarVertex() : m_index(0), m_x(0), m_y(0) {}
    CGSoarVertex(const CGSoarVertex &other) : m_index(other.index()), m_x(other.x()), m_y(other.y()) {}
    const unsigned long long &index() const { return m_index; }
    int x() const { return m_x; }
    int y() const { return m_y; }
    void copyTo(CGSoarVertex &target) const
    {
        if (this != &target) {
            target.m_index = m_index;
            target.m_x = m_x;
            target.m_y = m_y;
        }
    }
    void setMiddle(const CGSoarVertex &left, const CGSoarVertex &right)
    {
        m_x = (left.m_x + right.m_x) / 2;
        m_y = (left.m_y + right.m_y) / 2;
    }

    unsigned long long m_index;
    int m_x;
    int m_y;
};

class CGSoarTriangle {
public:
    const CGSoarVertex &apex() const { return m_apex; }
    void setMiddle(const unsigned long long &index) __asm__("FUN_093574d8");
    unsigned long long childIndex(int child) const
    {
        return 4 * m_apex.m_index + ((2 * m_apex.m_index + m_middle.m_index + child) & 3) - 7;
    }
    void split(CGSoarTriangle &left, CGSoarTriangle &right) const __asm__("FUN_09353fc4");
    void splitInto(CGSoarTriangle &left, CGSoarTriangle &right) const
    {
        m_left.copyTo(left.m_left);
        m_middle.copyTo(left.m_apex);
        m_apex.copyTo(left.m_right);
        left.setMiddle(childIndex(2));
        m_apex.copyTo(right.m_left);
        m_middle.copyTo(right.m_apex);
        m_right.copyTo(right.m_right);
        right.setMiddle(childIndex(3));
    }

private:
    CGSoarVertex m_left;
    CGSoarVertex m_apex;
    CGSoarVertex m_right;
    CGSoarVertex m_middle;
};

#endif
