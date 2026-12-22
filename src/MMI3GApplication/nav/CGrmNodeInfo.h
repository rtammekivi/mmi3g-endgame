#ifndef CGRMNODEINFO_H
#define CGRMNODEINFO_H

#pragma interface

#include "CHRISegmentId.h"
#include "CNavCoordinate.h"
#include "CNavRectangle.h"

struct SFieldText {
    int m_data[274];
};

class CGrmNodeOptions {
public:
    void set(int option) __asm__("FUN_0820236c");

private:
    int m_data[10];
};

class CTmcTexts;

struct SGrmTourInfo {
    int m_0[2];
    const CTmcTexts *m_texts;
    int m_destination;
    int m_id;
    int m_count;
    char m_name[224];
};

class CGrmNodeInfo {
public:
    CGrmNodeInfo(const CHRISegmentId &id);
    ~CGrmNodeInfo();

    enum { eNames = 8, eName = 224, eDirection = 244 };
    enum { eTwidDirection = 1, eTwidId = ~0x8001 };

    int start() const { return m_28; }
    int end() const { return m_32; }
    int length() const { return m_length; }
    short flags() const { return m_flags; }
    short roadType() const { return m_roadType; }
    int startTime() const { return m_startTime; }
    int endTime() const { return m_endTime; }
    char side() const { return m_side; }
    int timeZone() const { return m_timeZone; }
    int value3916() const { return m_3916; }
    int value3920() const { return m_3920; }
    int startType() const { return m_startType; }
    int endType() const { return m_endType; }
    int type() const { return m_type; }
    int junctionDistance() const { return m_junctionDistance; }
    int maneuverDistance() const { return m_maneuverDistance; }
    int country() const { return m_country; }
    int region() const { return m_region; }
    short trip() const { return m_trip; }
    int tourKind() const { return m_tourKind; }

    CHRISegmentId m_id;
    int m_28;
    int m_32;
    int m_length;
    int m_40;
    char m_names[eNames][eName];
    char m_street[eName];
    char m_direction[eDirection];
    char m_exit[eName];
    char m_sign[eName];
    SFieldText m_text;
    int m_isActive;
    short m_flags;
    int m_hasMore;
    int m_3860;
    int m_3864;
    short m_roadType;
    int m_startTime;
    int m_endTime;
    char m_side;
    int m_state;
    CNavRectangle m_bounds;
    int m_timeZone;
    int m_3916;
    int m_3920;
    int m_startType;
    int m_endType;
    int m_type;
    int m_junctionDistance;
    int m_maneuverDistance;
    CHRISegmentId m_previous;
    CHRISegmentId m_next;
    int m_4000;
    CNavRectangle m_routeBounds;
    int m_country;
    int m_region;
    SNavPosition m_start;
    SNavPosition m_4048;
    SNavPosition m_4060;
    SNavPosition m_destination;
    SNavPosition m_4084;
    SNavPosition m_4096;
    SNavPosition m_4108;
    unsigned short m_trip;
    int m_4124;
    int m_4128;
    int m_4132;
    char m_roadAttribute;
    int m_4140[4];
    int m_tourKind;
    int m_maneuver[98];
    int m_4552[253];
    SGrmTourInfo m_tour;
    int m_5812[5];
    CGrmNodeOptions m_options;
    int m_5872[3];
    int m_entryTwid;
    int m_exitTwid;
};

int isSelected(const void *selection, int attribute) __asm__("FUN_08202600");

#endif
