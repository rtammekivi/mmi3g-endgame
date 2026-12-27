/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11SotWayPointC1Ev=0x08f35a2c */
#include "SotWayPointTracer.h"

extern const int exampleCoordinates[] __asm__("d_09926bbc");

void SotWayPointTracer::addExamples()
{
    const int *coordinate = exampleCoordinates;
    SotWayPoint point;
    m_points.clear();
    for (int i = 0; i <= 600; i++) {
        if (m_points.isFull())
            break;
        point.reset();
        point.setLongitude(*coordinate++);
        point.setLatitude(*coordinate++);
        point.setTime(0x100000 + i);
        m_points.append(&point);
    }
}
