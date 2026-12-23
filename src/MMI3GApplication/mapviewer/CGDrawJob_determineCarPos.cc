/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc memcpy=0x08049910 abs=0x0804cdac */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDetermineCarPos __asm__("d_09d8a880");
extern const char s_notPassed[] __asm__("s_09a0fcbc");
extern const char s_noPoint[] __asm__("s_09a0fce4");
extern const char s_partiallyPassed[] __asm__("s_09a0fcfc");
extern const char s_completelyPassed[] __asm__("s_09a0fd28");

int CGDrawJob::determineCarPos(const CGDrawTilePointer &tile, int &element, int &point,
                               CGDrawShapePoint &position) const
{
    CHBTrace trace(&traceDetermineCarPos);
    if (!tile->m_data->hasRoute())
        return 0;
    CGDrawShapePoint car;
    unsigned short carElement = 0;
    unsigned short first = 0;
    unsigned short second = 0;
    int relation = findCarPoint(tile, carElement, first, second, car);
    switch (relation) {
    case -1:
        trace.info(s_notPassed, carElement);
        carElement = tile->m_data->firstElement(2);
        if (tile->readPoint(carElement, 0, car) != 1) {
            trace.error(s_noPoint);
            return 0;
        }
        first = 0;
        break;
    case 0:
        trace.info(s_partiallyPassed, carElement);
        if (first == second && tile->readPoint(carElement, 0, car) != 1) {
            trace.error(s_noPoint);
            return 0;
        }
        break;
    case 1:
        trace.info(s_completelyPassed, carElement);
        carElement = tile->m_data->lastElement(2);
        first = tile->m_data->pointCount(carElement) - 1;
        if (tile->readPoint(carElement, first, car) != 1) {
            trace.error(s_noPoint);
            return 0;
        }
        carElement++;
        break;
    }
    element = carElement;
    point = first;
    position = car;
    return 1;
}
