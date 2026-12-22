#ifndef CMANEUVER_H
#define CMANEUVER_H

struct CManeuverTurn {
    CManeuverTurn();

    int m_values[3];
    int m_angle;
    int m_values2[3];
};

class CManeuverWay {
public:
    CManeuverWay();
    void clear() __asm__("FUN_08227304");

private:
    int m_values[12];
};

class CManeuverWays {
public:
    CManeuverWays();
    unsigned int getCount() __asm__("FUN_0820f234");
    CManeuverWay *getWay(unsigned int index) __asm__("FUN_082226c8");

private:
    int m_values[97];
};

class CManeuverRoads {
public:
    CManeuverRoads();
    void clear() __asm__("FUN_082099e0");

private:
    int m_values[6];
};

class CManeuverSigns {
public:
    CManeuverSigns();
    void clear() __asm__("FUN_08229728");

private:
    int m_values[4];
};

struct CTrailPosition;

class CManeuverPoint {
public:
    CManeuverPoint();
    CManeuverPoint(const CTrailPosition &position);
    void clear() __asm__("FUN_08208248");

private:
    int m_values[3];
};

class CManeuverText {
public:
    CManeuverText();
    ~CManeuverText();
    void clear() __asm__("FUN_082202b4");

private:
    int m_values[8];
};

class CManeuverRoad;

class CManeuver {
public:
    CManeuver(const CManeuverTurn &turn = CManeuverTurn());
    ~CManeuver();

    virtual void init();
    virtual void clear();
    virtual void setTime(const CManeuverTurn &turn);

    void reset(const CManeuverTurn &turn) __asm__("FUN_082226f8");
    void setTurn(int turn, int angle, int exit, int roundabout) __asm__("FUN_08222ba4");
    int isValid() __asm__("FUN_082229b0");
    int getOtherWay() __asm__("FUN_08220840");
    CManeuverRoad &getRoad() __asm__("FUN_0821e95c");
    bool isInvalid() __asm__("FUN_082229c4");
    void setWay(char type, int distance, const CManeuverPoint &previous, const CManeuverPoint &next,
                const CManeuverPoint &current, int lane, int hasStarted) __asm__("FUN_08222ac0");
    void setLength(int length) __asm__("FUN_0821bf7a");
    void setLast(int isLast) __asm__("FUN_0821bf68");
    void append(CManeuver *next) __asm__("FUN_08224050");
    void clearLinks() __asm__("FUN_082226e0");

private:
    CManeuverTurn m_info;
    int m_flags;
    int m_turn;
    int m_direction;
    int m_exit;
    CManeuverWay m_way;
    CManeuverWay m_nextWay;
    int m_distance;
    short m_type;
    int m_side;
    int m_roundabout;
    int m_lane;
    int m_sign;
    int m_warning;
    CManeuverRoads m_roads;
    CManeuverSigns m_signs;
    CManeuverPoint m_point;
    CManeuverPoint m_nextPoint;
    int m_length;
    int m_time;
    CManeuverWays m_ways;
    CManeuverText m_text;
    char m_details[3368];
};

#endif
