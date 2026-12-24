#ifndef CGDBCONTENTPOINTITERATOR_H
#define CGDBCONTENTPOINTITERATOR_H

#include "CBlockIterator.h"

#pragma interface

struct SGdbTileElement;
struct SGdbTileHeader;

struct SGdbTileCorner {
    void clear()
    {
        m_x = 0;
        m_y = 0;
    }

    int m_x;
    int m_y;
};

enum EPointExtra { PointExtra_None, PointExtra_Angle, PointExtra_Edges, PointExtra_EdgesOfFace, PointExtra_Face };

class CGdbContentPointIterator : public CBlockIterator {
public:
    CGdbContentPointIterator();
    static int get_lbits(const unsigned char *data, int position, int count) __asm__("FUN_09250d54");
    void setElement(const SGdbTileElement *element) __asm__("FUN_09253294");
    void open(const SGdbTileHeader *header) __asm__("FUN_09253334");
    void close() __asm__("FUN_09253418");
    void setPoints(unsigned type, unsigned offset, unsigned count, char heightFormat, int hasHeights, int isFace)
        __asm__("FUN_092526f0");
    void start() __asm__("FUN_09250f4c");
    void reset() __asm__("FUN_09250eac");
    int readExtra() __asm__("FUN_09250f64");
    void nextTriangleState(int edge) __asm__("FUN_09251044");
    int nextPointAbs(int &x, int &y) __asm__("FUN_0925113c");
    int nextPoint(int &x, int &y) __asm__("FUN_09251290");
    void skipExtras(int count) __asm__("FUN_09251530");
    void skipPoints(int count) __asm__("FUN_092515d4");
    int getAverageExtra() const __asm__("FUN_092513b4");
    void calculateBounds() __asm__("FUN_09251be8");
    void readPackedPoint(int &x, int &y) __asm__("FUN_0925183c");
    void readPackedPointWithEdges(int &x, int &y) __asm__("FUN_092518a0");
    void readPackedStep(int &x, int &y) __asm__("FUN_092519a0");
    void readPackedStepWithEdges(int &x, int &y) __asm__("FUN_09251a74");

private:
    typedef void (*ReadFunction)(void *iterator, int &x, int &y);

    typedef void (CGdbContentPointIterator::*ReadMember)(int &x, int &y);

    struct SReader {
        int m_function;
        int m_offset;
    };

    static const SReader s_stepReader __asm__("d_099f5024");
    static const SReader s_firstStepReader __asm__("d_099f502c");
    static const SReader s_stepReaderWithEdges __asm__("d_099f5034");
    static const SReader s_firstStepReaderWithEdges __asm__("d_099f503c");
    static const SReader s_noReader __asm__("d_099f5328");
    static const ReadMember s_noMember __asm__("d_099f5328");
    static const ReadMember s_firstStep __asm__("d_099f502c");
    static const ReadMember s_firstStepWithEdges __asm__("d_099f503c");
    static const ReadMember s_reader8 __asm__("d_099f5330");
    static const ReadMember s_reader12 __asm__("d_099f5338");
    static const ReadMember s_reader16 __asm__("d_099f5340");
    static const ReadMember s_reader24 __asm__("d_099f5348");
    static const ReadMember s_reader32 __asm__("d_099f5350");
    static const ReadMember s_pointReaderWithEdges __asm__("d_099f53c8");
    static const ReadMember s_twoPointReader __asm__("d_099f5404");
    static const ReadMember s_pointReader __asm__("d_099f5448");

    static int isSet(const unsigned char *bits, int position)
    {
        return (bits[position >> 3] & (128 >> (position & 7))) != 0;
    }

    int m_8;
    char m_12;
    int m_16;
    unsigned char m_pointBits;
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
    unsigned char m_64;
    unsigned char m_firstBit;
    unsigned char m_xBits;
    unsigned char m_yBits;
    unsigned char m_68;
    int m_xBase;
    int m_yBase;
    SGdbTileCorner m_lowerLeft;
    SGdbTileCorner m_upperRight;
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
    union {
        SReader m_reader;
        ReadMember m_readMember;
    };
};

#define READ_POINT(x, y) \
    do { \
        ReadFunction function; \
        if (m_reader.m_function & 1) \
            function = *reinterpret_cast<ReadFunction *>(*reinterpret_cast<char **>(reinterpret_cast<char *>(this) + m_reader.m_offset) + m_reader.m_function - 1); \
        else \
            function = reinterpret_cast<ReadFunction>(m_reader.m_function); \
        function(reinterpret_cast<char *>(this) + m_reader.m_offset, x, y); \
    } while (0)

#endif
