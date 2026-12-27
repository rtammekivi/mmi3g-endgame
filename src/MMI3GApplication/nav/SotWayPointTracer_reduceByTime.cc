/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14SotTimeReducerC1EP17SotWayPointTracer=0x08f4592c */
#include "SotTrace.h"
#include "SotTimeReducer.h"

extern const char s_nullPointer[] __asm__("s_099290f4");
extern const char s_failedCheck[] __asm__("s_09929184");

int SotWayPointTracer::reduceByTime()
{
    int isReduced = 0;
    int steps = 0;
    SotTimeReducer reducer(this);
    if (m_points.count() <= 7)
        return 0;
    SotWayPoint *point = m_points.first();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 39);
        return 0;
    }
    int index;
    if (point->isTimeReduced()) {
        point = m_points.last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 44);
            return 0;
        }
        if (point->isTimeReduced())
            return 0;
        m_points.rewindToEnd();
        do {
            if (steps++ > 999) {
                sotTrace(&sotError, s_failedCheck, 52);
                return 0;
            }
            point = m_points.previous();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 55);
                return 0;
            }
        } while (!point->isTimeReduced());
        index = m_points.position() + 1;
    } else {
        index = 0;
    }
    int end = index + 4;
    steps = 0;
    while (end < m_points.count() - 1) {
        if (steps++ > 999) {
            sotTrace(&sotError, s_failedCheck, 73);
            return 0;
        }
        while (reducer.isUniform(index, end)) {
            end++;
            if (end >= m_points.count() - 1)
                break;
        }
        if (end > index + 4) {
            end--;
            if (reducer.replace(index, end)) {
                index += 2;
                isReduced = 1;
            } else {
                for (index++; index <= end; index++) {
                    point = m_points.at(index);
                    if (!point) {
                        sotTrace(&sotError, s_nullPointer, 96);
                        return 0;
                    }
                    point->setTimeReduced();
                }
                index = end;
            }
            end = index + 4;
        } else {
            point = m_points.at(index);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 108);
                return 0;
            }
            point->setTimeReduced();
            index++;
            end++;
        }
    }
    return isReduced;
}
