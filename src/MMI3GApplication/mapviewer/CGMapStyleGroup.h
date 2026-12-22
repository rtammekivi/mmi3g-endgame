#ifndef CGMAPSTYLEGROUP_H
#define CGMAPSTYLEGROUP_H

class CGMapStyleRange {
public:
    ~CGMapStyleRange();

    char m_value[22];
};

class CGMapStyleColor {
public:
    ~CGMapStyleColor();

    char m_value[2];
};

struct CGMapStyleEntry {
    int m_id[2];
    CGMapStyleRange m_range;
    CGMapStyleColor m_color;
};

class CGMapStyleGroup {
public:
    void construct() __asm__("FUN_09336a00");

    char m_head[96];
    CGMapStyleEntry m_entries[2];
};

#endif
