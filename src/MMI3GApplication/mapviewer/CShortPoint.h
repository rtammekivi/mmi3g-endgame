#ifndef CSHORTPOINT_H
#define CSHORTPOINT_H

struct CShortPoint {
    CShortPoint() : m_x(0), m_y(0) {}
    CShortPoint(short x, short y) : m_x(x), m_y(y) {}
    CShortPoint(const CShortPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~CShortPoint() {}
    CShortPoint &operator=(const CShortPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    short m_x;
    short m_y;
};

#endif
