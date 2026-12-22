#ifndef CGTRAFFICDELAY_H
#define CGTRAFFICDELAY_H

#pragma interface

#include "CHBString.h"

class CGTrafficDelay {
public:
    CGTrafficDelay();
    CGTrafficDelay(const CHBString &text);
    int distanceDelta() const __asm__("FUN_08338c4c");
    int etaDelta() const __asm__("FUN_08338c60");
    CHBString toString() const __asm__("FUN_08338c9c");
    void parse(const CHBString &text) __asm__("FUN_08338d20");
    int operator==(const CGTrafficDelay &delay) const __asm__("FUN_083390e4");

private:
    unsigned char m_id;
    int m_oldDistance;
    int m_newDistance;
    int m_oldEta;
    int m_newEta;
    unsigned char m_number;
    unsigned short m_location;
    int m_messageId;
};

#endif
