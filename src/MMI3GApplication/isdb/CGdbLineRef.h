#ifndef CGDBLINEREF_H
#define CGDBLINEREF_H

#pragma interface

class CGdbLineRef {
public:
    int isGdbLineReference() const { return (m_flags >> 1 ^ 1) & 1; }
    unsigned short getElementIndex() const __asm__("FUN_08cb0f2c");
    short getFirstPoint() const __asm__("FUN_08cb0fac");
    short getLastPoint() const __asm__("FUN_08cb1028");

private:
    int m_tileId;
    unsigned short m_elementIndex;
    short m_firstPoint;
    short m_lastPoint;
    short m_10;
    short m_12;
    unsigned char m_flags;
};

#endif
