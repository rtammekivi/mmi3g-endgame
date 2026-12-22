#ifndef CGIZMANEUVERARRAY_H
#define CGIZMANEUVERARRAY_H

class CHBByteArray;

struct CGManeuverPosition {
    int m_x;
    int m_y;
};

struct CGManeuver {
    CGManeuver();

    unsigned short m_id;
    CGManeuverPosition m_positions[4];
    unsigned short m_24;
    int m_distanceToNext;
    unsigned short m_2c;
    unsigned m_flags;
    int m_34;
    unsigned char m_38;
};

class CGIZManeuverArray {
public:
    CGIZManeuverArray();
    void load(const CHBByteArray &data) __asm__("FUN_08d566e8");
    int contains(unsigned short id) const __asm__("FUN_08d56644");

private:
    enum { Capacity = 10 };

    unsigned char m_count;
    CGManeuver m_maneuvers[Capacity];
    int m_25c;
};

#endif
