#ifndef CGDBELEMENTPOINTREADER_H
#define CGDBELEMENTPOINTREADER_H

#pragma interface

#include "CGdbTileAccessor.h"

class CGdbElementPointReader {
public:
    CGdbElementPointReader(const SGdbTileHeader *header);
    ~CGdbElementPointReader();
    void open(const SGdbTileElement *element) __asm__("FUN_09253294");
    void skipPoints(int count) __asm__("FUN_092515d4");
    void restart() __asm__("FUN_09250eac");
    int nextRawPoint(int &x, int &y) __asm__("FUN_09251290");
    int nextPoint(int &x, int &y) __asm__("FUN_0925113c");
    int getEdge() const __asm__("FUN_09251ce0");
    int isStart() const { return m_state <= 4; }

    short getAngle() const { return m_angle; }

    int m_0[28];
    short m_112;
    short m_angle;
    int m_firstEdge;
    int m_secondEdge;
    int m_124[2];
    int m_state;
    int m_136[2];
};

#endif
