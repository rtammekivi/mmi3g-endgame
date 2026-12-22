#ifndef CGIZMANEUVERARRAY_H
#define CGIZMANEUVERARRAY_H

struct CGManeuver {
    CGManeuver();

    unsigned short m_id;
    int m_4[8];
    unsigned short m_24;
    int m_28;
    unsigned short m_2c;
    int m_30[2];
    unsigned char m_38;
};

class CGIZManeuverArray {
public:
    CGIZManeuverArray();
    int contains(unsigned short id) const __asm__("FUN_08d56644");

private:
    enum { Capacity = 10 };

    unsigned char m_count;
    CGManeuver m_maneuvers[Capacity];
    int m_25c;
};

#endif
