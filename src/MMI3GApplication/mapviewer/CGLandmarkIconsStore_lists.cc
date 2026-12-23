/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI14SGLandmarkAreaEvPT_PKS1_i=0x092a3cc8 _ZN7CHBListI14SGLandmarkAreaE7reserveEi=0x092a3d30 _ZN7CHBListI14SGLandmarkAreaE6resizeEiRKS0_=0x092a3de0 _Z10hbListCopyI15SGLandmarkImageEvPT_PKS1_i=0x092a463c _ZN7CHBListI15SGLandmarkImageE7reserveEi=0x092a46ac _ZN7CHBListI15SGLandmarkImageE6resizeEiRKS0_=0x092a4764 _ZN7CHBListI14SGLandmarkAreaE6insertEiiPKS0_=0x092a3e64 */
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char iconsStoreFile[] __asm__("s_09a01490");

struct SGLandmarkSize {
    SGLandmarkSize() : m_width(0), m_height(0) {}
    ~SGLandmarkSize() {}
    SGLandmarkSize &operator=(const SGLandmarkSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

struct SGLandmarkArea {
    SGLandmarkArea() : m_left(0), m_top(0), m_width(0), m_height(0) {}
    ~SGLandmarkArea() {}
    SGLandmarkArea &operator=(const SGLandmarkArea &other)
    {
        m_left = other.m_left;
        m_top = other.m_top;
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_left;
    int m_top;
    int m_width;
    int m_height;
};

struct SGLandmarkImage {
    SGLandmarkImage() : m_0(0), m_4(0), m_16(0), m_20(0) {}

    int m_0;
    int m_4;
    SGLandmarkSize m_size;
    int m_16;
    int m_20;
};

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    if ((to == 0 || from == 0 || count < 0) != 0) {
        hbAssertFailed(51, iconsStoreFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void hbListCopy<SGLandmarkArea>(SGLandmarkArea *to, const SGLandmarkArea *from, int count);
template void CHBList<SGLandmarkArea>::reserve(int count);
template void CHBList<SGLandmarkArea>::resize(int count, const SGLandmarkArea &fill);
template void hbListCopy<SGLandmarkImage>(SGLandmarkImage *to, const SGLandmarkImage *from, int count);
template void CHBList<SGLandmarkImage>::reserve(int count);
template void CHBList<SGLandmarkImage>::resize(int count, const SGLandmarkImage &fill);
template void CHBList<SGLandmarkArea>::insert(int index, int count, const SGLandmarkArea *values);
