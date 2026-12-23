#ifndef CGDBCONTENTPOINTITERATOR_H
#define CGDBCONTENTPOINTITERATOR_H

#include "CBlockIterator.h"

#pragma interface

enum EPointExtra { PointExtra_None, PointExtra_Angle, PointExtra_Edges, PointExtra_EdgesOfFace, PointExtra_Face };

class CGdbContentPointIterator : public CBlockIterator {
public:
    CGdbContentPointIterator();
    static int get_lbits(const unsigned char *data, int position, int count) __asm__("FUN_09250d54");
    void reset() __asm__("FUN_09250eac");
    int readExtra() __asm__("FUN_09250f64");
    void nextTriangleState(int edge) __asm__("FUN_09251044");
    int nextPointAbs(int &x, int &y) __asm__("FUN_0925113c");
    int nextPoint(int &x, int &y) __asm__("FUN_09251290");
    void skipExtras(int count) __asm__("FUN_09251530");
    int skipPoints(int count) __asm__("FUN_092515d4");
    void calculateBounds() __asm__("FUN_09251be8");
    void readPackedPoint(int &x, int &y) __asm__("FUN_0925183c");
    void readPackedPointWithEdges(int &x, int &y) __asm__("FUN_092518a0");
    void readPackedStep(int &x, int &y) __asm__("FUN_092519a0");
    void readPackedStepWithEdges(int &x, int &y) __asm__("FUN_09251a74");

private:
    typedef void (*ReadFunction)(void *iterator, int &x, int &y);

    struct SReader {
        int m_function;
        int m_offset;
    };

    static int isSet(const unsigned char *bits, int position)
    {
        return (bits[position >> 3] & (128 >> (position & 7))) != 0;
    }

    int m_8;
    int m_12;
    int m_16;
    short m_20;
    short m_shift;
    int m_xOffset;
    int m_yOffset;
    int m_32;
    int m_36;
    unsigned short m_pointAmount;
    const unsigned char *m_points;
    const unsigned char *m_extras;
    unsigned char m_extraBits;
    unsigned char m_extraMask;
    unsigned char m_extraSign;
    char m_extraKind;
    short m_56;
    unsigned short m_pointSize;
    const unsigned char *m_bits;
    char m_64;
    unsigned char m_firstBit;
    unsigned char m_xBits;
    unsigned char m_yBits;
    int m_68;
    int m_xBase;
    int m_yBase;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_pointIndex;
    int m_position;
    const unsigned char *m_nextExtra;
    int m_hasAngle;
    unsigned char m_extraByte;
    signed char m_extraRest;
    short m_angle;
    int m_firstEdge;
    int m_secondEdge;
    int m_x;
    int m_y;
    int m_triangleState;
    SReader m_reader;
};

#endif
