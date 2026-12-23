#ifndef CGDBCOORDINATERECTSET_H
#define CGDBCOORDINATERECTSET_H

struct SGdbCoordinateRect {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CGdbCoordinateRectSet {
public:
    void add(int xMin, int yMin, int xMax, int yMax) __asm__("FUN_08cae910");

private:
    SGdbCoordinateRect m_bounds;
    int m_count;
    int m_capacity;
    SGdbCoordinateRect *m_rects;
};

#endif
