/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI14TGeometryPointEC1Ei=0x09256c40 _ZN7CHBListI14TGeometryPointE6removeEii=0x09256d38 _ZN7CHBListI14TGeometryPointE7reserveEi=0x09256e54 _ZN7CHBListI14TGeometryPointE6resizeEiRKS0_=0x09256ee4 _ZN7CHBListI14TGeometryPointE6insertEiiPKS0_=0x09256f60 _ZN7CHBListI14TGeometryPointEixEi=0x09256cc8 */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_GMapGeometryTools_cpp[] __asm__("s_099f68ec");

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

static inline int isInvalidCopy(const void *target, const void *source, int count)
{
    return target == 0 || source == 0 || count < 0;
}

template <> void hbListCopy(TGeometryPoint *target, const TGeometryPoint *source, int count) __asm__("FUN_09256df8");
template <> void hbListCopy(TGeometryPoint *target, const TGeometryPoint *source, int count)
{
    if (isInvalidCopy(target, source, count)) {
        hbAssertFailed(51, s_GMapGeometryTools_cpp);
        return;
    }
    while (count-- > 0)
        target[count] = source[count];
}

template TGeometryPointList::CHBList(int capacity);
template void TGeometryPointList::reserve(int capacity);
template void TGeometryPointList::resize(int count, const TGeometryPoint &fill);
template void TGeometryPointList::insert(int index, int count, const TGeometryPoint *values);
template void TGeometryPointList::remove(int first, int last);
