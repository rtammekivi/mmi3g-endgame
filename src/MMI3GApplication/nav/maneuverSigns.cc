/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN5CTwidC1Ev=0x082866dc _ZN10CRGSegInfoC1ERK5CTwid=0x082964e4 _ZN10CRGSegInfoC1ERK5CTwidh=0x082962b0 _ZN9CRouteIdsC1Ev=0x0829130c _ZN9CRouteIdsD1Ev=0x08290834 _ZN11CSignFinderC1EP12CRGRouteList=0x0828c4ec */
#include "CRGRouteList.h"
#include "CRGSegInfo.h"
#include "rgTrace.h"
#include "segmentPosition.h"

struct SLanguage;

struct SSignPostEntry {
    unsigned char m_direction;
    unsigned char m_kind;
    int m_name;
    char m_text[224];
};

struct SSignPost {
    int m_0;
    char m_exit[224];
    char m_isNumber;
    short m_count;
    SSignPostEntry m_entries[4];
};

struct STurnShape {
    char m_0[69];
    char m_isStraight;
    char m_70[7];
    char m_isOnRoad;
};

struct STurnAngle {
    char m_0[36];
    short m_angle;
    char m_38;
    signed char m_clock;
};

struct SWayName {
    CTwid m_twid;
    char m_kind;
};

struct SManeuver {
    char m_0[252];
    STurnAngle m_turn;
    char m_292[368];
    short m_id;
    char m_662[842];
    unsigned int m_kind;
    int m_1508;
    int m_side;
    int m_1516[5];
    CRGSegInfo m_next;
    int m_1792;
    SWayName m_way;
    int m_1808[2];
    CRGSegInfo m_previous;
    int m_2072[2];
    SSignPost m_signPost;
    int m_3240[2];
    int m_first;
    int m_3252[3];
    SSegmentPart m_from;
    int m_3320[2];
    int m_last;
    SSegmentPart m_to;
    CTwid m_vector;
};

class CRouteIds {
public:
    CRouteIds();
    ~CRouteIds();

    int m_0[33];
};

class CSignFinder {
public:
    CSignFinder(CRGRouteList *list);

    int search(const CRouteIds *ids) __asm__("FUN_082c3908");
    int read(int twid, int index, SSignPost *signPost, int kind) __asm__("FUN_082c379c");

    char m_0[32952];
};

class CStreetName {
public:
    void init(int kind, SLanguage *language) __asm__("FUN_08edcf18");
    int read(char *name, int size, int street, const char *separator, char *code) __asm__("FUN_08edd7e0");

    int m_0[2];
};

class CStreetArea {
public:
    void init(const SSegmentPart *part) __asm__("FUN_082c2ecc");
    int value() const __asm__("FUN_082c2f3c");

    int m_0;
};

enum { SOURCE_UNKNOWN, SOURCE_OLD, SOURCE_NEW };
enum { DIRECTION_STRAIGHT = 4, KIND_EXIT = 7, SIDE_LEFT = 1, SIDE_RIGHT = 2 };

extern const char s_unknownAction[] __asm__("s_0945c020");
extern const char s_error[] __asm__("s_0945c044");
extern const char s_separator[] __asm__("s_0945c070");
extern const char s_new[] __asm__("s_0945c074");
extern const char s_old[] __asm__("s_0945c078");
extern const char s_unknown[] __asm__("s_0945c07c");
extern const char s_result[] __asm__("s_0945c084");
extern const char s_entry[] __asm__("s_0945c0cc");

extern "C" int strcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
char *appendText(char *target, const char *text) __asm__("FUN_0804a8ec");
CRGRouteList *routeList() __asm__("FUN_0829908c");
SLanguage *currentLanguage() __asm__("FUN_08edb268");
int isLast(const SManeuver *maneuver) __asm__("FUN_0828b5bc");
int roadCategoryCode(CRGSegInfo *segment, int isExit) __asm__("FUN_082969c8");
const CTwid *nameTwid(const SWayName *name) __asm__("FUN_0828b2d8");
int isPassable(CRGRouteList *list, int index) __asm__("FUN_082985bc");
int hasSigns(CRGRouteList *list, int index) __asm__("FUN_082982cc");

class CManeuverSigns {
public:
    void setSigns(const STurnShape *crossing, SManeuver *maneuver) __asm__("FUN_082915cc");
    short readSignPost(int street, SSignPost *signPost, int direction, int kind) __asm__("FUN_08290d84");

    CRGRouteList *m_list;
    int m_4[756];
    int m_source;
};

static inline int isReversed(const SSegmentPart &part)
{
    return *(const int *)&part.m_24[4] & 0x100;
}

static inline int isMissing(const CRGSegInfo &info)
{
    return !info.m_twid.m_id || !info.m_valid;
}

static inline unsigned char partFlags(const SSegmentPart &part)
{
    return part.m_24[4];
}

