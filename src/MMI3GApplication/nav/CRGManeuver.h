#ifndef CRGMANEUVER_H
#define CRGMANEUVER_H

struct CRGWayRef {
    int m_0;
    int m_index;
    int m_flags;
    char m_pad12[44 - 12];
    int m_44;
    int m_48;
    int m_offset;
};

struct CRGWayEnd {
    int m_44;
    bool m_hasIntersectionZoom;
    char m_pad5[8 - 5];
    int m_offset;
};

struct CRGPair {
    int m_a;
    int m_b;
};

struct CRGPosition {
    CRGPosition();

    int m_link;
    int m_offset;
};

struct CRGManPos {
    char m_pad[36];

    union {
        CRGPair m_pair;
        short m_heading;
        struct {
            char m_reserved[3];
            signed char m_curvature;
        } m_shape;
    };
};

struct CRGTurnEntry {
    short m_angle;
    bool m_isRight;
};

class CRGTurnList {
public:
    void clear() __asm__("FUN_0828b182");
    CRGTurnEntry *at(int index) __asm__("FUN_0828ccec");

    char m_data[0x278 - 0x130];
};

struct CRGManInfo {
    int m_distance;
    int m_length;
    int m_flags;
    int m_nextFlags;
    CRGPair m_pair;
    int m_kombi;
    int m_action;
    int m_32;
};

class CRGManFlags {
public:
    void set(unsigned char flags) __asm__("FUN_0828b5d4");
    void clear(unsigned char flags) __asm__("FUN_0828b84c");

    unsigned char m_flags;
};

class CRGJunctionName {
public:
    int isEqual(CRGJunctionName *other) __asm__("FUN_08296634");
    int isValid() __asm__("FUN_08296618");
    void markAsPassed() __asm__("FUN_082966cc");

    char m_data[0x104];
};

class CRGManeuver {
public:
    void getManInfoKombiAndAction(int &kombi, int &action) __asm__("FUN_0828bf60");
    void getManInfo(int &position, CRGManInfo &info) __asm__("FUN_0828c068");
    int isLast() __asm__("FUN_0828b5bc");
    bool isValid() __asm__("FUN_0821e930");
    void initBase() __asm__("FUN_08295c04");
    CRGManFlags *getFlags() __asm__("FUN_0828c430");
    int isMotorwayExit() __asm__("FUN_0828b38c");
    int hasLanes() __asm__("FUN_0828b3a6");
    int hasSignPost() __asm__("FUN_0828b474");
    int hasJunctionView() __asm__("FUN_0828b3be");
    void clear() __asm__("FUN_0828b8ec");
    void *getShownName() __asm__("FUN_0828bd18");
    int isOtherName() __asm__("FUN_0828bca8");
    bool isPlainTurn() __asm__("FUN_0828b498");
    bool isWaypoint() __asm__("FUN_0828b630");
    bool isStraightOn() __asm__("FUN_0828b668");
    int getPriority() __asm__("FUN_0828b6ec");
    bool isWithoutTurn() __asm__("FUN_0828b7a8");
    bool isFarFromLast() __asm__("FUN_0828b814");
    void setPreview(const int &distance) __asm__("FUN_0828b864");
    int distanceTo(CRGManeuver *const next) __asm__("FUN_0828be7c");
    int remainingDistance(int toNext) __asm__("FUN_0828bed4");
    CRGPosition getVector() __asm__("FUN_0828b3fc");
    int getArrow(int isSimple, int isSpecial) __asm__("FUN_0828c164");

    char m_pad0[20];
    CRGManFlags m_flags;
    char m_pad21[24 - 21];
    char m_point[24];
    char m_junction[0xfc - 48];
    CRGManPos m_pos;
    char m_pad128[0x130 - 0xfc - sizeof(CRGManPos)];
    CRGTurnList m_turns;
    int m_guidance;
    int m_state;
    int m_pad280;
    int m_distance;
    char m_pad288[0x294 - 0x288];
    short m_id;
    signed char m_kombiArrow;
    char m_kombiArrowAlt;
    char m_pad298[0x5e0 - 0x298];
    unsigned int m_actionType;
    int m_isCrossing;
    int m_direction;
    int m_sharpness;
    unsigned int m_junctionType;
    short m_turnNumber;
    short m_exit;
    short m_exits;
    char m_pad5fa[0x5fc - 0x5fa];
    int m_nameKind;
    CRGJunctionName m_name;
    int m_shownName[3];
    int m_nameState[2];
    CRGJunctionName m_otherName;
    int m_otherNameKind;
    char m_lanes[0xca8 - 0x820];
    CRGWayEnd m_way;
    int m_wayEndIndex;
    char m_padcb8[0xcc0 - 0xcb8];
    int m_wayFlags;
    int m_x;
    int m_y;
    char m_padccc[0xcd4 - 0xccc];
    unsigned int m_wayKind : 7;
    unsigned int m_isNamedWay : 1;
    unsigned int m_wayRest : 24;
    char m_padcd8[0xcf4 - 0xcd8];
    short m_heading;
    char m_wayEnd;
    char m_padcf7[0xcf8 - 0xcf7];
    int m_position;
    CRGWayRef m_nextWay;
    char m_padd34[0xd38 - 0xcfc - sizeof(CRGWayRef)];
    short m_nextHeading;
    char m_nextWayEnd;
    char m_padd3b;
    CRGPair m_vector;
    int m_viaPosition;
};

#endif
