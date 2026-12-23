/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN16CGMapNamedObjectD1Ev=0x0925a654 _ZN9CGTexTileC1Ev=0x09323268 _Z10hbListCopyI9CGTexTileEvPT_PKS1_i=0x09324e6c _ZN7CHBListI9CGTexTileE7reserveEi=0x09324eec _ZN7CHBListI9CGTexTileE6resizeEiRKS0_=0x09324fac _Z10hbListCopyI11CGLineWidthEvPT_PKS1_i=0x09321d44 _ZN7CHBListI11CGLineWidthE6insertEiiPKS0_=0x09321d94 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

extern const char texTileFile[] __asm__("s_09a0e334");

struct CGScreenRect {
    CGScreenRect &operator=(const CGScreenRect &other) __asm__("FUN_080bbd40");

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGTexTile {
    CGTexTile();
    ~CGTexTile() {}

    int m_id;
    CGScreenRect m_area;
    int m_flags;
};

struct CGLineWidth {
    CGLineWidth() : m_width(0.0f) {}
    ~CGLineWidth() {}
    CGLineWidth &operator=(const CGLineWidth &other)
    {
        m_width = other.m_width;
        return *this;
    }

    float m_width;
};

template <> void hbListCopy(CGLineWidth *dst, const CGLineWidth *src, int n);

static inline const char *listFile(const CGTexTile *)
{
    return texTileFile;
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, listFile(dst));
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy(CGTexTile *dst, const CGTexTile *src, int n);
template void CHBList<CGTexTile>::reserve(int n);
template void CHBList<CGTexTile>::resize(int n, const CGTexTile &fill);
template void CHBList<CGLineWidth>::insert(int index, int n, const CGLineWidth *values);
