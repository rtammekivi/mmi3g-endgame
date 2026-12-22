#ifndef CROUTEHANDLE_H
#define CROUTEHANDLE_H

#pragma interface

class CRouteHandle {
public:
    int number() const { return m_number; }
    int distance() __asm__("FUN_08ecf904");
    int index() __asm__("FUN_08eccd98");
    int seekDistance(int distance) __asm__("FUN_08ecfd30");
    int advance(int distance) __asm__("FUN_08ecfb84");
    int seekIndex(int index) __asm__("FUN_08ecccf4");
    int isValid() __asm__("FUN_08ecd214");

private:
    int m_number;
    int m_data[221];
};

#endif
