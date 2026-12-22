#ifndef SOTWAYPOINTEXTRACTOR_H
#define SOTWAYPOINTEXTRACTOR_H

#include "SotWayPointTracer.h"

class SotWayPointExtractor {
public:
    SotWayPointExtractor(SotWayPointTracer *tracer, SotWayPointList *source, SotWayPointList *target);
    ~SotWayPointExtractor();
    void setTolerance(int tolerance) __asm__("FUN_08f38236");
    void setMinLength(int length) __asm__("FUN_08f38256");
    void setGeometric(int isGeometric) __asm__("FUN_08f38276");
    void setMerging(int isMerging) __asm__("FUN_08f38288");
    int extractAll() __asm__("FUN_08f39b60");
    int extractGeometric() __asm__("FUN_08f39f04");
    int extractRange(int first, int last) __asm__("FUN_08f39c44");
    void mergePinned() __asm__("FUN_08f3a20c");
    int findCorner(int first, int *corner, short angle) __asm__("FUN_08f398d8");
    void setOrigin(int index) __asm__("FUN_08f3a3c8");
    void fitLine(int first, int last) __asm__("FUN_08f3a46c");
    int deviation(int first, int last) __asm__("FUN_08f3a734");
    void project(int index, SotWayPoint *point) __asm__("FUN_08f3a86c");
    int moveOrigin(int index, SotWayPoint *point) __asm__("FUN_08f3a9c4");

private:
    SotWayPointTracer *m_tracer;
    SotWayPointList *m_source;
    SotWayPointList *m_target;
    SNavPoint m_origin;
    double m_slope;
    double m_offset;
    int m_isUpright;
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
    int m_endX;
    int m_endY;
    int m_tolerance;
    int m_minLength;
    int m_isGeometric;
    int m_isMerging;
};

const short &smallerAngle(const short &left, const short &right) __asm__("FUN_08f398bc");
const int &smallerOffset(const int &left, const int &right) __asm__("FUN_08f3a438");
const int &largerOffset(const int &left, const int &right) __asm__("FUN_08f3a452");
void getHeading(int x, int y, int *length, short *heading) __asm__("FUN_08e80be4");
short addHeadings(short left, short right) __asm__("FUN_08e80d7e");
void moveX(SNavPoint *point, int distance) __asm__("FUN_0827c470");
void moveY(SNavPoint *point, int distance) __asm__("FUN_0827c58c");

#endif