static inline int signDirection(const STurnShape *crossing, const SManeuver *maneuver)
{
    if (crossing && crossing->m_isStraight)
        return DIRECTION_STRAIGHT;
    const STurnAngle *turn = &maneuver->m_turn;
    int value;
    if (turn->m_clock >= 0) {
        value = turn->m_clock;
        if (isReversed(maneuver->m_from))
            value = 100 - value;
        if (value <= 18)
            return 5;
        if (value <= 31)
            return 6;
        if (value <= 43)
            return 7;
        if (value <= 56)
            return 0;
        if (value <= 68)
            return 1;
        if (value <= 81)
            return 2;
        return value <= 93 ? 3 : 4;
    }
    if (maneuver->m_side == SIDE_LEFT) {
        value = -turn->m_angle;
        if (value <= 59)
            return 7;
        return value <= 120 ? 6 : 5;
    }
    if (maneuver->m_side == SIDE_RIGHT) {
        value = turn->m_angle;
        if (value <= 59)
            return 1;
        return value <= 120 ? 2 : 3;
    }
    return 0;
}

void CManeuverSigns::setSigns(const STurnShape *crossing, SManeuver *maneuver)
{
    if (!maneuver || isLast(maneuver))
        return;
    SSignPost *signPost = &maneuver->m_signPost;
    switch (maneuver->m_kind) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 12:
    case 13:
    case 16:
    case 19:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        return;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 14:
    case 15:
    case 17:
    case 18:
    case 20:
    case 21:
    case 22:
        break;
    default:
        rgTrace(&traceSpeech, s_unknownAction, maneuver->m_kind);
        return;
    }
    int i;
    int direction = signDirection(crossing, maneuver);
    if (maneuver->m_to.m_twid && isMissing(maneuver->m_next)) {
        CTwid twid;
        if (maneuver->m_vector.m_id) {
            twid = maneuver->m_vector;
        } else {
            twid.m_id = maneuver->m_to.m_twid;
            twid.m_direction = maneuver->m_last;
        }
        CRGSegInfo info(twid);
        maneuver->m_next = info;
    }
    int isExit = maneuver->m_kind == KIND_EXIT;
    int kind = roadCategoryCode(&maneuver->m_next, isExit);
    if (maneuver->m_from.m_twid && isMissing(maneuver->m_previous)) {
        CTwid twid;
        twid.m_id = maneuver->m_from.m_twid;
        twid.m_direction = maneuver->m_first;
        CRGSegInfo info(twid);
        maneuver->m_previous = info;
    }
    if (nameTwid(&maneuver->m_way)->m_id) {
        CRGSegInfo info(*nameTwid(&maneuver->m_way), (unsigned char)maneuver->m_to.m_24[4]);
        maneuver->m_way.m_kind = roadCategoryCode(&info, isExit);
    }
    if (signPost->m_count <= 3)
        signPost->m_entries[signPost->m_count].m_kind = kind;
    CSignFinder finder(routeList());
    if (!m_source) {
        CRouteIds ids;
        m_list->copyIds(maneuver->m_first, maneuver->m_last, &ids);
        m_source = finder.search(&ids);
        signPost->m_count = 0;
    }
    switch (m_source) {
    case SOURCE_NEW:
        if (!finder.read(maneuver->m_from.m_twid, maneuver->m_first, signPost, kind))
            rgTrace(&traceInfo, s_error, maneuver->m_from.m_twid, maneuver->m_id);
        break;
    case SOURCE_OLD: {
        int last = maneuver->m_last;
        if (last - maneuver->m_first > 1) {
            for (int index = last; index > maneuver->m_first; index--) {
                signPost->m_count = 0;
                int street = m_list->streetId(index);
                if (crossing->m_isOnRoad && isPassable(m_list, index))
                    break;
                if (hasSigns(m_list, index) && readSignPost(street, signPost, direction, kind))
                    break;
            }
        }
        if (!signPost->m_count) {
            readSignPost(maneuver->m_to.m_twid, signPost, direction, kind);
            if (signPost->m_count) {
                char text[256];
                text[0] = 0;
                for (i = 0; i < signPost->m_count; i++) {
                    if (i)
                        appendText(text, s_separator);
                    appendText(text, signPost->m_entries[i].m_text);
                }
                char name[224];
                char code[48];
                CStreetName street;
                street.init(3, currentLanguage());
                if (street.read(name, sizeof(name), m_list->streetId(maneuver->m_last), s_separator, code))
                    name[0] = 0;
                i = strcmp(text, name);
                if (!i)
                    signPost->m_count = 0;
            }
        }
        break;
    }
    }
    CStreetArea area;
    area.init(&maneuver->m_from);
    signPost->m_0 = area.value();
    rgTrace(&traceInfo, s_result, signPost->m_entries[0].m_kind, signPost->m_exit, maneuver->m_id,
            m_source == SOURCE_NEW ? s_new : m_source == SOURCE_OLD ? s_old : s_unknown, maneuver->m_from.m_twid);
    for (i = 0; i < signPost->m_count; i++)
        rgTrace(&traceInfo, s_entry, i, signPost->m_entries[i].m_text, signPost->m_entries[i].m_direction);
}
