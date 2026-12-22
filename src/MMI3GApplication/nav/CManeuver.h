#ifndef CMANEUVER_H
#define CMANEUVER_H

class CWayTime {
public:
    CWayTime() __asm__("FUN_08213d3c");

private:
    int m_values[7];
};

class CManeuver {
public:
    virtual void init();
    virtual void clear();
    virtual void setTime(const CWayTime &time);

    void setTurn(int turn, int angle, int exit, int roundabout) __asm__("FUN_08222ba4");
    bool isInvalid() __asm__("FUN_082229c4");
    void append(CManeuver *next) __asm__("FUN_08224050");

private:
    int m_values[3];
    int m_angle;
    int m_values2[4];
    int m_turn;
    int m_value3;
    int m_exit;
    int m_values4[27];
    int m_roundabout;
};

#endif
