#ifndef CROUTEHANDLE_H
#define CROUTEHANDLE_H

#pragma interface

struct SRouteDistance {
    int m_length;
    int m_time;
};

class CRouteHandle {
public:
    void init() __asm__("FUN_08eccc1c");
    void open(int way) __asm__("FUN_08eccb5c");
    void openCurrent() __asm__("FUN_08ecdb84");
    int check() __asm__("FUN_08ecce40");
    int checkWay() __asm__("FUN_08ecc628");
    int time() __asm__("FUN_08ecf7fc");
    int length() __asm__("FUN_08ecf8e8");
    int timeAt(int index) __asm__("FUN_08ecf7c4");
    int twid() __asm__("FUN_08ecd1f8");
    int number() const { return m_number; }
    int distance() __asm__("FUN_08ecf904");
    int index() __asm__("FUN_08eccd98");
    int seekDistance(int distance) __asm__("FUN_08ecfd30");
    int advance(int distance) __asm__("FUN_08ecfb84");
    int seekIndex(int index) __asm__("FUN_08ecccf4");
    int isValid() __asm__("FUN_08ecd214");
    int getLink() __asm__("FUN_08ecd214");
    int getNextLink() __asm__("FUN_08ecd2a8");
    int getLastLink() __asm__("FUN_08ecd180");
    int getOffset() __asm__("FUN_08ecd380");

private:
    int m_number;
    int m_4[5];

public:
    SRouteDistance m_offset;

private:
    int m_32[214];
};

#endif
