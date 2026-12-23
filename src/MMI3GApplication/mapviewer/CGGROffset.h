#ifndef CGGROFFSET_H
#define CGGROFFSET_H

class CGGROffset {
public:
    CGGROffset(short x, short y) : m_x(x), m_y(y) {}
    ~CGGROffset() {}
    short x() const { return m_x; }
    short y() const { return m_y; }
    CGGROffset &operator=(const CGGROffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

private:
    short m_x;
    short m_y;
};

#endif
