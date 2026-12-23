#ifndef SOTTIMEREDUCER_H
#define SOTTIMEREDUCER_H

#include "SotWayPointTracer.h"

class SotTimeReducer {
public:
    enum { First, Corner, End, Last, Middle, PointCount };

    SotTimeReducer(SotWayPointTracer *tracer);
    void fromStart(const SNavPoint *point, int *x, int *y, int isSwapped) const __asm__("FUN_08f45954");
    void cornerFromStart(unsigned int index, int *x, int *y, int isSwapped) const __asm__("FUN_08f459b4");
    void combine(int x, int y, SNavPoint *result, int isSwapped) const __asm__("FUN_08f45a2c");
    int setRange(int first, int last) __asm__("FUN_08f45a98");
    int isWithin(int limit) __asm__("FUN_08f45c44");
    int isUniform(int first, int last) __asm__("FUN_08f45d38");
    int replace(int first, int last) __asm__("FUN_08f45f94");
    int findCorner() __asm__("FUN_08f46bd8");
    int findIndex(int *index) __asm__("FUN_08f46de4");
    int isInRange() __asm__("FUN_08f47438");

private:
    SotWayPointTracer *m_tracer;
    SNavPoint m_points[PointCount];
    int m_first;
    int m_last;
};

#endif
