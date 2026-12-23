/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14SGRendererTileC1Ev=0x0931b208 _Z10hbListCopyI14SGRendererTileEvPT_PKS1_i=0x0931cf18 _ZN7CHBListI14SGRendererTileE6insertEiiPKS0_=0x0931cf80 _ZN7CHBListI18SGRendererPolylineED1Ev=0x0931beb8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZN7CHBListIiED1Ev=0x080624a4 */
#include "CHBList.h"
#include "CGSceneryTileLists.h"

extern const char fileCGRenderer[] __asm__("s_09a0d9b8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SGRendererTile {
    SGRendererTile();
    ~SGRendererTile() {}
    SGRendererTile &operator=(const SGRendererTile &other)
    {
        m_position = other.m_position;
        m_scale = other.m_scale;
        return *this;
    }

    CScreenPoint m_position;
    float m_scale;
};

struct SGRendererPolyline {
    CHBList<CScreenPoint> m_points;
    int m_20[3];
    CHBList<int> m_indices;
    int m_48[8];
};

template <> CHBList<CScreenPoint>::~CHBList();
template <> CHBList<int>::~CHBList();

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, fileCGRenderer);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<SGRendererTile>(SGRendererTile *dst, const SGRendererTile *src, int n);
template void CHBList<SGRendererTile>::insert(int index, int n, const SGRendererTile *values);
template CHBList<SGRendererPolyline>::~CHBList();
