#ifndef SSENSORDATA_H
#define SSENSORDATA_H

struct SSensorData {
    void clear() __asm__("FUN_08eef2b0");

    unsigned short m_time;
    short m_2;
    int m_number;
    short m_clock;
    short m_direction;
    int m_way;
    short m_heading;
    float m_20;
    float m_24;
    float m_28;
    float m_32;
    float m_speed;
    float m_40;
    float m_44;
    float m_48;
    float m_52;
    float m_y;
    float m_x;
    float m_64;
    float m_68;
    float m_72;
    float m_76;
};

#endif
