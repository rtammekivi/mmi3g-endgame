#ifndef CWAY_H
#define CWAY_H

#include "CWayPosition.h"

class CWayData {
public:
    void clear() __asm__("FUN_08eccc1c");
    void setCurrent() __asm__("FUN_08ecdb84");
    int load() __asm__("FUN_08ecce40");
    void setName(const char *name) __asm__("FUN_08eccb5c");
    int search() __asm__("FUN_08ecc628");

private:
    char m_data[888];
};

struct CTripDefinition {
    struct CSegment {
        int m_country;
        int m_values[3];
    };

    int m_segmentCount;
    int m_currentSegment;
    int m_state;
    int m_nextSegment;
    int m_values[2];
    CSegment m_segments[60];
    int m_end;
};

class CWayInfoData {
public:
    int isLoaded() __asm__("FUN_082282be");
    int getLength() __asm__("FUN_082282ce");
    int getDirection() __asm__("FUN_082282e6");
    const CWayPosition &getEnd() __asm__("FUN_08228370");
    const CWayPosition &getStart() __asm__("FUN_08228382");
    int getAlternative() __asm__("FUN_08228394");
};

struct CWayEnds {
    int m_values[3];
    CWayPosition m_start;
    CWayPosition m_end;
};

class CWay;

class CWayInfo {
public:
    void apply(CWay *way, const CWayData *data) __asm__("FUN_082283e4");
    CWayInfoData *getData() __asm__("FUN_0822843c");
    const CWayEnds &getEnds() __asm__("FUN_08220926");
    void clear() __asm__("FUN_0822b638");
};

class CWayTime {
public:
    void clear() __asm__("FUN_08213cfc");

private:
    int m_values[7];
};

struct WayFlags {
    unsigned int m_valid : 1;
    unsigned int m_blocked : 1;
};

class CWayElement;

class CWay {
public:
    void clearWayId() __asm__("FUN_08228630");
    void setWayId(int wayId, int type) __asm__("FUN_08228784");
    void setSegment(int trip, int segment, int type) __asm__("FUN_08228818");
    bool getWay(CWayData *way) __asm__("FUN_0822889c");
    bool getTripDefinition(CTripDefinition *trip) __asm__("FUN_0822896c");
    bool isCurrentSegment() __asm__("FUN_08228a5c");
    bool isBlocked() __asm__("FUN_08228ad4");
    bool updateLength(int *directionChanged) __asm__("FUN_08228b0c");
    int getCountry() __asm__("FUN_08228d88");
    bool isMinorRoad() __asm__("FUN_08228dfc");
    bool isMainRoad() __asm__("FUN_08228e30");
    void loadInfo() __asm__("FUN_08228eac");
    bool getStart(CWayPosition *start) __asm__("FUN_08228f04");
    bool getPositions(CWayPosition *start, CWayPosition *end, int *length, int &direction) __asm__("FUN_08228fb8");
    void update() __asm__("FUN_082290f4");
    bool getSegmentStart(const CTripDefinition &trip, CWayPosition *start, int *id) __asm__("FUN_0822919c");
    bool getTripStart(CWayPosition *start, int *id) __asm__("FUN_08229208");
    void getEnds(CWayPosition *start, CWayPosition *end) __asm__("FUN_0822925c");
    int getLengthLimit() __asm__("FUN_08229328");
    long getLength() __asm__("FUN_08229394");

    const CWayElement *getElement() __asm__("FUN_082289e4");
    bool isTripSegment() __asm__("FUN_08228ddc");
    bool isAreaWay() __asm__("FUN_082284e0");
    void clearLength() __asm__("FUN_082284f8");
    void setInfo(const CWayData *way) __asm__("FUN_08228540");
    void setLength(int length, int direction) __asm__("FUN_0822868c");
    void setId(int id) __asm__("FUN_0822871c");

private:
    int m_trip;
    int m_segment;
    int m_wayId;
    int m_length;
    int m_direction;
    char m_name[16];
    int m_tripState;
    int m_state;
    int m_kind;
    short m_type;
    char m_reserved[14];
    int m_flags;
    int m_reserved2;
    CWayTime m_start;
    CWayTime m_end;
    CWayInfo m_info;
};

#endif
