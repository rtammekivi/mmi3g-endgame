#ifndef CGRMNODEINFO_H
#define CGRMNODEINFO_H

#pragma interface

#include "CHRISegmentId.h"
#include "CNavCoordinate.h"

struct SFieldText {
    int m_data[274];
};

class CGrmNodeOptions {
public:
    void set(int option) __asm__("FUN_0820236c");

private:
    int m_data[10];
};

struct SGrmTourInfo {
    int m_0[3];
    int m_destination;
    int m_id;
    int m_count;
    char m_name[224];
};

class CGrmNodeInfo {
public:
    CGrmNodeInfo(const CHRISegmentId &id);
    ~CGrmNodeInfo();

    enum { eNames = 12, eName = 224 };

    CHRISegmentId m_id;
    int m_28;
    int m_32;
    int m_length;
    int m_40;
    char m_names[eNames][eName];
    int m_2732[5];
    SFieldText m_text;
    int m_isActive;
    short m_flags;
    int m_hasMore;
    int m_3860;
    int m_3864;
    short m_roadType;
    int m_3872[3];
    int m_state;
    int m_3888[11];
    int m_type;
    int m_3936[25];
    SNavPosition m_start;
    int m_4048[6];
    SNavPosition m_destination;
    int m_4084[9];
    unsigned short m_trip;
    int m_4124[360];
    SGrmTourInfo m_tour;
    int m_5812[5];
    CGrmNodeOptions m_options;
    int m_5872[5];
};

int isSelected(const void *selection, int attribute) __asm__("FUN_08202600");

#endif
