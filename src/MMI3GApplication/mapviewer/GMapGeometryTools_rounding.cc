/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI14TGeometryPointEC1Ei=0x09256c40 _ZN7CHBListI14TGeometryPointED1Ev=0x09256aac _ZN7CHBListI14TGeometryPointE4swapERS1_=0x09256c9c _ZN7CHBListI14TGeometryPointE6resizeEiRKS0_=0x09256ee4 _ZN7CHBListI14TGeometryPointE6insertEiiPKS0_=0x09256f60 _ZN7CHBListI14TGeometryPointEixEi=0x09256cc8 */
#include "CHBList.h"

struct TGeometryPoint {
    TGeometryPoint() : m_x(0), m_y(0) {}
    TGeometryPoint(int x, int y) : m_x(x), m_y(y) {}
    TGeometryPoint(const TGeometryPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    TGeometryPoint &operator=(const TGeometryPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

typedef CHBList<TGeometryPoint> TGeometryPointList;

int dotProduct(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_09255fde");
TGeometryPoint operator+(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_09255ffe");
TGeometryPoint operator-(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_08d0ba98");
int operator==(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_0925601e");

static inline TGeometryPoint half(const TGeometryPoint &point)
{
    return TGeometryPoint(point.m_x / 2, point.m_y / 2);
}

static inline void append(TGeometryPointList &list, const TGeometryPoint &point)
{
    list.insert(list.count(), 1, &point);
}

void subdivideLine(TGeometryPointList &points, int length) __asm__("FUN_09257094");
void subdivideLine(TGeometryPointList &points, int length)
{
    if (points.count() <= 2 || length <= 0)
        return;
    TGeometryPointList previous(points.count());
    do {
        previous.resize(0, TGeometryPoint());
        previous.swap(points);
        int limit = length * length;
        int i;
        for (i = 0; i < previous.count() - 1; i++) {
            TGeometryPoint step = previous[i + 1] - previous[i];
            if (limit > dotProduct(step, step)) {
                const TGeometryPoint &from = previous[i];
                append(points, from + half(step));
                i++;
            } else {
                append(points, previous[i]);
            }
        }
        if (!(points[0] == previous[0]))
            points[0] = previous[0];
        if (!(points[points.count() - 1] == previous[previous.count() - 1])) {
            if (points.count() > 1 && i > previous.count() - 1)
                points[points.count() - 1] = previous[previous.count() - 1];
            else
                append(points, previous[previous.count() - 1]);
        }
    } while (points.count() < previous.count() && points.count() > 2);
}
