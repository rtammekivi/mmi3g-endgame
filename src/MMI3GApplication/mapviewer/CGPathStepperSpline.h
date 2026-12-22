#ifndef CGPATHSTEPPERSPLINE_H
#define CGPATHSTEPPERSPLINE_H

#pragma interface

#include "CGMapJVRenderer.h"

class CGPathStepper {
public:
    CGPathStepper();
    virtual ~CGPathStepper();
    virtual int setPath(const CScreenPoint *points, int count, int width, int, int, int isForward) __asm__("FUN_08d03dac");

protected:
    int m_count;
    int m_8;
    int m_12;
    int m_16;
    const CScreenPoint *m_points;
    int m_isForward;
};

class CGPathStepperSpline : public CGPathStepper {
public:
    enum { MaxPointAmount = 60, CoordinateLimit = 5000, MaxDistance = 1000 };

    CGPathStepperSpline();
    virtual ~CGPathStepperSpline();
    void setCurve(const CScreenPoint *points, int count, int width, int, int, int isForward) __asm__("FUN_08cffae0");

private:
    struct Segment {
        int m_0[5];
    };

    CScreenPoint m_curve[MaxPointAmount];
    int m_508;
    int m_directions[4];
    unsigned short m_528;
    unsigned short m_530;
    Segment m_segments[61];
    int m_1752[14];
    int m_minDistance;
};

#endif
