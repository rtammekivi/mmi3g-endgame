#ifndef NAV_NAVPOINT_H
#define NAV_NAVPOINT_H

struct SNavPoint {
    int m_x;
    int m_y;
    int m_z;
};

class CNavPoint : public SNavPoint {
public:
    CNavPoint();
    CNavPoint(const SNavPoint &other);

    void move(const SNavPoint &target, int heading) __asm__("FUN_082c3218");
};

#endif
