#ifndef CG3DJVSEGMENTBASE_H
#define CG3DJVSEGMENTBASE_H

#pragma interface

#include "CG3dJVScene.h"
#include "CGLineStipple.h"

class CGMapSymbolicJVStyleDB;

class CG3dJVLaneState {
public:
    CG3dJVLaneState() : m_percent(100), m_2(0), m_4(1), m_8(0.0f), m_c(0.0f), m_10(1) {}

private:
    unsigned char m_percent;
    unsigned short m_2;
    int m_4;
    float m_8;
    float m_c;
    unsigned char m_10;
};

#endif
